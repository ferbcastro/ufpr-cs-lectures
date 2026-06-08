#include <stdio.h>
#include <stdlib.h>

struct nodo 
{
    int num;
    struct nodo *prox;
};

struct deque
{
    struct nodo *ini;
    struct nodo *fim;
    int tam;
};

// 0 INDICA FALHA E 1 SUCESSO NA OPERACAO

void iniciaDeque (struct deque *ptrQ)
{
    if (!ptrQ) return;

    ptrQ->ini = ptrQ->fim = NULL;
    ptrQ->tam = 0;
}

void apagaDeque (struct deque *ptrQ)
{
    struct nodo *aux;

    if (!ptrQ) return;

    // LIBERA TODA MEMORIA USADA PELOS NODOS
    while (ptrQ->ini)
    {
        aux = ptrQ->ini->prox;
        free (ptrQ->ini);
        ptrQ->ini = aux;

        --ptrQ->tam;
    }

    ptrQ->fim = NULL;
}

short int insereDequeIni (struct deque *ptrQ, int dado)
{
    struct nodo *ptrAux;
    
    if (!ptrQ) return 0;

    ptrAux = (struct nodo *)malloc (sizeof (struct nodo));
    if (!ptrAux) return 0;

    // ATUAL INICIO SE TORNA PROXIMO DO NODO
    // INICIO RECEBE NODO CRIADO
    ptrAux->prox = ptrQ->ini;
    ptrAux->num = dado;
    ptrQ->ini = ptrAux;

    // INICIO E FIM APONTAM PARA MESMO NODO 
    // AO ADICIONAR PRIMEIRO ELEMENTO
    if (!ptrQ->tam) ptrQ->fim = ptrAux;

    ++ptrQ->tam;

    return 1;
}

short int removeDequeIni (struct deque *ptrQ, struct nodo *ptrL)
{
    if (!ptrQ || !ptrQ->tam) return 0;

    // MEMORIA DO PRIMEIRO NODO EH LIBERADA
    // INICIO PASSA A SER PROXIMO DO NODO REMOVIDO
    *ptrL = *ptrQ->ini;
    free (ptrQ->ini);
    ptrQ->ini = ptrL->prox;

    // INICIO E FIM APONTAM PARA MESMO NODO SE TAMANHO
    // FOR 1, LOGO AMBOS SAO ALTERADOS PARA NULL
    if (ptrQ->tam == 1) ptrQ->fim = NULL;

    --ptrQ->tam;

    return 1;
}

short int insereDequeFim (struct deque *ptrQ, int dado)
{
    struct nodo *ptrAux;
    
    ptrAux = (struct nodo *)malloc (sizeof (struct nodo));
    if (!ptrAux) return 0;

    ptrAux->prox = NULL;
    ptrAux->num = dado;

    // AO INSERIR PRIMEIRO ELEMENTO, INICIO E FIM APONTAM 
    // PARA O NODO CRIADO. NOS DEMAIS CASOS, O NODO SE
    // TORNA PROXIMO DO ATUAL FIM E FIM RECEBE O NODO
    if (!ptrQ->tam) ptrQ->ini = ptrAux;
    else ptrQ->fim->prox = ptrAux;
    ptrQ->fim = ptrAux; \

    ++ptrQ->tam;

    return 1;
}

short int removeDequeFim (struct deque *ptrQ, struct nodo *ptrL)
{
    struct nodo *ptrAux = NULL;

    if (!ptrQ || !ptrQ->tam) return 0;

    *ptrL = *ptrQ->fim;
    // INICIO E FIM APONTAM PARA MESMO NODO SE TAMANHO
    // FOR 1, LOGO AMBOS SAO ALTERADOS PARA NULL 
    if (ptrQ->tam == 1) ptrQ->ini = NULL;
    // NOS DEMAIS CASOS, 'ptrAux' RECEBE ENDERECO DO 
    // PENULTIMO ELEMENTO E SEU PROXIMO SE TORNA NULL
    else 
    {
        ptrAux = ptrQ->ini;
        while (ptrAux->prox->prox) ptrAux = ptrAux->prox;
        ptrAux->prox = NULL;
    }
    // MEMORIA DO ULTIMO NODO EH LIBERADA E FIM APONTA 
    // PARA PENULTIMO NODO OU NULL SE TAMANHO FOR 1
    free (ptrQ->fim);
    ptrQ->fim = ptrAux;

    --ptrQ->tam;

    return 1;
}

int tamanhoDeque (struct deque *ptrQ)
{
    if (!ptrQ) return 0;

    return ptrQ->tam;
}

void imprimeDeque (struct deque *ptrQ)
{
    struct nodo *aux;

    if (!ptrQ) return;

    aux = ptrQ->ini;
    while (aux)
    {
        printf ("%d ", aux->num);
        aux = aux->prox;
    }
    printf ("\n");
}