#ifndef __BOT__
#define __BOT__

#include "player.h"

#define NUM_NODOS 15

#define GO_TOWARD_OPONENT_OR_STAY 0
#define ATTACK_OR_MOVE_BACK 2
#define JUMP_AND_MOVE 3
#define CROUCH 4
#define DEFEND 5

#define DIST_PROP 0.05

typedef char (*functType1)(player *, player *);
typedef char (*functType2)(player *);

typedef struct node
{
    functType1 f1;
    functType2 f2;
    char functionType;
    char action;
} node;

typedef struct decisionTree
{
    node vet[NUM_NODOS];
} decisionTree;

void fillDecisionTree (decisionTree *arv);

unsigned char operateBot (player *p, player *bot, decisionTree *arv);

#endif