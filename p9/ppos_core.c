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
#include <alloca.h>

#define STACKSIZE 64*1024

#define READY 1
#define RUNNING 2
#define FINISHED 3
#define SUSPENDED 4

static task_t main, dispatcher;
static task_t *current, *prev;
static task_t* ready_queue_head;
static task_t* sleep_queue_head;
static int last_used_id;
unsigned int clock;

int create_new_context(task_t *, void (*start_func)(void *), void *);
void set_new_task_attributes(task_t *);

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
  if (main.status == READY) {
    queue_append((queue_t**)&ready_queue_head, (queue_t*)&main);
    prev = &main;
  } else {
    prev = NULL;
  }

  task_t **awake_arr = alloca(sizeof(task_t*) * last_used_id);
  int awake_it;
  task_t *node;
  task_t *next;
  while (ready_queue_head || sleep_queue_head) {
    if (sleep_queue_head != NULL) {
      node = sleep_queue_head;
      awake_it = 0;
      do {
        if (systime() >= node->wake_time)
          awake_arr[awake_it++] = node;
        node = node->next;
      } while (node != sleep_queue_head);
      for (int i = 0; i < awake_it; i++) {
        task_awake(awake_arr[i], &sleep_queue_head);
      }
    }
    if (ready_queue_head == NULL) continue;

    next = scheduler();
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

  // init queues
  ready_queue_head = NULL;
  sleep_queue_head = NULL;

  // init task main
  current = &main;
  set_new_task_attributes(&main);
  main.num_activations = 1;
  main.status = RUNNING;
  main.num_ticks = 20;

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
  if (create_new_context(task, start_func, arg)) return 1;
  set_new_task_attributes(task);
  queue_append((queue_t**)&ready_queue_head, (queue_t*)task);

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
  if (task == NULL) {
    printf("Waiting on invalid task [task_wait]\n");
    return -1;
  }
  if (task->status != FINISHED) {
    task_suspend(&task->wait_queue_head);
  }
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

//===================================================================
// Sleep
//===================================================================

void task_sleep (int t) {
  current->wake_time = systime() + t;
  task_suspend(&sleep_queue_head);
}

//===================================================================
// New Context
//===================================================================

int create_new_context(task_t *task, void (*start_func)(void *), void *arg) {
  char* stack = malloc(STACKSIZE);
  if (stack == NULL) {
    printf("Unsuccessful [stack allocation]. Exiting.\n");
    return 1;
  }
  task->vg_id = VALGRIND_STACK_REGISTER(stack, stack + STACKSIZE);
  if (getcontext(&task->context) == -1) {
    printf("Unsuccessful [getcontext]. Exiting.\n");
    return 1;
  }
  task->context.uc_stack.ss_sp = stack;
  task->context.uc_stack.ss_size = STACKSIZE;
  task->context.uc_stack.ss_flags = 0;
  task->context.uc_link = NULL;
  makecontext(&task->context, (void*)start_func, 1, arg);

  return 0;
}

//===================================================================
// Task attributes
//===================================================================

void set_new_task_attributes(task_t *task) {
  task->id = last_used_id++;
  task->status = READY;
  task_setprio(task, 0);
  // metrics info
  task->num_activations = 0;
  task->total_used_time = 0;
  task->clock_init_of_task = systime();
  // wait
  task->wait_queue_head = NULL;
  task->wait_return = 0;
  // queue
  task->prev = task->next = NULL;
}