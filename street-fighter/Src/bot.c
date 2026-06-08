#include "../Include/bot.h"
#include "../Include/attack.h"
#include "../Include/defines.h"
#include "../Include/aux.h" 
#include <allegro5/bitmap_draw.h>
#include <allegro5/keycodes.h>
#include <stdlib.h>

static inline int leftSonNode (unsigned char i) {return i * 2 + 1;}

static inline int rightSonNode (unsigned char i) {return i * 2 + 2;};

char isOponentClose (player *p, player *bot)
{
    int distX;

    if (bot->orientation == 0)
        distX = abs (p->posX - (bot->posX + bot->width * Scale (bot, infoDisp.height)));
    else
        distX = abs (bot->posX - (p->posX + p->width * Scale (p, infoDisp.height)));
    
    return (distX < (DIST_PROP * infoDisp.height) ? 1 : 0);
}

char isOponentCrouching (player *p)
{
    return (p->state == CROUCHING);
}

char isOponentAttacking (player *p)
{
    return (p->isAttacking);
}

char isOponentAttackSpecial (player *p)
{
    return (p->state == SPECIAL);
}

char isBotClosetoWall (player *bot)
{
    double scale = Scale (bot, infoDisp.height);

    if (bot->orientation == 0)
        return (bot->posX < DIST_PROP * infoDisp.height ? 1 : 0);
    else
        return ((infoDisp.width - bot->posX + bot->width * scale) < DIST_PROP * infoDisp.height ? 1 : 0);
}


void fillDecisionTree (decisionTree *arv)
{
    srand (0);

    arv->vet[0].f1 = &isOponentClose;
    arv->vet[0].functionType = 1;
    arv->vet[2].f2 = &isOponentAttacking;
    arv->vet[2].functionType = 2; 
    arv->vet[5].f2 = &isBotClosetoWall;
    arv->vet[5].functionType = 3;
    arv->vet[6].f2 = &isOponentAttackSpecial;
    arv->vet[6].functionType = 2;
    
    arv->vet[1].action = GO_TOWARD_OPONENT_OR_STAY;
    arv->vet[1].functionType = -1;
    arv->vet[11].action = ATTACK_OR_MOVE_BACK;
    arv->vet[11].functionType = -1;
    arv->vet[12].action = JUMP_AND_MOVE;
    arv->vet[12].functionType = -1; 
    arv->vet[13].action = CROUCH;
    arv->vet[13].functionType = -1;
    arv->vet[14].action = DEFEND;
    arv->vet[14].functionType = -1;
}

unsigned char operateBot (player *p, player *bot, decisionTree *arv)
{
    char isNotAction = arv->vet[0].functionType;
    unsigned char i = 0;
    int aleat;

    while (isNotAction)
    {
        switch (arv->vet[i].functionType)
        {
            case -1:
                isNotAction = 0;
                break;
            case 1:
                if (arv->vet[i].f1 (p, bot))
                    i = rightSonNode (i);
                else
                    i = leftSonNode (i);
                break;
            case 2:
                if (arv->vet[i].f2 (p))
                    i = rightSonNode (i);
                else
                    i = leftSonNode (i);
                break;
            case 3:
                if (arv->vet[i].f2 (bot))
                    i = rightSonNode (i);
                else
                    i = leftSonNode (i);
                break;
            default:
                break;
        }
    }

    startControl (&bot->controle);
    aleat = rand () % 4;
    if (aleat == 3) return 2;

    switch (arv->vet[i].action)
    {
        case GO_TOWARD_OPONENT_OR_STAY:
            aleat = rand () % 4;
            if (aleat == 0)
            {
                if (bot->orientation == ALLEGRO_FLIP_HORIZONTAL) 
                    controlLeft (&bot->controle);
                else
                    controlRight (&bot->controle);

                aleat = rand () % 2;
                if (aleat == 0)
                    controlUp (&bot->controle);
            }
            
            return 7;
        case ATTACK_OR_MOVE_BACK:
            aleat = rand () % 2;
            if (aleat == 0)
            {
                aleat = rand () % 2;
                if (aleat == 0)
                {
                    controlPunch (&bot->controle); 
                    if (bot->state == IDLE)
                        registerKeyToBuffer(bot, ALLEGRO_KEY_PAD_4); 
                }
                else
                {
                    controlKick (&bot->controle);
                    if (bot->state == IDLE)
                        registerKeyToBuffer(bot, ALLEGRO_KEY_PAD_8);
                }
                checkAttack (bot, 2);
                bot->controle.chute = 0;
                bot->controle.soco = 0;
            }
            else
            {
                if (bot->orientation == 0) 
                    controlLeft (&bot->controle);
                else 
                    controlRight (&bot->controle);
            }
            return 2;
        case JUMP_AND_MOVE:
            controlUp (&bot->controle);
            if (bot->orientation == 0)
                controlRight (&bot->controle);
            else
                controlLeft (&bot->controle);
            return 18;
        case CROUCH:
            controlDown (&bot->controle);
            return 8;
        case DEFEND:
            if (bot->orientation == 0)
                controlLeft (&bot->controle);
            else
                controlRight (&bot->controle);
            return 10;
    }

    return 2;
}