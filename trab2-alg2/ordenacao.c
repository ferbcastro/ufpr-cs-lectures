#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "ordenacao.h"
#include "balde.h"

void getNome(char nome[]) 
{
    strncpy(nome, "Fernando de Barros Castro", MAX_CHAR);
    nome[MAX_CHAR - 1] = '\0';
}

void getNomeAlgoritmoExtra(char nomeAlg[]) 
{
    strncpy(nomeAlg, "BucketSort", MAX_CHAR);
    nomeAlg[MAX_CHAR - 1] = '\0';
}

unsigned int getGRR () { return 20232371; }

/* Inicio Merge Sort */

unsigned long Merge (int vetor[], int meio, int tam)
{
    int *vetTemp;
    int a, b, i;
    int numC = 0;

    vetTemp = (int*)malloc (tam * sizeof(int));
    if (!vetTemp)
    {
        printf ("FALHA NA ALOCACAO DE MEMORIA PARA MERGE\n");
        return -1;
    }
    
    a = i = 0;
    b = meio;
    while (a < meio && b < tam)
    {
        if (vetor[a] <= vetor[b])
        {
            vetTemp[i] = vetor[a];
            a++;
        }
        else
        {
            vetTemp[i] = vetor[b];
            b++;
        }
        i++;
        numC++;
    }

    if (a >= meio)
        for (; b < tam; b++, i++)
            vetTemp[i] = vetor[b];
    else
        for (; a < meio; a++, b++)
            vetTemp[i] = vetor[a];
    
    for (i = 0; i < tam; i++)
        vetor[i] = vetTemp[i];

    free (vetTemp);

    return numC;
}

unsigned long MergeSort (int vetor[], int tam, int *m)
{
    if (tam > 1)
    {
        *m = tam / 2;
        return MergeSort (vetor, *m, m) 
               + MergeSort (vetor, tam - *m, m) 
               + Merge (vetor, *m, tam);
    }

    return 0;
}

unsigned long mergeSort (int vetor[], int tam) 
{    
    int meio;

    return MergeSort (vetor, tam, &meio);    
}

/* Fim Merge Sort */

/* Inicio Quick Sort */

unsigned long pivo (int vet[], int tam, int *posPivo)
{
    int numC = 0;
    int esq, dir, pivo, aux;

    esq = pivo = 0;
    dir = tam - 1;
    while (esq < dir)
    {
        while (vet[esq] <= vet[pivo] && esq < tam - 1)
        {
            esq++;
            numC++;
        }
        while (vet[dir] > vet[pivo])
        {
            dir--;
            numC++;
        }
        if (esq < dir)
        {
            aux = vet[esq];
            vet[esq] = vet[dir];
            vet[dir] = aux;
        }

        /* duas comparacoes extras para nao entrar nos lacos */
        numC += 2;
    }

    aux = vet[pivo];
    vet[pivo] = vet[dir];
    vet[dir] = aux;
    *posPivo = dir;

    return numC;
}

unsigned long QuickSort (int vet[], int tam, int *posPivo)
{
    if (tam > 1)
        return pivo (vet, tam, posPivo) + QuickSort (vet, *posPivo, posPivo)
               + QuickSort (vet + *posPivo + 1, tam - *posPivo - 1, posPivo);

    return 0;
}

unsigned long quickSort (int vetor[], int tam) 
{
    int posPivo;

    return QuickSort (vetor, tam, &posPivo);        
}

/* Fim Quick Sort */

/* Inicio Heap Sort */

int nodoEsq (int i) { return (i << 1) + 1; }

int nodoDir (int i) { return (i << 1) + 2; }

unsigned long maxHeapify (int vet[], int nodoPai, int tam)
{
    int aux;
    int maior = nodoPai, numC = 0;
    int esq = nodoEsq (nodoPai);
    int dir = nodoDir (nodoPai);

    if (esq < tam || dir < tam)
    {
        if (vet[esq] > vet[nodoPai])
            maior = esq;
        else if (vet[dir] > vet[nodoPai])
            maior = dir;

        numC++;
    }
    if (maior != nodoPai)
    {
        aux = vet[nodoPai];
        vet[nodoPai] = vet[maior];
        vet[maior] = aux;
        return maxHeapify (vet, maior, tam) + numC;  
    }
}

unsigned long buildMaxHeap (int vet[], int tam)
{
    int i, numC = 0;

    for (i = tam / 2; i >= 0; i--)
        numC += maxHeapify (vet, i, tam);

    return numC; 
}

unsigned long heapSort (int vetor[], int tam) 
{
    int i, aux, numC = 0;

    numC = buildMaxHeap (vetor, tam);
    while (tam > 0)
    {
        aux = vetor[tam - 1];
        vetor[tam - 1] = vetor[0];
        vetor[0] = aux;
        numC += maxHeapify (vetor, 0, --tam); 
    }

    return numC;
}

/* Fim Heap Sort */

void countingSort (unsigned int vetor[], int tam, int maxVal)
{
    unsigned int *vetT;
    int i, *vetI;

    vetI = (int*)malloc ((maxVal + 1) * sizeof(int));
    vetT = (unsigned int*)malloc (tam * sizeof(int));
    if (!vetI || !vetT)
    {
        printf ("FALHA NA ALOCACAO DE MEMORIA PARA COUNTING SORT\n");
        return;
    }

    for (i = 0; i <= maxVal; i++)
        vetI[i] = 0;

    for (i = 0; i < tam; i++)
        vetI[vetor[i]]++;

    for (i = 1; i <= maxVal; i++)
        vetI[i] += vetI[i - 1];

    for (i = 0; i < tam; i++)
    {
        vetT[vetI[vetor[i]] - 1] = vetor[i];
        --vetI[vetor[i]];
    } 
    for (i = 0; i < tam; i++)
        vetor[i] = vetT[i];

    free (vetI);
    free (vetT);

    return;
}

/* Inicio Bucket Sort */

int maxVet (int vet[], int tam)
{
    int i, maior;

    maior = vet[0];
    for (i = 1; i < tam; i++)
        if (vet[i] > maior)
            maior = vet[i];
    
    return maior;
}

unsigned long BucketSort (int vetor[], int tam, int maior, int qtdB)
{
    int i, range, pos, numC;
    struct balde **vetL;

    pos = numC = 0;
    range = maior / qtdB;
    vetL = criaVetDeBaldes (qtdB);
    for (i = 0; i < tam; i++)
    {
        if (vetor[i] < 0)
        {
            printf ("ENTRADA INVALIDA BUCKET SORT\n");
            return -1;
        }

        insereBalde (vetL[vetor[i] / range], vetor[i]);
    }

    for (i = 0; i < qtdB; i++)
    {
        numC += ordenaBalde (vetL[i]);
        copiaBaldeEmVet (vetL[i], vetor, pos + 1);
        pos += tamanhoBalde (vetL[i]);
        destroiBalde (vetL[i]);
    }
    
    return numC;
}

unsigned long algoritmoExtra (int vetor[], int tam)
{
    int qtdB, maiorElemento = maxVet(vetor, tam);

    /* a quantidade de buckets eh 1% de tam */
    qtdB = (tam > 100) ? tam / 100 : 1;

    return BucketSort (vetor, tam, maiorElemento, qtdB);
}

/* Fim Bucket Sort */
