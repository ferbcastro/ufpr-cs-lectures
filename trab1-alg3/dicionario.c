#include "dicionario.h"
#include "pilha.h"
#include <string.h>

int *copiaVetor (int *vet, short int tam)
{
    int *copiaVet = malloc (tam * sizeof (int));
    if (!copiaVet) {printf ("Falha ao alocar copia de vetor\n"); return NULL;}

    for (int i = 0; i < tam; i++) copiaVet[i] = vet[i];

    return copiaVet;
}

void verificaDistanciaStr (Trie Arv, char **vetPalavras, char *buffer, short int distancia)
{
    if (!buffer) {printf ("Buffer nao foi alocado\n"); return;}

    pilha pilhaAux;
    elemento *info, *novoElemento;
    int i, j, tamBuffer = (int)strlen (buffer), contador;
    int vetDistancias[tamBuffer + 1], *vetAux = NULL;
    char custo, primeiraImpressao;
    
    zeraPilha (&pilhaAux);

    /* Inicialmente o vetAux sera o vetor {0, 1, 2,..., tamBuffer}, primeira linha da matriz
     * de Levenshtein. O vetDistancias contera a distancia entre o buffer e substring atual */
    if (!(vetAux = malloc ((tamBuffer + 1) * sizeof (int))))
    {
        printf ("Erro ao alocar vetor de inteiros auxiliar\n");
        return;
    }

    for (i = 0; i <= tamBuffer; i++) vetAux[i] = i;
    vetDistancias[0] = 1;
    for (i = 0; i < NUM_CARACTERES; i++)
    {
        /* Detecta se existe alguma palavra iniciando com caracter i + 'a' - 1
         * e calcula distancia de edicao desse com as substrings do buffer */
        if (Arv.vet[i] != NULL) 
        {
            for (j = 0; j < tamBuffer; j++)
            {
                custo = ((i + 'a') != (int)buffer[j]);
                vetDistancias[j + 1] = MIN3 (vetAux[j] + custo, vetAux[j + 1] + 1, vetDistancias[j] + 1);
            }

            novoElemento = criaElemento (Arv.vet[i], copiaVetor (vetDistancias, tamBuffer + 1));
            push (&pilhaAux, novoElemento);
        }
    }
    free (vetAux);
 
    /* Calcula distancia de edicao percorrendo a arvore. Ao achar fim de palavra, 
     * se distancia calculada for menor/igual a recebida pela funcao, string eh impressa */
    primeiraImpressao = 1;
    contador = 0;
    while ((info = pull (&pilhaAux)))
    {
        vetAux = info->dists;

        if ((info->ptr->indice != -1) && (vetAux[tamBuffer] <= distancia) && contador < LIST_MAX) 
        {
            if (primeiraImpressao)
            {
                printf ("%s", vetPalavras[info->ptr->indice]);
                primeiraImpressao = 0;
            }
            else printf (", %s", vetPalavras[info->ptr->indice]);
            ++contador;
        }

        vetDistancias[0] = vetAux[0] + 1;
        for (i = 0; i < NUM_CARACTERES; i++)
        {
            if (info->ptr->vet[i] != NULL) 
            {
                for (j = 0; j < tamBuffer; j++)
                {
                    custo = ((i + 'a') != (int)buffer[j]);
                    vetDistancias[j + 1] = MIN3 (vetAux[j] + custo, vetAux[j + 1] + 1, vetDistancias[j] + 1);
                }

                novoElemento = criaElemento (info->ptr->vet[i], copiaVetor (vetDistancias, tamBuffer + 1));
                push (&pilhaAux, novoElemento);
            }
        }

        free (vetAux);
        free (info);
    }
}

void zeraTrie (Trie *Arv)
{
    for (int i = 0; i < NUM_CARACTERES; i++) Arv->vet[i] = NULL;
    Arv->indice = -1;
}

struct nodo* criaNodo ()
{
	struct nodo *raiz;

	raiz = malloc (sizeof (struct nodo));
	if (!raiz) return NULL;

	for (int i = 0; i < NUM_CARACTERES; i++)
		raiz->vet[i] = NULL;
	raiz->indice = -1;

	return (raiz);
}

void destroiTrie (Trie *raiz)
{
	if (!raiz) return;

	for (int i = 0; i < NUM_CARACTERES; i++)
	{
		if (raiz->vet[i])
		{
			destroiTrie (raiz->vet[i]);
			free (raiz->vet[i]);
		}
	}
}

struct nodo *insereNodo (struct nodo *nodo, char *str, int i, int pos)
{
    if (!nodo) nodo = criaNodo ();
    /* String foi inserida e seu indice eh colocado na arvore */
    if (pos == (int)strlen (str))
    {
        nodo->indice = i;
        return nodo;
    }

    nodo->vet[str[pos] - 'a'] = insereNodo (nodo->vet[str[pos] - 'a'], str, i, pos + 1);

    return nodo;
}

void insereTrie (char *str, Trie *Arv, int indice)
{
    insereNodo (Arv, str, indice, 0);
}