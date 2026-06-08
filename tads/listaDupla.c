#include <stdio.h>
#include <stdlib.h>

struct nodo
{
    int num;
    struct nodo *prox;
    struct nodo *ant;
};

struct listaDupla
{
    int tam;
    struct nodo *ini;
};

void iniciaListaD (struct listaDupla *ptrD)
{
    if (!ptrD) return;

    ptrD->ini = NULL;
    ptrD->tam = 0;
};

void apagaListaD (struct listaDupla *ptrD)
{
    struct nodo *aux;

    if (!ptrD) return;

    // MEMORIA DOS NODOS ALOCADOS EH LIBERADA 
    while (ptrD->ini)
    {
        aux = ptrD->ini->prox;
        free (ptrD->ini);
        ptrD->ini = aux;

        --ptrD->tam;
    }
}

short int insereListaD (struct listaDupla *ptrD, int dado)
{
    struct nodo *novoN;

    if (!ptrD) return 0;

    novoN = (struct nodo*)malloc (sizeof (struct nodo));
    if (!novoN) return 0;

    // OS NODOS SAO INSERIDOS NO INICIO DA LISTA, DE  
    // FORMA QUE SEU PROXIMO RECEBE O ATUAL PRIMEIRO
    // E ANTERIOR NULL POR SER NOVO PRIMEIRO
    novoN->num = dado;
    novoN->ant = NULL;
    novoN->prox = ptrD->ini;
    ptrD->ini = novoN;

    // CASO HAJA MAIS DE 1 ELEMENTO, O ANTERIOR
    // DO AGORA SEGUNDO ELEMENTO DEVE SER ALTERADO 
    // PARA APONTAR PARA O NOVO PRIMEIRO ELEMENTO
    if (ptrD->tam) novoN->prox->ant = novoN;

    ++ptrD->tam;

    return 1;
}

short int removeListaD (struct listaDupla *ptrD, int dado)
{
    struct nodo *aux, *ptrTemp;
    short int achou = 0;

    if (!ptrD) return 0;

    //
    aux = ptrD->ini;
    while (aux && !achou)
    {
        if (aux->num == dado)
        {
            achou = 1;
            ptrTemp = aux->prox;
            ptrTemp->ant = aux->ant;
            free (aux);
            ptrTemp->ant->prox = ptrTemp;
        }

        aux = aux->prox;
    }

    --ptrD->tam;

    return 1;
}

int tamanhoListaD (struct listaDupla *ptrD)
{
    if (!ptrD) return 0;

    return ptrD->tam;
}

void imprimeListaD (struct listaDupla *ptrD)
{
    struct nodo *aux;

    if (!ptrD) return;

    aux = ptrD->ini;
    while (aux)
    {
        printf ("%d ", aux->num);
        aux = aux->prox;
    }
    printf ("\n");
}