#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "dicionario.h"

#define TAM_MAX 1024

char obtemLinhaArq (FILE *arquivo, char *buffer)
{
    int ret;
    if (!arquivo || !buffer) return 0;

    ret = fscanf (arquivo, "%1023[^\n]", buffer);
    if (ret == EOF) return 0;
    fseek (arquivo, 1, SEEK_CUR);

    return 1;
}

void normalizaString (char *str)
{
    size_t tam = strlen (str) + 1;
    wchar_t* stringWide = malloc (tam * sizeof (wchar_t));
    void *ptrW = stringWide;
    char vetF[] =
    {
        97,  98,  99,  100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110,               // A - Z 
        111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122,                         // A - Z
        32,  32,  32,  32,  32,  32,                                                        // simbolos
        97,  98,  99,  100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110,               // a - z
        111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122,                         // a - z 
        32,  32,  32,  32,                                                                  // simbolos
        0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,       // controle nao ascii
        0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  // controle nao ascii
        32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,      // simbolos
        32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,  32,      // simbolos
        97,  97,  97,  97,  97,  97,  97,  99,  101, 101, 101, 101, 105, 105, 105, 105,     // caracteres com acento cedilha e simbolos
        100, 110, 111, 111, 111, 111, 111, 32,  111, 117, 117, 117, 117, 121, 98,  98,  97, // caracteres com acento cedilha e simbolos
        97,  97,  97,  97,  97,  97,  99,  101, 101, 101, 101, 105, 105, 105, 105, 111,     // caracteres com acento cedilha e simbolos
        110, 111, 111, 111, 111, 111, 32,  111, 117, 117, 117, 117, 121, 98,  121           // caracteres com acento cedilha e simbolos
    };

    mbstowcs (stringWide, str, tam);

    while (*stringWide != '\0')
    {
        *str = vetF[*stringWide - 'A'];
        ++stringWide;
        ++str;
    }
    *str = '\0';

    free (ptrW);
} 

int main ()
{
    Trie dicionario;
    FILE *consultas;
    short int distancia;
    char buffer[TAM_MAX], **vetStr;
    size_t i = 0, qtdPalavras = 10;

    setlocale (LC_ALL, "pt_BR.UTF-8");
    zeraTrie (&dicionario);

    vetStr = malloc (qtdPalavras * sizeof (char *));
    if (!vetStr) return 1;

    while (scanf ("%1023s", buffer) != EOF)
    {
        vetStr[i] = strdup (buffer);
        normalizaString (buffer);
        insereTrie (buffer, &dicionario, i++);
        if (i >= (qtdPalavras / 2))
        {
            qtdPalavras *= 2;
            vetStr = realloc (vetStr, qtdPalavras * sizeof (char*));
        }
    }

    consultas = fopen ("consultas.txt", "r");
    if (!consultas) {printf ("Erro ao abrir arquivo de consulta\n"); exit (1);}
    while (obtemLinhaArq (consultas, buffer))
    {
        buffer[strlen(buffer) - 2] = '\0';
        distancia = atoi (buffer + strlen(buffer) + 1);

        printf ("%s:", buffer);
        normalizaString (buffer);
        verificaDistanciaStr (dicionario, vetStr, buffer, distancia);
        printf ("\n"); 
    }

    qtdPalavras = i;
    for (i = 0; i < qtdPalavras; i++) free (vetStr[i]);
    free (vetStr);
    fclose (consultas);
    destroiTrie (&dicionario); 

    return 0;
}