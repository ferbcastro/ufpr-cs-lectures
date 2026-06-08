#ifndef __ATTACK__
#define __ATTACK__

#include "./player.h"

void checkAttack (player *p, int id);

void checkDamage (player *p1, player *p2);

void drawHealthBars (ALLEGRO_BITMAP *bar, player *p1, player *p2);

void registerKeyToBuffer (player *p, int key);

unsigned char alive (player *p);

#endif