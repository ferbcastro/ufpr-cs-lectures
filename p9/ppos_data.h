// PingPongOS - PingPong Operating System
// Prof. Carlos A. Maziero, DINF UFPR
// Versão 1.5 -- Março de 2023

// Estruturas de dados internas do sistema operacional

#ifndef __PPOS_DATA__
#define __PPOS_DATA__

#include <ucontext.h>		// biblioteca POSIX de trocas de contexto

// Estrutura que define um Task Control Block (TCB)
typedef struct task_t
{
  struct task_t *prev, *next;
  int id;
  ucontext_t context;
  short status;
  // valgrind info
  int vg_id;
  // priority info
  short static_prio ;
  short dynamic_prio ;
  short num_ticks ;
  // metrics info
  unsigned int total_used_time ;
  unsigned int clock_init_of_task ;
  unsigned int clock_end_of_task;
  unsigned int num_activations ;
  // wait
  struct task_t *wait_queue_head;
  int wait_return;
  // sleep
  unsigned int wake_time;
} task_t ;

// estrutura que define um semáforo
typedef struct
{
  // preencher quando necessário
} semaphore_t ;

// estrutura que define um mutex
typedef struct
{
  // preencher quando necessário
} mutex_t ;

// estrutura que define uma barreira
typedef struct
{
  // preencher quando necessário
} barrier_t ;

// estrutura que define uma fila de mensagens
typedef struct
{
  // preencher quando necessário
} mqueue_t ;

#endif

