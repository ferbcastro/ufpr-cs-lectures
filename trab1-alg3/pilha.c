#include "pilha.h"

void zeraPilha (pilha *p) {p->cabeca = NULL;}

void push (pilha *p, elemento *e)
{
    if (!e) return;

    e->prox = p->cabeca;
    p->cabeca = e;
}

elemento* pull (pilha *p)
{
    elemento *ptrElemento;

    if (!p->cabeca) return NULL;

    ptrElemento = p->cabeca;
    p->cabeca = p->cabeca->prox;

    return ptrElemento;
}

elemento* criaElemento (struct nodo* ptr, int *vetor)
{
    elemento *novoElemento = malloc (sizeof (elemento));
    if (!novoElemento) {printf ("Falha ao alocar na pilha\n"); return NULL;}

    novoElemento->dists = vetor;
    novoElemento->ptr = ptr;

    return novoElemento;
}
