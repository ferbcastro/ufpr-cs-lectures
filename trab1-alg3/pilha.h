#ifndef __PILHA__
#define __PILHA__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_TAM 1024

typedef struct elemento
{
    struct nodo *ptr;
    int *dists;
    struct elemento *prox;
} elemento;

typedef struct pilha
{
    elemento* cabeca;
} pilha;

void zeraPilha (pilha *p);

void push (pilha *p, elemento *e);

elemento* pull (pilha *p);

elemento* criaElemento (struct nodo* ptr, int *vetor);
#endif