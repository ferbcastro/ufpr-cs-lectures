/*
Nome: Fernando de Barros Castro
GRR: 20232371
*/

#include "ppos.h"
#include "ppos_data.h"
#include "queue.h"
#include <stdio.h>
#include <ucontext.h>
#include <stdlib.h>
#include <valgrind/valgrind.h>

#define STACKSIZE 64*1024

#define READY 1
#define RUNNING 2
#define FINISHED 3

static task_t main, dispatcher;
static task_t* current;
static task_t* head;
static int last_used_id;

task_t* scheduler() {
    if (!head) {
        return NULL;
    }

    task_t* task_removed = head;
    queue_remove((queue_t**)&head, (queue_t*)head);
    return task_removed;
}

void dispatcher_func(void *arg) {
    queue_remove((queue_t**)&head, (queue_t*)&dispatcher);

    while (1) {
        task_t* next = scheduler();
        if (next == NULL) {
            break;
        }
        
        task_switch(next);
        task_t* prev = next;
        switch (prev->status) {
            case READY:
                queue_append((queue_t**)&head, (queue_t*)prev);
                break;
            case FINISHED:
                free(prev->context.uc_stack.ss_sp);
                VALGRIND_STACK_DEREGISTER (prev->vg_id);
                break;
            default:
                break;
        }
    }

    task_exit(0);
}

void ppos_init () {
    // init queue
    head = NULL;
    // init task main
    current = &main;
    main.id = last_used_id = 0;
    // init task dispatcher
    task_init(&dispatcher, dispatcher_func, NULL);
    // disable printf buffering
    setvbuf (stdout, 0, _IONBF, 0);
}

int task_init (task_t *task, void (*start_func)(void *), void *arg) {
    char* stack;
    
    // init task
    if (getcontext(&task->context) == -1) {
        return -1;
    }
    stack = malloc(STACKSIZE);
    if (!stack) {
        printf("Unsuccessful stack allocation\n");
        return -1;    
    }
    task->vg_id = VALGRIND_STACK_REGISTER(stack, stack + STACKSIZE);
    task->context.uc_stack.ss_sp = stack;
    task->context.uc_stack.ss_size = STACKSIZE;
    task->context.uc_stack.ss_flags = 0;
    task->context.uc_link = NULL;
    task->prev = task->next = NULL;
    task->id = ++last_used_id;
    task->status = READY;

    makecontext(&task->context, (void*)start_func, 1, arg);

    // append task to queue
    queue_append((queue_t**)&head, (queue_t*)task);

    #ifdef DEBUG
    printf ("task_init: iniciada tarefa %d\n", task->id);
    #endif

    return task->id;
}

int task_id () {
    return current->id;
}

void task_exit (int exit_code) {
    #ifdef DEBUG
    printf("task_exit: terminada tarefa %d\n", current->id);
    #endif

    if (current->id == dispatcher.id) {
        exit(exit_code);
    }
    current->status = FINISHED;
    task_switch(&dispatcher);
}

void task_yield() {
    current->status = READY;
    task_switch(&dispatcher);
}

int task_switch (task_t *task) {
    #ifdef DEBUG
    printf("task_switch: troca de tarefa %d por %d\n", current->id, task->id);
    #endif

    task_t *prev = current;
    task->status = RUNNING;
    current = task;
    return swapcontext(&prev->context, &task->context);
}