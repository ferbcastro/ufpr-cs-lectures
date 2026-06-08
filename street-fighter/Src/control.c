#include "../Include/control.h"
//#include <stdio.h> ~Testes

void startControl (control *c)
{
    c->cima = 0;
    c->baixo = 0;
    c->direita = 0;
    c->esquerda = 0;
    c->soco = 0;
    c->chute = 0;
}

void controlRight (control *c)
{
    c->direita = c->direita ^ 1;
}

void controlLeft (control *c)
{
    c->esquerda = c->esquerda ^ 1;
}

void controlUp (control *c)
{
    c->cima = c->cima ^ 1;
}

void controlDown (control *c)
{
    c->baixo = c->baixo ^ 1;
}

void controlPunch (control *c)
{
    c->soco = c->soco ^ 1;
}

void controlKick (control *c)
{
    c->chute = c->chute ^ 1;
}