#ifndef BALDE_H_
#define BALDE_H_

struct nodo
{
    int chave;
    struct nodo *dir;
    struct nodo *esq;
};

struct balde 
{
    int tam;
    struct nodo *primeiro;
};

struct balde *criaVetDeBaldes (int qtdBaldes);

int ordenaBalde (struct balde *b);

int insereBalde (struct balde *b, int num);

void destroiBalde (struct balde *b);

void copiaBaldeEmVet (struct balde *b, int vet[], int pos);

int tamanhoBalde (struct balde *b);

#endif