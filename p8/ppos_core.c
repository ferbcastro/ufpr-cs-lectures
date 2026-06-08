/*
Nome: Fernando de Barros Castro
GRR: 20232371
*/

#include "ppos.h"
#include "ppos_data.h"
#include "queue.h"

#include <stdio.h>
#include <sys/ucontext.h>
#include <ucontext.h>
#include <stdlib.h>
#include <valgrind/valgrind.h>
#include <signal.h>
#include <sys/time.h>

#define STACKSIZE 64*1024

#define READY 1
#define RUNNING 2
#define FINISHED 3
#define SUSPENDED 4

static task_t main, dispatcher;
static task_t *current, *prev;
static task_t* ready_queue_head;
static int last_used_id;
unsigned int clock;

//===================================================================
// Scheduler
//===================================================================

task_t* scheduler() {
  task_t *task_it;
  task_t *task_min;
  int size, it;
  if (!ready_queue_head) {
    return NULL;
  }

  if (prev != NULL) {
    prev->dynamic_prio++;
  }
  task_min = task_it = ready_queue_head;
  do {
    if (task_it->dynamic_prio > -20) {
      task_it->dynamic_prio--;
    }
    if (task_it->dynamic_prio < task_min->dynamic_prio) {
      task_min = task_it;
    }
    task_it = task_it->next;
  } while(task_it != ready_queue_head);

  return task_min;
}

//===================================================================
// Dispatcher
//===================================================================

void dispatcher_func(void *arg) {
  queue_remove((queue_t**)&ready_queue_head, (queue_t*)&dispatcher);
  prev = NULL;

  while (1) {
    task_t* next = scheduler();
    if (next == NULL) {
        break;
    }
    next->num_ticks = 20;
    queue_remove((queue_t**)&ready_queue_head, (queue_t*)next);

    task_switch(next);
    prev = next;

    switch (prev->status) {
      case READY:
        queue_append((queue_t**)&ready_queue_head, (queue_t*)prev);
        prev->dynamic_prio = prev->static_prio;
        break;
      case FINISHED:
        free(prev->context.uc_stack.ss_sp);
        VALGRIND_STACK_DEREGISTER(prev->vg_id);
        prev = NULL;
        break;
      default:
        break;
    }
  }

  task_exit(0);
}

//===================================================================
// Handler
//===================================================================

void alarm_handler(int signum) {
  clock++;
  current->total_used_time++;
  if (current->id == dispatcher.id) {
    return;
  }

  current->num_ticks--;
  if (current->num_ticks == 0) {
    current->status = READY;
    task_switch(&dispatcher);
  }
}

//===================================================================
// Init ppos
//===================================================================

void ppos_init () {
  static struct sigaction action;
  static struct itimerval timer;

  // init queue
  ready_queue_head = NULL;

  // init task main
  current = &main;
  main.id = last_used_id = 0;
  main.num_activations = 1;
  main.total_used_time = 0;
  main.clock_init_of_task = systime();
  main.num_ticks = 20;
  queue_append((queue_t**)&ready_queue_head, (queue_t*)&main);

  // init task dispatcher
  task_init(&dispatcher, dispatcher_func, NULL);

  // disable printf buffering
  setvbuf (stdout, 0, _IONBF, 0);

  // set SIGALRM handler
  action.sa_handler = alarm_handler;
  sigemptyset(&action.sa_mask);
  action.sa_flags = 0;
  if (sigaction(SIGALRM, &action, NULL) < 0) {
    perror("Sigaction error: ");
    exit(1);
  }

  // create timer
  timer.it_value.tv_sec = 0;
  timer.it_value.tv_usec = 1;
  timer.it_interval.tv_sec = 0;
  timer.it_interval.tv_usec = 1000;
  if (setitimer(ITIMER_REAL, &timer, NULL) < 0) {
    perror("Setitimer error: ");
    exit(1);
  }
}

//===================================================================
// Init task
//===================================================================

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
  queue_append((queue_t**)&ready_queue_head, (queue_t*)task);

  task->vg_id = VALGRIND_STACK_REGISTER(stack, stack + STACKSIZE);
  task->num_activations = 0;
  task->total_used_time = 0;
  task->clock_init_of_task = systime();

  task->wait_queue_head = NULL;

  #ifdef DEBUG
  printf ("task_init: iniciada tarefa %d\n", task->id);
  #endif

  return task->id;
}

//===================================================================
// Set priority
//===================================================================

void task_setprio (task_t *task, int prio) {
  if (prio > 20 || prio < -20) {
      printf("Invalid priority value\n");
      return;
  }
  task_t* elem = (task == NULL) ? current : task;
  elem->static_prio = elem->dynamic_prio = prio;
}

//===================================================================
// Current id
//===================================================================

int task_id () {
  return current->id;
}

//===================================================================
// Exit
//===================================================================

void task_exit (int exit_code) {
  #ifdef DEBUG
  printf("task_exit: terminada tarefa %d\n", current->id);
  #endif

  unsigned int total_exec_time;

  current->clock_end_of_task = systime();
  total_exec_time = current->clock_end_of_task - current->clock_init_of_task;

  printf("Task %d exit: execution time %5u ms, processor time %5u ms, %u" \
    " activations\n", current->id, total_exec_time, current->total_used_time, \
    current->num_activations);

  if (current->id == dispatcher.id) {
    exit(exit_code);
  }

  while (current->wait_queue_head != NULL) {
    current->wait_queue_head->wait_return = exit_code;
    task_awake(current->wait_queue_head, &current->wait_queue_head);
  }

  current->status = FINISHED;
  task_switch(&dispatcher);
}

//===================================================================
// Yield
//===================================================================

void task_yield() {
  current->status = READY;
  task_switch(&dispatcher);
}

//===================================================================
// Switch
//===================================================================

int task_switch (task_t *task) {
  #ifdef DEBUG
  printf("task_switch: troca de tarefa %d por %d\n", current->id, task->id);
  #endif

  task_t *prev = current;
  task->status = RUNNING;
  current = task;
  task->num_activations++;
  int ret = swapcontext(&prev->context, &task->context);

  return ret;
}

//===================================================================
// Get priority
//===================================================================

int task_getprio (task_t *task) {
  if (task == NULL) {
    return current->static_prio;
  }
  return task->static_prio;
}

//===================================================================
// Systime
//===================================================================

unsigned int systime () {
  return clock;
}

//===================================================================
// Wait
//===================================================================

int task_wait (task_t *task) {
  if (task == NULL || task->status == FINISHED) {
    printf("Waiting on invalid task [task_wait]\n");
    return -1;
  }
  task_suspend(&task->wait_queue_head);
  return current->wait_return;
}

//===================================================================
// Suspend
//===================================================================

void task_suspend (task_t **queue) {
  if (queue == NULL) {
    printf("Invalid queue pointer in [task_suspend]\n");
    return;
  }
  // Not necessary to remove from ready queue since dispatcher already did that
  queue_append((queue_t**)queue, (queue_t*)current);
  current->status = SUSPENDED;
  task_switch(&dispatcher);
}

//===================================================================
// Awake
//===================================================================

void task_awake (task_t *task, task_t **queue) {
  if (queue == NULL) {
    printf("Invalid queue pointer in [task_awake]\n");
    return;
  }
  queue_remove((queue_t**)queue, (queue_t*)task);
  queue_append((queue_t**)&ready_queue_head, (queue_t*)task);
  task->status = READY;
}