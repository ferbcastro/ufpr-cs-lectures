#ifndef __CONTROL__
#define __CONTROL__

#include "globals.h"

typedef struct control
{
    unsigned char cima;
    unsigned char baixo;
    unsigned char direita;
    unsigned char esquerda;
    unsigned char soco;
    unsigned char chute;
} control;

void startControl (control *c);

void controlRight (control *c);

void controlLeft (control *c);

void controlUp (control *c);

void controlDown (control *c);

void controlPunch (control *c);

void controlKick (control *c);
#endif