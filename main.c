#include <stdio.h>
#include "rtos.h"

static tcb_t main_tcb, blink_tcb, temp_tcb;

static void task_blink(void){
    while (1)
    {
        putchar('*');
        rtos_delay(200);
    }
}

static void task_temp(void){
    while (1)
    {
        putchar('#');
        rtos_delay(200);
    }
}

int main(void){
    setbuf(stdout, NULL);
    rtos_init(&main_tcb);
    rtos_task_create(&blink_tcb, "blink", task_blink, 4096);
    rtos_task_create(&temp_tcb, "temp", task_temp, 4096);
    rtos_start();
    return 0;
}