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
static task_t *current, *prev;
static task_t* head;
static int last_used_id;

task_t* scheduler() {
    task_t *task_it, *task_min;
    int size, it;
    if (!head) {
        return NULL;
    }

    if (prev != NULL) {
		prev->dynamic_prio++;
	}
	task_min = task_it = head;
    do {
        if (task_it->dynamic_prio > -20) {
            task_it->dynamic_prio--;
        }
        if (task_it->dynamic_prio <= task_min->dynamic_prio) {
            task_min = task_it;
        }
        task_it = task_it->next;
    } while(task_it != head);
    
    task_min->dynamic_prio = task_min->static_prio;
    
    return task_min;
}

void dispatcher_func(void *arg) {
    queue_remove((queue_t**)&head, (queue_t*)&dispatcher);
	prev = NULL;

    while (1) {
        task_t* next = scheduler();
        if (next == NULL) {
            break;
        }
        queue_remove((queue_t**)&head, (queue_t*)next);
        
        task_switch(next);
        prev = next;
        switch (prev->status) {
            case READY:
                queue_append((queue_t**)&head, (queue_t*)prev);
                break;
            case FINISHED:
                free(prev->context.uc_stack.ss_sp);
                VALGRIND_STACK_DEREGISTER (prev->vg_id);
				prev = NULL;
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

void task_setprio (task_t *task, int prio) {
    if (prio > 20 || prio < -20) {
        printf("Invalid priority value\n");
        return;
    }
    task_t* elem = (task == NULL) ? current : task;
    elem->static_prio = elem->dynamic_prio = prio;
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
    task->context.uc_stack.ss_sp = stack;
    task->context.uc_stack.ss_size = STACKSIZE;
    task->context.uc_stack.ss_flags = 0;
    task->context.uc_link = NULL;

    task->prev = task->next = NULL;
    task->id = ++last_used_id;
    task->status = READY;
    task_setprio(task, 0);

    // set task func
    makecontext(&task->context, (void*)start_func, 1, arg);

    // append task to queue
    queue_append((queue_t**)&head, (queue_t*)task);

    task->vg_id = VALGRIND_STACK_REGISTER(stack, stack + STACKSIZE);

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

int task_getprio (task_t *task) {
    if (task == NULL) {
        return current->static_prio;
    }
    return task->static_prio;
}
