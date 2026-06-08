#include <stdio.h>
#include <stdlib.h>

struct nodo
{
    int num;
    struct nodo *prox;
};

struct listaSimples
{
    int tam;
    struct nodo *ini;
};

void iniciaListaD (struct listaSimples *ptrD)
{
    if (!ptrD) return;

    ptrD->ini = NULL;
    ptrD->tam = 0;
};

void apagaListaD (struct listaSimples *ptrD)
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

short int insereListaD (struct listaSimples *ptrD, int dado)
{
    struct nodo *novoN;

    if (!ptrD) return 0;

    novoN = (struct nodo*)malloc (sizeof (struct nodo));
    if (!novoN) return 0;

    // OS NODOS SAO INSERIDOS NO INICIO DA LISTA, DE  
    // FORMA QUE SEU PROXIMO RECEBE O ATUAL PRIMEIRO
    // E ANTERIOR NULL POR SER NOVO PRIMEIRO
    novoN->num = dado;
    novoN->prox = ptrD->ini;
    ptrD->ini = novoN;

    ++ptrD->tam;

    return 1;
}

short int removeListaD (struct listaSimples *ptrD, int dado)
{
    struct nodo **aux, *ptrTemp;
    short int achou = 0;

    if (!ptrD) return 0;

    // 'aux' RECEBE ENDERECO DO CAMPO QUE GUARDA O PONTEIRO
    // DO PROXIMO ELEMENTO OU DO CABECA PARA PRIMEIRO NODO

    // DESSA FORMA EH POSSIVEL EDITAR CAMPO PROX OU CABECA 
    // SE O NODO POR ELE APONTADO CONTEM O DADO PROCURADO
    aux = &ptrD->ini;
    while (*aux && !achou)
    {
        if ((*aux)->num == dado)
        {
            achou = 1;
            ptrTemp = (*aux)->prox;
            free (*aux);
            *aux = ptrTemp;
        }

        aux = &(*aux)->prox;
    }

    --ptrD->tam;

    return 1;
}

int tamanhoListaD (struct listaSimples *ptrD)
{
    if (!ptrD) return 0;

    return ptrD->tam;
}

void imprimeListaD (struct listaSimples *ptrD)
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