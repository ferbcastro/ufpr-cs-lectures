#ifndef __DICIONARIO__
#define __DICIONARIO__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_CARACTERES 26
#define LIST_MAX 20
#define min(a, b) (a < b ? a : b)
#define max(a, b) (a > b ? a : b)
#define MIN3(a, b, c) (a > b ? (b < c ? b : c) : (a < c ? a : c));

struct nodo
{
    struct nodo* vet[NUM_CARACTERES];
	int indice;
};

typedef struct nodo Trie;

// Calcula a distancia de edicao entre duas strings
void verificaDistanciaStr (Trie Arv, char **vetPalavras, char *buffer, short int distancia);

// Cria um nodo do tipo Trie
struct nodo* criaNodo ();

// Destroi a arvore Trie
void destroiTrie (Trie *raiz);

// Insere palavras na Trie
// ex: insereTrie ("abacaxi", &raiz);
void insereTrie (char *str, Trie *Arv, int indice);

void zeraTrie (Trie *Arv);

#endif
