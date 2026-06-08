#include <stdlib.h>
#include "balde.h"

struct balde **criaVetDeBaldes (int qtdBaldes)
{
    int i;
    struct balde **vetTemp;

    vetTemp = (struct balde **)malloc ((qtdBaldes + 1) * sizeof(struct balde *));
    if (!vetTemp)
        return NULL;
    
    for (i = 0; i <= qtdBaldes; i++)
    {
        vetTemp[i] = (struct balde *)malloc (sizeof (struct balde));
        if (!vetTemp[i])
        {
            printf ("FALHA AO ALOCAR BALDE\n");
            return -1;
        }
        vetTemp[i]->tam = 0;
        vetTemp[i]->primeiro = NULL;
    }

    return vetTemp; 
}

int ordenaBalde (struct balde *b)
{

}

int insereBalde (struct balde *b, int num)
{

}

void destroiBalde (struct balde *b)
{

}

void copiaBaldeEmVet (struct balde *b, int vet[], int pos)
{

}

int tamanhoBalde (struct balde *b)
{

}