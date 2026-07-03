#pragma once

#include <stdint.h>
#include <stddef.h>

typedef enum{
    TASK_READY,
    TASK_FINISHED,
    TASK_RUNNING,
    TASK_SUSPENDED
} task_state_t;

typedef struct tcb{
    void *rsp;
    const char *name;
    void *stack_base;
    size_t stack_size;
    task_state_t state;
    uint64_t wakeup_tick;
    struct tcb *next;
} tcb_t;

void rtos_init(tcb_t *main);

void rtos_task_create(tcb_t *tcb, const char *name, void (*func)(void), size_t stack_size);

void rtos_swap(tcb_t *old, tcb_t *new);

void rtos_yield(void);
void rtos_start(void);

void rtos_delay(uint32_t ms);
uint64_t rtos_get_ticks(void);