#include <stdio.h>
#include <stdlib.h>

struct nodo
{
    int num;
    struct nodo *prox;
};

struct listaC
{
    struct nodo *cabeca;
    int tam;
};

void iniciaListaC (struct listaC *ptrL)
{
    if (!ptrL) return;

    ptrL->cabeca = NULL;
    ptrL->tam = 0;
};

void apagaListaC (struct listaC *ptrL)
{
    struct nodo *aux, *cabeca;

    if (!ptrL || !ptrL->tam) return;

    // A LISTA EH PERCORRIDA ATE QUE SE CHEGUE 
    // AO MESMO ELEMENTO DO INICIO, SENDO A  
    // MEMORIA DOS NODOS ALOCADOS LIBERADA
    aux = cabeca = ptrL->cabeca;
    do
    {
        aux = ptrL->cabeca->prox;
        free (ptrL->cabeca);
        ptrL->cabeca = aux;
        
        --ptrL->tam;
    } while (aux != cabeca);
    
    ptrL->cabeca = NULL;
}

short int insereListaC (struct listaC *ptrL, int dado)
{
    struct nodo *novoN;

    if (!ptrL) return 0;

    novoN = (struct nodo*)malloc (sizeof (struct nodo));
    if (!novoN) return 0;

    // CABECA RECEBE NOVO NODO E SEU PROXIMO RECEBE SI
    // PROPRIO CASO SEJA PRIMEIRO ELEMENTO ADICIONADO
    novoN->num = dado;
    if (ptrL->tam == 0) ptrL->cabeca = novoN->prox = novoN;
    // NOS DEMAIS CASOS, UM NOVO ELEMENTO EH INSERIDO ENTRE 
    // CABECA E SEU PROXIMO, MANTENDO CABECA INALTERADO
    else 
    {
        novoN->prox = ptrL->cabeca->prox;
        ptrL->cabeca->prox = novoN;
    } 

    ++ptrL->tam;
    
    return 1;
}

short int removeListaC (struct listaC *ptrL, int dado)
{
    struct nodo **aux, *ptrTemp;
    short int achou = 0;

    if (!ptrL || !ptrL->tam) return 0;

    // 'aux' RECEBE ENDERECO DO CAMPO QUE GUARDA O PONTEIRO
    // DO PROXIMO ELEMENTO OU DO CABECA PARA PRIMEIRO NODO

    // DESSA FORMA EH POSSIVEL EDITAR CAMPO PROX OU CABECA 
    // SE O NODO POR ELE APONTADO CONTEM O DADO PROCURADO
    aux = &ptrL->cabeca;
    do
    {
        if ((*aux)->num == dado)
        {
            achou = 1;
            ptrTemp = (*aux)->prox;
            free (*aux);
            *aux = ptrTemp;
        }
        aux = &(*aux)->prox;
    } while (*aux != ptrL->cabeca && !achou);
    
    --ptrL->tam;

    return 1;
}

int tamanhoListaC (struct listaC *ptrL)
{
    if (!ptrL) return 0;

    return ptrL->tam;
}

void imprimeListaC (struct listaC *ptrL)
{
    struct nodo *aux;

    if (!ptrL || !ptrL->tam) return;

    aux = ptrL->cabeca;
    do
    {
        printf ("%d ", aux->num);
        aux = aux->prox;
    } while (aux != ptrL->cabeca);
    printf ("\n");
}