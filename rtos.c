#include "rtos.h"
#include <stdlib.h>
#include <time.h>

tcb_t *current_task;
tcb_t *main_tcb;
static uint64_t sys_ticks;

void task_cleanup(void){
    while(1);
}

void rtos_init(tcb_t *main){
   main_tcb = main;
   current_task = main;

   main->name = "main";
   main->next = main;
    main->rsp = 0;
    main->state = TASK_RUNNING;
}

static void *stack_init(void *stack_base, size_t stack_size, void (*func)(void), void(*cleanup) (void)){
    void **sp = (void**)((uint8_t*)stack_base + stack_size);
    *--sp = (void *)cleanup;
    *--sp = (void *)func;
    *--sp = NULL;
    *--sp = NULL;
    *--sp = NULL;
    *--sp = NULL;
    *--sp = NULL;
    *--sp = NULL;
    return sp;
}

void rtos_task_create(tcb_t *tcb, const char *name, void (*func)(void), size_t stack_size){
    tcb->name = name;
    tcb->stack_base = malloc(stack_size);
    tcb->stack_size = stack_size;
    tcb->state = TASK_READY;
    tcb->rsp = stack_init(tcb->stack_base, stack_size, func, task_cleanup);

    tcb->next = main_tcb->next;
    main_tcb->next = tcb;
}

__attribute__((naked))
void rtos_swap(tcb_t *old, tcb_t *new){
    (void)old; (void)new;
    __asm__ volatile(
        "push r15\n\t"
        "push r14\n\t"
        "push r13\n\t"
        "push r12\n\t"
        "push rbx\n\t"
        "push rbp\n\t"
        "mov [rdi], rsp\n\t"
        "mov rsp, [rsi]\n\t"
        "pop rbp\n\t"
        "pop rbx\n\t"
        "pop r12\n\t"
        "pop r13\n\t"
        "pop r14\n\t"
        "pop r15\n\t"
        "ret\n\t"
    );
}

void rtos_yield(void){
    tcb_t *prev = current_task;
    tcb_t *next = current_task;
    sys_ticks = clock() / (CLOCKS_PER_SEC / 1000);

    do{
        next = next->next;
        if(next->state == TASK_SUSPENDED && sys_ticks >= next->wakeup_tick){
            next->state = TASK_READY;
        }
        if(next->state == TASK_READY){
            current_task = next;
            if(prev->state == TASK_RUNNING) prev->state = TASK_READY;
            next->state = TASK_RUNNING;
            rtos_swap(prev, next);
            return;
        }
    }while (next != current_task);

    while(1){
        sys_ticks = clock() / (CLOCKS_PER_SEC / 1000);
        tcb_t *p = current_task;
        do {
            p = p->next;
            if(p->state == TASK_SUSPENDED && sys_ticks >= p->wakeup_tick){
                p->state = TASK_READY;
                current_task = p;
                if(prev->state == TASK_RUNNING) prev->state = TASK_READY;
                p->state = TASK_RUNNING;
                rtos_swap(prev, p);
                return;
            }
        } while(p != current_task);
    }
}

void rtos_start(void){
    main_tcb->state = TASK_FINISHED;
    rtos_yield();
    for(;;);
}

void rtos_delay(uint32_t ms){
    current_task->state = TASK_SUSPENDED;
    current_task->wakeup_tick = sys_ticks + ms;
    rtos_yield();
}

uint64_t rtos_get_ticks(void){
    return sys_ticks;
}