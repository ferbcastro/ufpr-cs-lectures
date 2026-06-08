#ifndef __AUX__
#define __AUX__

#include <stdio.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include "globals.h"
#include "player.h" 

void liberaMemoria ();

void falha (char *str);

void fadeOut (ALLEGRO_BITMAP* tela);

void fadeMusic (ALLEGRO_AUDIO_STREAM* musica);

void flipDisplaySize ();

double Scale (player *p, int h);

int IniPosY (int h, player *p);

void setSprite (player *p);
#endif