#include <stdio.h>
#include <stdlib.h>

struct nodo
{
    int num;
    struct nodo *prox;
};

struct pilhaS 
{
    struct nodo *ini;
    int tam;
};

void iniciaPilha (struct pilhaS *ptrP)
{
    if (!ptrP) return;

    ptrP->ini = NULL;
    ptrP->tam = 0;
};

void apagaPilha (struct pilhaS *ptrP)
{
    struct nodo *aux;

    if (!ptrP) return;

    while (ptrP->ini)
    {
        aux = ptrP->ini->prox;
        free (ptrP->ini);
        ptrP->ini = aux;

        --ptrP->tam;
    }
}

short int inserePilha (struct pilhaS *ptrP, int dado)
{
    struct nodo *novoN;

    if (!ptrP) return 0;

    novoN = (struct nodo*)malloc (sizeof (struct nodo));
    if (!novoN) return 0;

    novoN->num = dado;
    novoN->prox = ptrP->ini;
    ptrP->ini = novoN;

    ++ptrP->tam;

    return 1;
}

short int removePilha (struct pilhaS *ptrP)
{
    struct nodo *aux;

    if (!ptrP || !ptrP->tam) return 0;

    aux = ptrP->ini->prox;
    free (ptrP->ini);
    ptrP->ini = aux;

    --ptrP->tam;

    return 1;
}

int tamanhoPilha (struct pilhaS *ptrP)
{
    if (!ptrP) return 0;

    return ptrP->tam;
}

void imprimePilha (struct pilhaS *ptrP)
{
    struct nodo *aux;

    if (!ptrP) return;

    aux = ptrP->ini;
    while (aux)
    {
        printf ("%d ", aux->num);
        aux = aux->prox;
    }
    printf ("\n");
}

int main ()
{
    struct pilhaS pS;

    iniciaPilha (&pS);
    inserePilha (&pS, 1);
    inserePilha (&pS, 2);
    inserePilha (&pS, 3);
    imprimePilha (&pS);
    removePilha (&pS);
    imprimePilha (&pS);
    printf ("%d\n", tamanhoPilha (&pS));
    apagaPilha (&pS);
}