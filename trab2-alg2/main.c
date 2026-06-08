#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ordenacao.h"

int aleat (int min, int max){ return min + rand() % (max - min + 1); }

void imprimeVet (int vet[], int tam)
{
    int i;

    for (i = 0; i < tam; i++)
        printf ("%d ", vet[i]);
}

int *copiaVet (int vet1[], int num)
{
    int i;

    for (i = 0; i < num; i++)
        vet1[i] = vet2[i];
}

/* imprime tempo gasto pelo algoritmo medido */
void imprimeTempo (clock_t start, clock_t end)
{
    double total;

    total = ((double)end - start)/CLOCKS_PER_SEC;
    printf("TEMPO TOTAL: %f", total);
}

int main ()
{
    int *vet, *vetFixo;
    int tam, min, max;
    long comparacoes;
    clock_t ini, fim;
    char nome[MAX_CHAR];
    
    srand (0);

    do
    {
        printf ("DIGITE TAMANHO DO VETOR\n");
        scanf ("%d", &tam);
    } while (tam < 0);
    do
    {
        printf ("DIGITE O MIN\n");
        scanf ("%d", &min);
    } while (min < 0);
    do
    {
        printf ("DIGITE O MAX\n");
        scanf ("%d", &max);
    } while (max < 0);
    
    vetFixo = criaVet (tam, min, max);
    vet = copiaVet (vetFixo, tam);

    ini = clock ();
    comparacoes = quickSort (vet, tam);
    fim = clock ();
    imprimeVet (vet, tam);

    printf ("****************QUICK SORT****************\n");
    printf ("NUMERO DE COMPARACOES: %d", comparacoes);
    imprimeTempo (ini, fim);
    prinf ("*******************************************\n");
    vet = copiaVet (vetFixo, tam);

    ini = clock ();
    comparacoes = quickSort (vet, tam);
    fim = clock ();
    imprimeVet (vet, tam);

    printf ("****************MERGE SORT****************\n");
    printf ("NUMERO DE COMPARACOES: %d", comparacoes);
    imprimeTempo (ini, fim);
    prinf ("*******************************************\n");
    vet = copiaVet (vetFixo, tam);

    ini = clock ();
    comparacoes = quickSort (vet, tam);
    fim = clock ();
    imprimeVet (vet, tam);
    
    printf ("****************HEAP SORT****************\n");
    printf ("NUMERO DE COMPARACOES: %d", comparacoes);
    imprimeTempo (ini, fim);
    prinf ("*******************************************\n");
    vet = copiaVet (vetFixo, tam);
    
    printf ("\n");
    getNome (nome);
    printf ("Trabalho de %s\n", nome);
    printf ("GRR: %u \n\n", getGRR ());

    return 0;
}