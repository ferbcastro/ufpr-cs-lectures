#ifndef __PLAYER__
#define __PLAYER__

#include "./control.h"
#include "./menu.h"
#include "./defines.h"
#include <allegro5/bitmap_draw.h>
#include <allegro5/allegro5.h>

//====================================================
// Caixas de colisao
//====================================================
typedef struct box
{
    short int x;
    short int y;
    short int width;
    short int height;
} box;
typedef box HitBox;
typedef box HurtBox;

//====================================================
// Informacoes ligadas ao sprite atual
//====================================================
struct info
{
    short int x;
    short int y;
    short int w;
    short int h;
    short int xoff0;
    short int xoff1;
    HitBox hitB;
    HurtBox hurtB;
};
typedef struct SpriteInfo
{
    ALLEGRO_BITMAP *sprites;
    struct info prop[NUM_STATES][SPRITE_INDEX_MAX];
    short int x;
    short int y;
} SpriteInfo;

//====================================================
// Player
//====================================================
typedef struct player
{
    HitBox hitB;
    HurtBox hurtB;
    SpriteInfo spInf;
    control controle;
    float idealsize;
    short int life;
    unsigned char orientation;
    unsigned char spriteIndex;
    unsigned char state;
    unsigned char isAttacking;
    unsigned char id;
    short int victories;
    int attackBuffer[TAM_ATTACK_BUFFER];
    int speedYAxis;
    int frame;
    int width;
    int height;
    int posX;
    int posY;
} player;

void createPlayer (player *p, char player);

void destroyPlayer (player *p);

unsigned char freezePlayers (player *p1, player *p2);

void changePosition (player *p, int id, unsigned char freeze);

void changeSprite (player *p, int id);

void updateFrame (player *p);

void checkPositions (player *p1, player *p2);

void resetPlayers (player *p1, player *p2);

void resizeDisplay (player *p1, player *p2);

#endif