#include <stdio.h>
#include <stdlib.h>

struct nodo
{
    int num;
    struct nodo *prox;
};

struct filaS
{
    struct nodo *ini;
    struct nodo *fim;
    int tam;
};

void iniciaFila (struct filaS *ptrF)
{
    if (!ptrF) return;

    ptrF->ini = ptrF->fim = NULL;
    ptrF->tam = 0;
};

void apagaFila (struct filaS *ptrF)
{
    struct nodo *aux;

    if (!ptrF) return;

    // LIBERA TODA MEMORIA USADA PELOS NODOS
    while (ptrF->ini)
    {
        aux = ptrF->ini->prox;
        free (ptrF->ini);
        ptrF->ini = aux;

        --ptrF->tam;
    }

    ptrF->fim = NULL;
}

short int insereFila (struct filaS *ptrF, int dado)
{
    struct nodo *novoN;

    if (!ptrF) return 0;

    novoN = (struct nodo*)malloc (sizeof (struct nodo));
    if (!novoN) return 0;

    novoN->num = dado;
    novoN->prox = NULL;
    
    // INICIO E FIM DEVEM APONTAR PARA NOVO NODO CASO 
    // TAMANHO SEJA 0. NOS DEMAIS CASOS, NODO CRIADO SE
    // TORNA PROXIMO DO ATUAL FIM E FIM EH ATUALIZADO
    if (!ptrF->tam) ptrF->ini = novoN;
    else ptrF->fim->prox = novoN;
    ptrF->fim = novoN;

    ++ptrF->tam;

    return 1;
}

short int removeFila (struct filaS *ptrF)
{
    struct nodo *aux;

    if (!ptrF || !ptrF->tam) return 0;

    // MEMORIA DO PRIMEIRO NODO EH LIBERADA E
    // O PROXIMO DESSE SE TORNA NOVO INICIO
    aux = ptrF->ini->prox;
    free (ptrF->ini);
    ptrF->ini = aux;

    --ptrF->tam;

    return 1;
}

int tamanhoFila (struct filaS *ptrF)
{
    if (!ptrF) return 0;

    return ptrF->tam;
}

void imprimeFila (struct filaS *ptrF)
{
    struct nodo *aux;

    if (!ptrF) return;

    aux = ptrF->ini;
    while (aux)
    {
        printf ("%d ", aux->num);
        aux = aux->prox;
    }
    printf ("\n");
}

int main ()
{
    struct filaS fS;

    iniciaFila (&fS);
    insereFila (&fS, 1);
    insereFila (&fS, 2);
    insereFila (&fS, 3);
    imprimeFila (&fS);
    removeFila (&fS);
    imprimeFila (&fS);
    printf ("%d\n", tamanhoFila (&fS));
    apagaFila (&fS);
}