#include "../Include/sprites_aux.h"
#include <allegro5/bitmap_draw.h>

void fillSpritesRyu (player *p)
{
    /*-----------------------IDLE-----------------------*/
    p->spInf.prop[IDLE][0].x = 6;
    p->spInf.prop[IDLE][0].y = 18;
    p->spInf.prop[IDLE][0].w = 43;
    p->spInf.prop[IDLE][0].h = 81;
    p->spInf.prop[IDLE][0].hurtB.x = 6;
    p->spInf.prop[IDLE][0].hurtB.y = 0;
    p->spInf.prop[IDLE][0].hurtB.height = 78;
    p->spInf.prop[IDLE][0].hurtB.width = 28; 

    p->spInf.prop[IDLE][1].x = 55;
    p->spInf.prop[IDLE][1].y = 19;
    p->spInf.prop[IDLE][1].w = 43;
    p->spInf.prop[IDLE][1].h = 80;
    p->spInf.prop[IDLE][1].hurtB.x = 6;
    p->spInf.prop[IDLE][1].hurtB.y = 0;
    p->spInf.prop[IDLE][1].hurtB.height = 77;
    p->spInf.prop[IDLE][1].hurtB.width = 27;

    p->spInf.prop[IDLE][2].x = 105;
    p->spInf.prop[IDLE][2].y = 18;
    p->spInf.prop[IDLE][2].w = 43;
    p->spInf.prop[IDLE][2].h = 81;
    p->spInf.prop[IDLE][2].hurtB.x = 6;
    p->spInf.prop[IDLE][2].hurtB.y = 0;
    p->spInf.prop[IDLE][2].hurtB.height = 78;
    p->spInf.prop[IDLE][2].hurtB.width = 28;

    p->spInf.prop[IDLE][3].x = 154;
    p->spInf.prop[IDLE][3].y = 17;
    p->spInf.prop[IDLE][3].w = 43;
    p->spInf.prop[IDLE][3].h = 82;
    p->spInf.prop[IDLE][3].hurtB.x = 6;
    p->spInf.prop[IDLE][3].hurtB.y = 0;
    p->spInf.prop[IDLE][3].hurtB.height = 79;
    p->spInf.prop[IDLE][3].hurtB.width = 28;

    /*--------------------CROUCHING--------------------*/
    p->spInf.prop[CROUCHING][0].x = 1160;
    p->spInf.prop[CROUCHING][0].y = 44;
    p->spInf.prop[CROUCHING][0].w = 43;
    p->spInf.prop[CROUCHING][0].h = 55;
    p->spInf.prop[CROUCHING][0].hurtB.x = 12;
    p->spInf.prop[CROUCHING][0].hurtB.y = 0;
    p->spInf.prop[CROUCHING][0].hurtB.height = 52;
    p->spInf.prop[CROUCHING][0].hurtB.width = 28;

    /*---------------------JUMPING---------------------*/
    p->spInf.prop[JUMPING][0].x = 545;
    p->spInf.prop[JUMPING][0].y = 17;
    p->spInf.prop[JUMPING][0].w = 29;
    p->spInf.prop[JUMPING][0].h = 78;
    p->spInf.prop[JUMPING][0].hurtB.x = 0;
    p->spInf.prop[JUMPING][0].hurtB.y = 0;
    p->spInf.prop[JUMPING][0].hurtB.height = 52;
    p->spInf.prop[JUMPING][0].hurtB.width = 29;

    p->spInf.prop[JUMPING][1].x = 582;
    p->spInf.prop[JUMPING][1].y = 19;
    p->spInf.prop[JUMPING][1].w = 31;
    p->spInf.prop[JUMPING][1].h = 67;
    p->spInf.prop[JUMPING][1].hurtB.x = 0;
    p->spInf.prop[JUMPING][1].hurtB.y = 0;
    p->spInf.prop[JUMPING][1].hurtB.height = 49;
    p->spInf.prop[JUMPING][1].hurtB.width = 26;

    p->spInf.prop[JUMPING][2].x = 619;
    p->spInf.prop[JUMPING][2].y = 17;
    p->spInf.prop[JUMPING][2].w = 29;
    p->spInf.prop[JUMPING][2].h = 78;
    p->spInf.prop[JUMPING][2].hurtB.x = 0;
    p->spInf.prop[JUMPING][2].hurtB.y = 0;
    p->spInf.prop[JUMPING][2].hurtB.height = 51;
    p->spInf.prop[JUMPING][2].hurtB.width = 26;

    /*--------------------LEFT PUNCH--------------------*/
    p->spInf.prop[PUNCHING][0].x = 3;
    p->spInf.prop[PUNCHING][0].y = 134;
    p->spInf.prop[PUNCHING][0].w = 43;
    p->spInf.prop[PUNCHING][0].h = 81;
    p->spInf.prop[PUNCHING][0].hurtB.x = 7;
    p->spInf.prop[PUNCHING][0].hurtB.y = 0;
    p->spInf.prop[PUNCHING][0].hurtB.height = 78;
    p->spInf.prop[PUNCHING][0].hurtB.width = 27;
    p->spInf.prop[PUNCHING][0].xoff0 = 0;

    p->spInf.prop[PUNCHING][1].x = 52;
    p->spInf.prop[PUNCHING][1].y = 134;
    p->spInf.prop[PUNCHING][1].w = 57;
    p->spInf.prop[PUNCHING][1].h = 81;
    p->spInf.prop[PUNCHING][1].hitB.x = 52;
    p->spInf.prop[PUNCHING][1].hitB.y = 14;
    p->spInf.prop[PUNCHING][1].hitB.height = 7;
    p->spInf.prop[PUNCHING][1].hitB.width = 5;
    p->spInf.prop[PUNCHING][1].hurtB.x = 9;
    p->spInf.prop[PUNCHING][1].hurtB.y = 0;
    p->spInf.prop[PUNCHING][1].hurtB.height = 78;
    p->spInf.prop[PUNCHING][1].hurtB.width = 25;
    p->spInf.prop[PUNCHING][1].xoff0 = 0;

    p->spInf.prop[PUNCHING][2].x = 117;
    p->spInf.prop[PUNCHING][2].y = 134;
    p->spInf.prop[PUNCHING][2].w = 43;
    p->spInf.prop[PUNCHING][2].h = 81;
    p->spInf.prop[PUNCHING][2].hurtB.x = 7;
    p->spInf.prop[PUNCHING][2].hurtB.y = 0;
    p->spInf.prop[PUNCHING][2].hurtB.height = 78;
    p->spInf.prop[PUNCHING][2].hurtB.width = 27;
    p->spInf.prop[PUNCHING][2].xoff0 = 0;

    /*--------------------RIGHT PUNCH--------------------*/
    p->spInf.prop[PUNCHING][3].x = 218;
    p->spInf.prop[PUNCHING][3].y = 130;
    p->spInf.prop[PUNCHING][3].w = 51;
    p->spInf.prop[PUNCHING][3].h = 85;
    p->spInf.prop[PUNCHING][3].hurtB.x = 15;
    p->spInf.prop[PUNCHING][3].hurtB.y = 0;
    p->spInf.prop[PUNCHING][3].hurtB.height = 81;
    p->spInf.prop[PUNCHING][3].hurtB.width = 29;
    p->spInf.prop[PUNCHING][3].xoff1 = 0;

    p->spInf.prop[PUNCHING][4].x = 274;
    p->spInf.prop[PUNCHING][4].y = 130;
    p->spInf.prop[PUNCHING][4].w = 72;
    p->spInf.prop[PUNCHING][4].h = 85;
    p->spInf.prop[PUNCHING][4].hurtB.x = 18;
    p->spInf.prop[PUNCHING][4].hurtB.y = 0;
    p->spInf.prop[PUNCHING][4].hurtB.height = 81;
    p->spInf.prop[PUNCHING][4].hurtB.width = 28;
    p->spInf.prop[PUNCHING][4].hitB.x = 66;
    p->spInf.prop[PUNCHING][4].hitB.y = 14;
    p->spInf.prop[PUNCHING][4].hitB.width = 6;
    p->spInf.prop[PUNCHING][4].hitB.height = 7;
    p->spInf.prop[PUNCHING][4].xoff1 = 22;

    p->spInf.prop[PUNCHING][5].x = 353;
    p->spInf.prop[PUNCHING][5].y = 130;
    p->spInf.prop[PUNCHING][5].w = 51;
    p->spInf.prop[PUNCHING][5].h = 85;
    p->spInf.prop[PUNCHING][5].hurtB.x = 15;
    p->spInf.prop[PUNCHING][5].hurtB.y = 0;
    p->spInf.prop[PUNCHING][5].hurtB.height = 81;
    p->spInf.prop[PUNCHING][5].hurtB.width = 26;
    p->spInf.prop[PUNCHING][5].xoff1 = 0;

    /*-------------------CROUCH PUNCH--------------------*/
    p->spInf.prop[PUNCHING][6].x = 9;
    p->spInf.prop[PUNCHING][6].y = 419;
    p->spInf.prop[PUNCHING][6].w = 47;
    p->spInf.prop[PUNCHING][6].h = 55;
    p->spInf.prop[PUNCHING][6].hurtB.x = 11; 
    p->spInf.prop[PUNCHING][6].hurtB.y = 0;
    p->spInf.prop[PUNCHING][6].hurtB.height = 52; 
    p->spInf.prop[PUNCHING][6].hurtB.width = 33;
    p->spInf.prop[PUNCHING][6].xoff0 = 0;
    p->spInf.prop[PUNCHING][6].xoff1 = 4;

    p->spInf.prop[PUNCHING][7].x = 61;
    p->spInf.prop[PUNCHING][7].y = 419;
    p->spInf.prop[PUNCHING][7].w = 62;
    p->spInf.prop[PUNCHING][7].h = 55;
    p->spInf.prop[PUNCHING][7].hurtB.x = 11;
    p->spInf.prop[PUNCHING][7].hurtB.y = 0;
    p->spInf.prop[PUNCHING][7].hurtB.height = 52; 
    p->spInf.prop[PUNCHING][7].hurtB.width = 30;
    p->spInf.prop[PUNCHING][7].hitB.x = 56;
    p->spInf.prop[PUNCHING][7].hitB.y = 12; 
    p->spInf.prop[PUNCHING][7].hitB.width = 6;
    p->spInf.prop[PUNCHING][7].hitB.height = 7;
    p->spInf.prop[PUNCHING][7].xoff0 = 0;
    p->spInf.prop[PUNCHING][7].xoff1 = 15;

    p->spInf.prop[PUNCHING][8].x = 127;
    p->spInf.prop[PUNCHING][8].y = 419;
    p->spInf.prop[PUNCHING][8].w = 47;
    p->spInf.prop[PUNCHING][8].h = 55;
    p->spInf.prop[PUNCHING][8].hurtB.x = 13;
    p->spInf.prop[PUNCHING][8].hurtB.y = 0;
    p->spInf.prop[PUNCHING][8].hurtB.height = 52; 
    p->spInf.prop[PUNCHING][8].hurtB.width = 26;
    p->spInf.prop[PUNCHING][8].xoff0 = 0;
    p->spInf.prop[PUNCHING][8].xoff1 = 0;


    /*-----------------------BLOCK-----------------------*/
    p->spInf.prop[BLOCKING][0].x = 1211;
    p->spInf.prop[BLOCKING][0].y = 16;
    p->spInf.prop[BLOCKING][0].w = 43;
    p->spInf.prop[BLOCKING][0].h = 83;

    p->spInf.prop[BLOCKING][1].x = 1260;
    p->spInf.prop[BLOCKING][1].y = 38;
    p->spInf.prop[BLOCKING][1].w = 43;
    p->spInf.prop[BLOCKING][1].h = 61;

    /*------------------------HIT-------------------------*/
    p->spInf.prop[RECOVERING][0].x = 5;
    p->spInf.prop[RECOVERING][0].y = 760;
    p->spInf.prop[RECOVERING][0].w = 43;
    p->spInf.prop[RECOVERING][0].h = 76;
    p->spInf.prop[RECOVERING][0].hurtB.x = 0;
    p->spInf.prop[RECOVERING][0].hurtB.y = 0;
    p->spInf.prop[RECOVERING][0].hurtB.height = 72; 
    p->spInf.prop[RECOVERING][0].hurtB.width = 25;

    p->spInf.prop[RECOVERING][1].x = 451;
    p->spInf.prop[RECOVERING][1].y = 774;
    p->spInf.prop[RECOVERING][1].w = 45; 
    p->spInf.prop[RECOVERING][1].h = 62;
    p->spInf.prop[RECOVERING][1].hurtB.x = 0;
    p->spInf.prop[RECOVERING][1].hurtB.y = 4;
    p->spInf.prop[RECOVERING][1].hurtB.height = 56;
    p->spInf.prop[RECOVERING][1].hurtB.width = 28;

    /*-----------------------KICK-------------------------*/
    p->spInf.prop[KICKING][0].x = 6;
    p->spInf.prop[KICKING][0].y = 261;
    p->spInf.prop[KICKING][0].w = 49;
    p->spInf.prop[KICKING][0].h = 85;
    p->spInf.prop[KICKING][0].hurtB.x = 0;
    p->spInf.prop[KICKING][0].hurtB.y = 0;
    p->spInf.prop[KICKING][0].hurtB.height = 80;
    p->spInf.prop[KICKING][0].hurtB.width = 31;
    p->spInf.prop[KICKING][0].xoff0 = 6;
    p->spInf.prop[KICKING][0].xoff1 = 0;

    p->spInf.prop[KICKING][1].x = 62;
    p->spInf.prop[KICKING][1].y = 259;
    p->spInf.prop[KICKING][1].w = 67;
    p->spInf.prop[KICKING][1].h = 87;
    p->spInf.prop[KICKING][1].hurtB.x = 0;
    p->spInf.prop[KICKING][1].hurtB.y = 0;
    p->spInf.prop[KICKING][1].hurtB.height = 83;
    p->spInf.prop[KICKING][1].hurtB.width = 35;
    p->spInf.prop[KICKING][1].hitB.x = 59;
    p->spInf.prop[KICKING][1].hitB.y = 2;
    p->spInf.prop[KICKING][1].hitB.height = 8;
    p->spInf.prop[KICKING][1].hitB.width = 8;
    p->spInf.prop[KICKING][1].xoff0 = 11;
    p->spInf.prop[KICKING][1].xoff1 = 5;

    p->spInf.prop[KICKING][2].x = 135;
    p->spInf.prop[KICKING][2].y = 261;
    p->spInf.prop[KICKING][2].w = 49;
    p->spInf.prop[KICKING][2].h = 85;
    p->spInf.prop[KICKING][2].hurtB.x = 0;
    p->spInf.prop[KICKING][2].hurtB.y = 0;
    p->spInf.prop[KICKING][2].hurtB.height = 80;
    p->spInf.prop[KICKING][2].hurtB.width = 31;
    p->spInf.prop[KICKING][2].xoff0 = 0;
    p->spInf.prop[KICKING][2].xoff1 = 0;

    /*---------------------SPECIAL-----------------------*/
    p->spInf.prop[SPECIAL][0].x = 1044;
    p->spInf.prop[SPECIAL][0].y = 491;
    p->spInf.prop[SPECIAL][0].w = 65;
    p->spInf.prop[SPECIAL][0].h = 123;
    p->spInf.prop[SPECIAL][0].hurtB.x = 10;
    p->spInf.prop[SPECIAL][0].hurtB.y = 5;
    p->spInf.prop[SPECIAL][0].hurtB.height = 45;
    p->spInf.prop[SPECIAL][0].hurtB.width = 31;
    p->spInf.prop[SPECIAL][0].hitB.x = 57;
    p->spInf.prop[SPECIAL][0].hitB.y = 32;
    p->spInf.prop[SPECIAL][0].hitB.height = 14;
    p->spInf.prop[SPECIAL][0].hitB.width = 8;

    p->spInf.prop[SPECIAL][1].x = 1116;
    p->spInf.prop[SPECIAL][1].y = 495;
    p->spInf.prop[SPECIAL][1].w = 41;
    p->spInf.prop[SPECIAL][1].h = 119;
    p->spInf.prop[SPECIAL][1].hurtB.x = 3;
    p->spInf.prop[SPECIAL][1].hurtB.y = 1;
    p->spInf.prop[SPECIAL][1].hurtB.height = 47;
    p->spInf.prop[SPECIAL][1].hurtB.width = 31;

    p->spInf.prop[SPECIAL][2].x = 1163;
    p->spInf.prop[SPECIAL][2].y = 497;
    p->spInf.prop[SPECIAL][2].w = 67;
    p->spInf.prop[SPECIAL][2].h = 117;
    p->spInf.prop[SPECIAL][2].hurtB.x = 24;
    p->spInf.prop[SPECIAL][2].hurtB.y = 0;
    p->spInf.prop[SPECIAL][2].hurtB.height = 43;
    p->spInf.prop[SPECIAL][2].hurtB.width = 27;
    p->spInf.prop[SPECIAL][2].hitB.x = 11;
    p->spInf.prop[SPECIAL][2].hitB.y = 31;
    p->spInf.prop[SPECIAL][2].hitB.height = 11;
    p->spInf.prop[SPECIAL][2].hitB.width = 11;

    p->spInf.prop[SPECIAL][3].x = 1235;
    p->spInf.prop[SPECIAL][3].y = 497;
    p->spInf.prop[SPECIAL][3].w = 41;
    p->spInf.prop[SPECIAL][3].h = 117;
    p->spInf.prop[SPECIAL][3].hurtB.x = 9;
    p->spInf.prop[SPECIAL][3].hurtB.y = 0;
    p->spInf.prop[SPECIAL][3].hurtB.height = 39;
    p->spInf.prop[SPECIAL][3].hurtB.width = 26;
}
void fillSpritesKen (player *p)
{
    /*-----------------------IDLE-----------------------*/
    p->spInf.prop[IDLE][0].x = 6;
    p->spInf.prop[IDLE][0].y = 18;
    p->spInf.prop[IDLE][0].w = 43;
    p->spInf.prop[IDLE][0].h = 81;
    p->spInf.prop[IDLE][0].hurtB.x = 6;
    p->spInf.prop[IDLE][0].hurtB.y = 0;
    p->spInf.prop[IDLE][0].hurtB.height = 78;
    p->spInf.prop[IDLE][0].hurtB.width = 28; 

    p->spInf.prop[IDLE][1].x = 55;
    p->spInf.prop[IDLE][1].y = 19;
    p->spInf.prop[IDLE][1].w = 43;
    p->spInf.prop[IDLE][1].h = 80;
    p->spInf.prop[IDLE][1].hurtB.x = 6;
    p->spInf.prop[IDLE][1].hurtB.y = 0;
    p->spInf.prop[IDLE][1].hurtB.height = 77;
    p->spInf.prop[IDLE][1].hurtB.width = 27;

    p->spInf.prop[IDLE][2].x = 105;
    p->spInf.prop[IDLE][2].y = 18;
    p->spInf.prop[IDLE][2].w = 43;
    p->spInf.prop[IDLE][2].h = 81;
    p->spInf.prop[IDLE][2].hurtB.x = 6;
    p->spInf.prop[IDLE][2].hurtB.y = 0;
    p->spInf.prop[IDLE][2].hurtB.height = 78;
    p->spInf.prop[IDLE][2].hurtB.width = 28;

    p->spInf.prop[IDLE][3].x = 154;
    p->spInf.prop[IDLE][3].y = 17;
    p->spInf.prop[IDLE][3].w = 43;
    p->spInf.prop[IDLE][3].h = 82;
    p->spInf.prop[IDLE][3].hurtB.x = 6;
    p->spInf.prop[IDLE][3].hurtB.y = 0;
    p->spInf.prop[IDLE][3].hurtB.height = 79;
    p->spInf.prop[IDLE][3].hurtB.width = 28;

    /*--------------------CROUCHING--------------------*/
    p->spInf.prop[CROUCHING][0].x = 1160;
    p->spInf.prop[CROUCHING][0].y = 44;
    p->spInf.prop[CROUCHING][0].w = 43;
    p->spInf.prop[CROUCHING][0].h = 55;
    p->spInf.prop[CROUCHING][0].hurtB.x = 12;
    p->spInf.prop[CROUCHING][0].hurtB.y = 0;
    p->spInf.prop[CROUCHING][0].hurtB.height = 52;
    p->spInf.prop[CROUCHING][0].hurtB.width = 28;

    /*---------------------JUMPING---------------------*/
    p->spInf.prop[JUMPING][0].x = 545;
    p->spInf.prop[JUMPING][0].y = 17;
    p->spInf.prop[JUMPING][0].w = 29;
    p->spInf.prop[JUMPING][0].h = 78;
    p->spInf.prop[JUMPING][0].hurtB.x = 0;
    p->spInf.prop[JUMPING][0].hurtB.y = 0;
    p->spInf.prop[JUMPING][0].hurtB.height = 52;
    p->spInf.prop[JUMPING][0].hurtB.width = 29;

    p->spInf.prop[JUMPING][1].x = 582;
    p->spInf.prop[JUMPING][1].y = 19;
    p->spInf.prop[JUMPING][1].w = 31;
    p->spInf.prop[JUMPING][1].h = 67;
    p->spInf.prop[JUMPING][1].hurtB.x = 0;
    p->spInf.prop[JUMPING][1].hurtB.y = 0;
    p->spInf.prop[JUMPING][1].hurtB.height = 49;
    p->spInf.prop[JUMPING][1].hurtB.width = 26;

    p->spInf.prop[JUMPING][2].x = 619;
    p->spInf.prop[JUMPING][2].y = 17;
    p->spInf.prop[JUMPING][2].w = 29;
    p->spInf.prop[JUMPING][2].h = 78;
    p->spInf.prop[JUMPING][2].hurtB.x = 0;
    p->spInf.prop[JUMPING][2].hurtB.y = 0;
    p->spInf.prop[JUMPING][2].hurtB.height = 51;
    p->spInf.prop[JUMPING][2].hurtB.width = 26;

    /*--------------------LEFT PUNCH--------------------*/
    p->spInf.prop[PUNCHING][0].x = 3;
    p->spInf.prop[PUNCHING][0].y = 134;
    p->spInf.prop[PUNCHING][0].w = 43;
    p->spInf.prop[PUNCHING][0].h = 81;
    p->spInf.prop[PUNCHING][0].hurtB.x = 7;
    p->spInf.prop[PUNCHING][0].hurtB.y = 0;
    p->spInf.prop[PUNCHING][0].hurtB.height = 78;
    p->spInf.prop[PUNCHING][0].hurtB.width = 27;
    p->spInf.prop[PUNCHING][0].xoff0 = 0;

    p->spInf.prop[PUNCHING][1].x = 52;
    p->spInf.prop[PUNCHING][1].y = 134;
    p->spInf.prop[PUNCHING][1].w = 57;
    p->spInf.prop[PUNCHING][1].h = 81;
    p->spInf.prop[PUNCHING][1].hitB.x = 52;
    p->spInf.prop[PUNCHING][1].hitB.y = 14;
    p->spInf.prop[PUNCHING][1].hitB.height = 7;
    p->spInf.prop[PUNCHING][1].hitB.width = 5;
    p->spInf.prop[PUNCHING][1].hurtB.x = 9;
    p->spInf.prop[PUNCHING][1].hurtB.y = 0;
    p->spInf.prop[PUNCHING][1].hurtB.height = 78;
    p->spInf.prop[PUNCHING][1].hurtB.width = 25;
    p->spInf.prop[PUNCHING][1].xoff0 = 0;

    p->spInf.prop[PUNCHING][2].x = 117;
    p->spInf.prop[PUNCHING][2].y = 134;
    p->spInf.prop[PUNCHING][2].w = 43;
    p->spInf.prop[PUNCHING][2].h = 81;
    p->spInf.prop[PUNCHING][2].hurtB.x = 7;
    p->spInf.prop[PUNCHING][2].hurtB.y = 0;
    p->spInf.prop[PUNCHING][2].hurtB.height = 78;
    p->spInf.prop[PUNCHING][2].hurtB.width = 27;
    p->spInf.prop[PUNCHING][2].xoff0 = 0;

    /*--------------------RIGHT PUNCH--------------------*/
    p->spInf.prop[PUNCHING][3].x = 218;
    p->spInf.prop[PUNCHING][3].y = 130;
    p->spInf.prop[PUNCHING][3].w = 51;
    p->spInf.prop[PUNCHING][3].h = 85;
    p->spInf.prop[PUNCHING][3].hurtB.x = 15;
    p->spInf.prop[PUNCHING][3].hurtB.y = 0;
    p->spInf.prop[PUNCHING][3].hurtB.height = 81;
    p->spInf.prop[PUNCHING][3].hurtB.width = 29;
    p->spInf.prop[PUNCHING][3].xoff1 = 0;

    p->spInf.prop[PUNCHING][4].x = 274;
    p->spInf.prop[PUNCHING][4].y = 130;
    p->spInf.prop[PUNCHING][4].w = 72;
    p->spInf.prop[PUNCHING][4].h = 85;
    p->spInf.prop[PUNCHING][4].hurtB.x = 18;
    p->spInf.prop[PUNCHING][4].hurtB.y = 0;
    p->spInf.prop[PUNCHING][4].hurtB.height = 81;
    p->spInf.prop[PUNCHING][4].hurtB.width = 28;
    p->spInf.prop[PUNCHING][4].hitB.x = 66;
    p->spInf.prop[PUNCHING][4].hitB.y = 14;
    p->spInf.prop[PUNCHING][4].hitB.width = 6;
    p->spInf.prop[PUNCHING][4].hitB.height = 7;
    p->spInf.prop[PUNCHING][4].xoff1 = 22;

    p->spInf.prop[PUNCHING][5].x = 353;
    p->spInf.prop[PUNCHING][5].y = 130;
    p->spInf.prop[PUNCHING][5].w = 51;
    p->spInf.prop[PUNCHING][5].h = 85;
    p->spInf.prop[PUNCHING][5].hurtB.x = 15;
    p->spInf.prop[PUNCHING][5].hurtB.y = 0;
    p->spInf.prop[PUNCHING][5].hurtB.height = 81;
    p->spInf.prop[PUNCHING][5].hurtB.width = 26;
    p->spInf.prop[PUNCHING][5].xoff1 = 0;

    /*-------------------CROUCH PUNCH--------------------*/
    p->spInf.prop[PUNCHING][6].x = 9;
    p->spInf.prop[PUNCHING][6].y = 419;
    p->spInf.prop[PUNCHING][6].w = 47;
    p->spInf.prop[PUNCHING][6].h = 55;
    p->spInf.prop[PUNCHING][6].hurtB.x = 11; 
    p->spInf.prop[PUNCHING][6].hurtB.y = 0;
    p->spInf.prop[PUNCHING][6].hurtB.height = 52; 
    p->spInf.prop[PUNCHING][6].hurtB.width = 33;
    p->spInf.prop[PUNCHING][6].xoff0 = 0;
    p->spInf.prop[PUNCHING][6].xoff1 = 4;

    p->spInf.prop[PUNCHING][7].x = 61;
    p->spInf.prop[PUNCHING][7].y = 419;
    p->spInf.prop[PUNCHING][7].w = 62;
    p->spInf.prop[PUNCHING][7].h = 55;
    p->spInf.prop[PUNCHING][7].hurtB.x = 11;
    p->spInf.prop[PUNCHING][7].hurtB.y = 0;
    p->spInf.prop[PUNCHING][7].hurtB.height = 52; 
    p->spInf.prop[PUNCHING][7].hurtB.width = 30;
    p->spInf.prop[PUNCHING][7].hitB.x = 56;
    p->spInf.prop[PUNCHING][7].hitB.y = 12; 
    p->spInf.prop[PUNCHING][7].hitB.width = 6;
    p->spInf.prop[PUNCHING][7].hitB.height = 7;
    p->spInf.prop[PUNCHING][7].xoff0 = 0;
    p->spInf.prop[PUNCHING][7].xoff1 = 15;

    p->spInf.prop[PUNCHING][8].x = 127;
    p->spInf.prop[PUNCHING][8].y = 419;
    p->spInf.prop[PUNCHING][8].w = 47;
    p->spInf.prop[PUNCHING][8].h = 55;
    p->spInf.prop[PUNCHING][8].hurtB.x = 13;
    p->spInf.prop[PUNCHING][8].hurtB.y = 0;
    p->spInf.prop[PUNCHING][8].hurtB.height = 52; 
    p->spInf.prop[PUNCHING][8].hurtB.width = 26;
    p->spInf.prop[PUNCHING][8].xoff0 = 0;
    p->spInf.prop[PUNCHING][8].xoff1 = 0;


    /*-----------------------BLOCK-----------------------*/
    p->spInf.prop[BLOCKING][0].x = 1211;
    p->spInf.prop[BLOCKING][0].y = 16;
    p->spInf.prop[BLOCKING][0].w = 43;
    p->spInf.prop[BLOCKING][0].h = 83;

    p->spInf.prop[BLOCKING][1].x = 1260;
    p->spInf.prop[BLOCKING][1].y = 38;
    p->spInf.prop[BLOCKING][1].w = 43;
    p->spInf.prop[BLOCKING][1].h = 61;

    /*------------------------HIT-------------------------*/
    p->spInf.prop[RECOVERING][0].x = 5;
    p->spInf.prop[RECOVERING][0].y = 785;
    p->spInf.prop[RECOVERING][0].w = 43;
    p->spInf.prop[RECOVERING][0].h = 75;
    p->spInf.prop[RECOVERING][0].hurtB.x = 0;
    p->spInf.prop[RECOVERING][0].hurtB.y = 0;
    p->spInf.prop[RECOVERING][0].hurtB.height = 71;
    p->spInf.prop[RECOVERING][0].hurtB.width = 25;

    p->spInf.prop[RECOVERING][1].x = 449;
    p->spInf.prop[RECOVERING][1].y = 798;
    p->spInf.prop[RECOVERING][1].w = 47;
    p->spInf.prop[RECOVERING][1].h = 62;
    p->spInf.prop[RECOVERING][1].hurtB.x = 0;
    p->spInf.prop[RECOVERING][1].hurtB.y = 4;
    p->spInf.prop[RECOVERING][1].hurtB.height = 58; 
    p->spInf.prop[RECOVERING][1].hurtB.width = 30;

    /*-----------------------KICK-------------------------*/
    p->spInf.prop[KICKING][0].x = 6;
    p->spInf.prop[KICKING][0].y = 261;
    p->spInf.prop[KICKING][0].w = 49;
    p->spInf.prop[KICKING][0].h = 85;
    p->spInf.prop[KICKING][0].hurtB.x = 0;
    p->spInf.prop[KICKING][0].hurtB.y = 0;
    p->spInf.prop[KICKING][0].hurtB.height = 80;
    p->spInf.prop[KICKING][0].hurtB.width = 31;
    p->spInf.prop[KICKING][0].xoff0 = 6;
    p->spInf.prop[KICKING][0].xoff1 = 0;

    p->spInf.prop[KICKING][1].x = 62;
    p->spInf.prop[KICKING][1].y = 259;
    p->spInf.prop[KICKING][1].w = 67;
    p->spInf.prop[KICKING][1].h = 87;
    p->spInf.prop[KICKING][1].hurtB.x = 0;
    p->spInf.prop[KICKING][1].hurtB.y = 0;
    p->spInf.prop[KICKING][1].hurtB.height = 83;
    p->spInf.prop[KICKING][1].hurtB.width = 35;
    p->spInf.prop[KICKING][1].hitB.x = 59;
    p->spInf.prop[KICKING][1].hitB.y = 2;
    p->spInf.prop[KICKING][1].hitB.height = 8;
    p->spInf.prop[KICKING][1].hitB.width = 8;
    p->spInf.prop[KICKING][1].xoff0 = 11;
    p->spInf.prop[KICKING][1].xoff1 = 5;

    p->spInf.prop[KICKING][2].x = 135;
    p->spInf.prop[KICKING][2].y = 261;
    p->spInf.prop[KICKING][2].w = 49;
    p->spInf.prop[KICKING][2].h = 85;
    p->spInf.prop[KICKING][2].hurtB.x = 0;
    p->spInf.prop[KICKING][2].hurtB.y = 0;
    p->spInf.prop[KICKING][2].hurtB.height = 80;
    p->spInf.prop[KICKING][2].hurtB.width = 31;
    p->spInf.prop[KICKING][2].xoff0 = 0;
    p->spInf.prop[KICKING][2].xoff1 = 0;

    /*---------------------SPECIAL-----------------------*/
    p->spInf.prop[SPECIAL][0].x = 1154; 
    p->spInf.prop[SPECIAL][0].y = 494;
    p->spInf.prop[SPECIAL][0].w = 65;
    p->spInf.prop[SPECIAL][0].h = 120;
    p->spInf.prop[SPECIAL][0].hurtB.x = 10;
    p->spInf.prop[SPECIAL][0].hurtB.y = 5;
    p->spInf.prop[SPECIAL][0].hurtB.height = 45;
    p->spInf.prop[SPECIAL][0].hurtB.width = 31;
    p->spInf.prop[SPECIAL][0].hitB.x = 57;
    p->spInf.prop[SPECIAL][0].hitB.y = 32;
    p->spInf.prop[SPECIAL][0].hitB.height = 14;
    p->spInf.prop[SPECIAL][0].hitB.width = 8;

    p->spInf.prop[SPECIAL][1].x = 1226;
    p->spInf.prop[SPECIAL][1].y = 495;
    p->spInf.prop[SPECIAL][1].w = 41;
    p->spInf.prop[SPECIAL][1].h = 119;
    p->spInf.prop[SPECIAL][1].hurtB.x = 3;
    p->spInf.prop[SPECIAL][1].hurtB.y = 1;
    p->spInf.prop[SPECIAL][1].hurtB.height = 47;
    p->spInf.prop[SPECIAL][1].hurtB.width = 31;

    p->spInf.prop[SPECIAL][2].x = 1273; 
    p->spInf.prop[SPECIAL][2].y = 496;
    p->spInf.prop[SPECIAL][2].w = 67;
    p->spInf.prop[SPECIAL][2].h = 118;
    p->spInf.prop[SPECIAL][2].hurtB.x = 24;
    p->spInf.prop[SPECIAL][2].hurtB.y = 0;
    p->spInf.prop[SPECIAL][2].hurtB.height = 43;
    p->spInf.prop[SPECIAL][2].hurtB.width = 27;
    p->spInf.prop[SPECIAL][2].hitB.x = 11;
    p->spInf.prop[SPECIAL][2].hitB.y = 31;
    p->spInf.prop[SPECIAL][2].hitB.height = 11;
    p->spInf.prop[SPECIAL][2].hitB.width = 11;

    p->spInf.prop[SPECIAL][3].x = 1345;
    p->spInf.prop[SPECIAL][3].y = 497;
    p->spInf.prop[SPECIAL][3].w = 41;
    p->spInf.prop[SPECIAL][3].h = 117;
    p->spInf.prop[SPECIAL][3].hurtB.x = 9;
    p->spInf.prop[SPECIAL][3].hurtB.y = 0;
    p->spInf.prop[SPECIAL][3].hurtB.height = 39;
    p->spInf.prop[SPECIAL][3].hurtB.width = 26;   
}

void fillSpritesZangief (player *p)
{
    /*-----------------------IDLE-----------------------*/
    p->spInf.prop[IDLE][0].x = 3;
    p->spInf.prop[IDLE][0].y = 24;
    p->spInf.prop[IDLE][0].w = 57;
    p->spInf.prop[IDLE][0].h = 94;
    p->spInf.prop[IDLE][0].hurtB.x = 2; 
    p->spInf.prop[IDLE][0].hurtB.y = 0;
    p->spInf.prop[IDLE][0].hurtB.height = 89;
    p->spInf.prop[IDLE][0].hurtB.width = 42;  

    p->spInf.prop[IDLE][1].x = 70;
    p->spInf.prop[IDLE][1].y = 22;
    p->spInf.prop[IDLE][1].w = 60;
    p->spInf.prop[IDLE][1].h = 96;
    p->spInf.prop[IDLE][1].hurtB.x = 5;
    p->spInf.prop[IDLE][1].hurtB.y = 0;
    p->spInf.prop[IDLE][1].hurtB.height = 91; 
    p->spInf.prop[IDLE][1].hurtB.width = 36;

    p->spInf.prop[IDLE][2].x = 145; 
    p->spInf.prop[IDLE][2].y = 21;
    p->spInf.prop[IDLE][2].w = 66;
    p->spInf.prop[IDLE][2].h = 97;
    p->spInf.prop[IDLE][2].hurtB.x = 6;
    p->spInf.prop[IDLE][2].hurtB.y = 0;
    p->spInf.prop[IDLE][2].hurtB.height = 92; 
    p->spInf.prop[IDLE][2].hurtB.width = 37;

    p->spInf.prop[IDLE][3].x = 70;
    p->spInf.prop[IDLE][3].y = 22;
    p->spInf.prop[IDLE][3].w = 60;
    p->spInf.prop[IDLE][3].h = 96;
    p->spInf.prop[IDLE][3].hurtB.x = 5;
    p->spInf.prop[IDLE][3].hurtB.y = 0;
    p->spInf.prop[IDLE][3].hurtB.height = 91; 
    p->spInf.prop[IDLE][3].hurtB.width = 36; 

    /*--------------------CROUCHING--------------------*/
    p->spInf.prop[CROUCHING][0].x = 591;
    p->spInf.prop[CROUCHING][0].y = 48;
    p->spInf.prop[CROUCHING][0].w = 57;
    p->spInf.prop[CROUCHING][0].h = 70;
    p->spInf.prop[CROUCHING][0].hurtB.x = 12;
    p->spInf.prop[CROUCHING][0].hurtB.y = 0;
    p->spInf.prop[CROUCHING][0].hurtB.height = 65;
    p->spInf.prop[CROUCHING][0].hurtB.width = 30;

    /*---------------------JUMPING---------------------*/
    p->spInf.prop[JUMPING][0].x = 722;
    p->spInf.prop[JUMPING][0].y = 23;
    p->spInf.prop[JUMPING][0].w = 63;
    p->spInf.prop[JUMPING][0].h = 97;
    p->spInf.prop[JUMPING][0].hurtB.x = 0;
    p->spInf.prop[JUMPING][0].hurtB.y = 0;
    p->spInf.prop[JUMPING][0].hurtB.height = 41;
    p->spInf.prop[JUMPING][0].hurtB.width = 39; 

    p->spInf.prop[JUMPING][1].x = 801;
    p->spInf.prop[JUMPING][1].y = 30;
    p->spInf.prop[JUMPING][1].w = 73;
    p->spInf.prop[JUMPING][1].h = 74;
    p->spInf.prop[JUMPING][1].hurtB.x = 22;
    p->spInf.prop[JUMPING][1].hurtB.y = 0;
    p->spInf.prop[JUMPING][1].hurtB.height = 50; 
    p->spInf.prop[JUMPING][1].hurtB.width = 34;

    p->spInf.prop[JUMPING][2].x = 891;
    p->spInf.prop[JUMPING][2].y = 23;
    p->spInf.prop[JUMPING][2].w = 63;
    p->spInf.prop[JUMPING][2].h = 97;
    p->spInf.prop[JUMPING][2].hurtB.x = 0;
    p->spInf.prop[JUMPING][2].hurtB.y = 0;
    p->spInf.prop[JUMPING][2].hurtB.height = 42;
    p->spInf.prop[JUMPING][2].hurtB.width = 39;

    /*-----------------------PUNCH----------------------*/
    p->spInf.prop[PUNCHING][0].x = 6; 
    p->spInf.prop[PUNCHING][0].y = 149;
    p->spInf.prop[PUNCHING][0].w = 59;
    p->spInf.prop[PUNCHING][0].h = 95;
    p->spInf.prop[PUNCHING][0].hurtB.x = 11; 
    p->spInf.prop[PUNCHING][0].hurtB.y = 0;
    p->spInf.prop[PUNCHING][0].hurtB.height = 58;
    p->spInf.prop[PUNCHING][0].hurtB.width = 36;
    p->spInf.prop[PUNCHING][0].xoff0 = 0;
    p->spInf.prop[PUNCHING][0].xoff1 = 2;

    p->spInf.prop[PUNCHING][1].x = 72;
    p->spInf.prop[PUNCHING][1].y = 150;
    p->spInf.prop[PUNCHING][1].w = 78;
    p->spInf.prop[PUNCHING][1].h = 94;
    p->spInf.prop[PUNCHING][1].hitB.x = 70;
    p->spInf.prop[PUNCHING][1].hitB.y = 13;
    p->spInf.prop[PUNCHING][1].hitB.height = 10; 
    p->spInf.prop[PUNCHING][1].hitB.width = 7;
    p->spInf.prop[PUNCHING][1].hurtB.x = 17; 
    p->spInf.prop[PUNCHING][1].hurtB.y = 0;
    p->spInf.prop[PUNCHING][1].hurtB.height = 61;
    p->spInf.prop[PUNCHING][1].hurtB.width = 33;
    p->spInf.prop[PUNCHING][1].xoff0 = 0;
    p->spInf.prop[PUNCHING][1].xoff1 = 20;

    p->spInf.prop[PUNCHING][2].x = 165;
    p->spInf.prop[PUNCHING][2].y = 149;
    p->spInf.prop[PUNCHING][2].w = 59;
    p->spInf.prop[PUNCHING][2].h = 95;
    p->spInf.prop[PUNCHING][2].hurtB.x = 11; 
    p->spInf.prop[PUNCHING][2].hurtB.y = 0;
    p->spInf.prop[PUNCHING][2].hurtB.height = 61; 
    p->spInf.prop[PUNCHING][2].hurtB.width = 35;
    p->spInf.prop[PUNCHING][2].xoff0 = 0;
    p->spInf.prop[PUNCHING][2].xoff1 = 5;

    p->spInf.prop[PUNCHING][3].x = 91;
    p->spInf.prop[PUNCHING][3].y = 417;
    p->spInf.prop[PUNCHING][3].w = 54;
    p->spInf.prop[PUNCHING][3].h = 79;
    p->spInf.prop[PUNCHING][3].hurtB.x = 15;
    p->spInf.prop[PUNCHING][3].hurtB.y = 0;
    p->spInf.prop[PUNCHING][3].hurtB.height = 71; 
    p->spInf.prop[PUNCHING][3].hurtB.width = 26;
    p->spInf.prop[PUNCHING][3].xoff0 = 0;
    p->spInf.prop[PUNCHING][3].xoff1 = 0;

    p->spInf.prop[PUNCHING][4].x = 151;
    p->spInf.prop[PUNCHING][4].y = 411;
    p->spInf.prop[PUNCHING][4].w = 79;
    p->spInf.prop[PUNCHING][4].h = 85;
    p->spInf.prop[PUNCHING][4].hitB.x = 71; 
    p->spInf.prop[PUNCHING][4].hitB.y = 13;
    p->spInf.prop[PUNCHING][4].hitB.height = 9;  
    p->spInf.prop[PUNCHING][4].hitB.width = 7;
    p->spInf.prop[PUNCHING][4].hurtB.x = 26;  
    p->spInf.prop[PUNCHING][4].hurtB.y = 0;
    p->spInf.prop[PUNCHING][4].hurtB.height = 78;
    p->spInf.prop[PUNCHING][4].hurtB.width = 24;
    p->spInf.prop[PUNCHING][4].xoff0 = 0;
    p->spInf.prop[PUNCHING][4].xoff1 = 25;

    p->spInf.prop[PUNCHING][5].x = 238;
    p->spInf.prop[PUNCHING][5].y = 417;
    p->spInf.prop[PUNCHING][5].w = 54;
    p->spInf.prop[PUNCHING][5].h = 79;
    p->spInf.prop[PUNCHING][5].hurtB.x = 15;  
    p->spInf.prop[PUNCHING][5].hurtB.y = 0;
    p->spInf.prop[PUNCHING][5].hurtB.height = 70;  
    p->spInf.prop[PUNCHING][5].hurtB.width = 26;
    p->spInf.prop[PUNCHING][5].xoff0 = 0;
    p->spInf.prop[PUNCHING][5].xoff1 = 0;

    /*-----------------------BLOCK-----------------------*/
    p->spInf.prop[BLOCKING][0].x = 970;
    p->spInf.prop[BLOCKING][0].y = 24;
    p->spInf.prop[BLOCKING][0].w = 54;
    p->spInf.prop[BLOCKING][0].h = 94;

    p->spInf.prop[BLOCKING][1].x = 1038;
    p->spInf.prop[BLOCKING][1].y = 57;
    p->spInf.prop[BLOCKING][1].w = 54;
    p->spInf.prop[BLOCKING][1].h = 61;

    /*------------------------HIT-------------------------*/
    p->spInf.prop[RECOVERING][0].x = 6;
    p->spInf.prop[RECOVERING][0].y = 1183;
    p->spInf.prop[RECOVERING][0].w = 64;
    p->spInf.prop[RECOVERING][0].h = 89;
    p->spInf.prop[RECOVERING][0].hurtB.x = 0;
    p->spInf.prop[RECOVERING][0].hurtB.y = 0;
    p->spInf.prop[RECOVERING][0].hurtB.height = 84;  
    p->spInf.prop[RECOVERING][0].hurtB.width = 40;

    p->spInf.prop[RECOVERING][1].x = 1013;
    p->spInf.prop[RECOVERING][1].y = 1209;
    p->spInf.prop[RECOVERING][1].w = 54;
    p->spInf.prop[RECOVERING][1].h = 63;
    p->spInf.prop[RECOVERING][1].hurtB.x = 5;
    p->spInf.prop[RECOVERING][1].hurtB.y = 0;
    p->spInf.prop[RECOVERING][1].hurtB.height = 58;  
    p->spInf.prop[RECOVERING][1].hurtB.width = 36;

    /*-----------------------KICK-------------------------*/
    p->spInf.prop[KICKING][0].x = 246;
    p->spInf.prop[KICKING][0].y = 268;
    p->spInf.prop[KICKING][0].w = 73;
    p->spInf.prop[KICKING][0].h = 102;
    p->spInf.prop[KICKING][0].hurtB.x = 26;
    p->spInf.prop[KICKING][0].hurtB.y = 0;
    p->spInf.prop[KICKING][0].hurtB.height = 56; 
    p->spInf.prop[KICKING][0].hurtB.width = 20;
    p->spInf.prop[KICKING][0].xoff0 = 0;
    p->spInf.prop[KICKING][0].xoff1 = 20;

    p->spInf.prop[KICKING][1].x = 329;
    p->spInf.prop[KICKING][1].y = 269;
    p->spInf.prop[KICKING][1].w = 96;
    p->spInf.prop[KICKING][1].h = 101;
    p->spInf.prop[KICKING][1].hurtB.x = 27;
    p->spInf.prop[KICKING][1].hurtB.y = 0;
    p->spInf.prop[KICKING][1].hurtB.height = 95; 
    p->spInf.prop[KICKING][1].hurtB.width = 26;
    p->spInf.prop[KICKING][1].hitB.x = 82;
    p->spInf.prop[KICKING][1].hitB.y = 33;
    p->spInf.prop[KICKING][1].hitB.height = 10; 
    p->spInf.prop[KICKING][1].hitB.width = 14;
    p->spInf.prop[KICKING][1].xoff0 = 0;
    p->spInf.prop[KICKING][1].xoff1 = 22; 

    p->spInf.prop[KICKING][2].x = 434;
    p->spInf.prop[KICKING][2].y = 268;
    p->spInf.prop[KICKING][2].w = 73;
    p->spInf.prop[KICKING][2].h = 102;
    p->spInf.prop[KICKING][2].hurtB.x = 29;
    p->spInf.prop[KICKING][2].hurtB.y = 0;
    p->spInf.prop[KICKING][2].hurtB.height = 94;
    p->spInf.prop[KICKING][2].hurtB.width = 19;
    p->spInf.prop[KICKING][2].xoff0 = 0;
    p->spInf.prop[KICKING][2].xoff1 = 20;

    /*---------------------SPECIAL-----------------------*/
    p->spInf.prop[SPECIAL][0].x = 11;
    p->spInf.prop[SPECIAL][0].y = 525;
    p->spInf.prop[SPECIAL][0].w = 56;
    p->spInf.prop[SPECIAL][0].h = 100;
    p->spInf.prop[SPECIAL][0].hurtB.x = 14;
    p->spInf.prop[SPECIAL][0].hurtB.y = 0;
    p->spInf.prop[SPECIAL][0].hurtB.height = 57;
    p->spInf.prop[SPECIAL][0].hurtB.width = 25;

    p->spInf.prop[SPECIAL][1].x = 74;
    p->spInf.prop[SPECIAL][1].y = 524;
    p->spInf.prop[SPECIAL][1].w = 60;
    p->spInf.prop[SPECIAL][1].h = 100;
    p->spInf.prop[SPECIAL][1].hurtB.x = 26;
    p->spInf.prop[SPECIAL][1].hurtB.y = 0;
    p->spInf.prop[SPECIAL][1].hurtB.height = 95; 
    p->spInf.prop[SPECIAL][1].hurtB.width = 26;

    p->spInf.prop[SPECIAL][2].x = 142;
    p->spInf.prop[SPECIAL][2].y = 523;
    p->spInf.prop[SPECIAL][2].w = 76;
    p->spInf.prop[SPECIAL][2].h = 101;
    p->spInf.prop[SPECIAL][2].hurtB.x = 17;
    p->spInf.prop[SPECIAL][2].hurtB.y = 0;
    p->spInf.prop[SPECIAL][2].hurtB.height = 85;
    p->spInf.prop[SPECIAL][2].hurtB.width = 31;
    p->spInf.prop[SPECIAL][2].hitB.x = 67;
    p->spInf.prop[SPECIAL][2].hitB.y = 16;
    p->spInf.prop[SPECIAL][2].hitB.height = 11;
    p->spInf.prop[SPECIAL][2].hitB.width = 10;

    p->spInf.prop[SPECIAL][3].x = 230; 
    p->spInf.prop[SPECIAL][3].y = 522;
    p->spInf.prop[SPECIAL][3].w = 53;
    p->spInf.prop[SPECIAL][3].h = 102;
    p->spInf.prop[SPECIAL][3].hurtB.x = 16;
    p->spInf.prop[SPECIAL][3].hurtB.y = 0; 
    p->spInf.prop[SPECIAL][3].hurtB.height = 98;
    p->spInf.prop[SPECIAL][3].hurtB.width = 23;

    p->spInf.prop[SPECIAL][4].x = 293;
    p->spInf.prop[SPECIAL][4].y = 521;
    p->spInf.prop[SPECIAL][4].w = 83;
    p->spInf.prop[SPECIAL][4].h = 103;
    p->spInf.prop[SPECIAL][4].hurtB.x = 35;
    p->spInf.prop[SPECIAL][4].hurtB.y = 0;
    p->spInf.prop[SPECIAL][4].hurtB.height = 75;
    p->spInf.prop[SPECIAL][4].hurtB.width = 21;
    p->spInf.prop[SPECIAL][4].hitB.x = 7;
    p->spInf.prop[SPECIAL][4].hitB.y = 20;
    p->spInf.prop[SPECIAL][4].hitB.height = 11;
    p->spInf.prop[SPECIAL][4].hitB.width = 9;

    p->spInf.prop[SPECIAL][5].x = 382;
    p->spInf.prop[SPECIAL][5].y = 524;
    p->spInf.prop[SPECIAL][5].w = 60;
    p->spInf.prop[SPECIAL][5].h = 100;
    p->spInf.prop[SPECIAL][5].hurtB.x = 29;
    p->spInf.prop[SPECIAL][5].hurtB.y = 0; 
    p->spInf.prop[SPECIAL][5].hurtB.height = 95;
    p->spInf.prop[SPECIAL][5].hurtB.width = 25;

    p->spInf.prop[SPECIAL][6].x = 450;
    p->spInf.prop[SPECIAL][6].y = 523;
    p->spInf.prop[SPECIAL][6].w = 76; 
    p->spInf.prop[SPECIAL][6].h = 101;
    p->spInf.prop[SPECIAL][6].hurtB.x = 18;
    p->spInf.prop[SPECIAL][6].hurtB.y = 0;
    p->spInf.prop[SPECIAL][6].hurtB.height = 85;
    p->spInf.prop[SPECIAL][6].hurtB.width = 22;
    p->spInf.prop[SPECIAL][6].hitB.x = 67;
    p->spInf.prop[SPECIAL][6].hitB.y = 16;
    p->spInf.prop[SPECIAL][6].hitB.height = 11; 
    p->spInf.prop[SPECIAL][6].hitB.width = 10;

    p->spInf.prop[SPECIAL][7].x = 538;
    p->spInf.prop[SPECIAL][7].y = 522;
    p->spInf.prop[SPECIAL][7].w = 54;
    p->spInf.prop[SPECIAL][7].h = 102;
    p->spInf.prop[SPECIAL][7].hurtB.x = 20;
    p->spInf.prop[SPECIAL][7].hurtB.y = 0;
    p->spInf.prop[SPECIAL][7].hurtB.height = 73; 
    p->spInf.prop[SPECIAL][7].hurtB.width = 20;
}

void fillSpritesBlanka (player *p)
{
    /*-----------------------IDLE-----------------------*/
    p->spInf.prop[IDLE][0].x = 5;
    p->spInf.prop[IDLE][0].y = 30;
    p->spInf.prop[IDLE][0].w = 64;
    p->spInf.prop[IDLE][0].h = 88;
    p->spInf.prop[IDLE][0].hurtB.x = 13;
    p->spInf.prop[IDLE][0].hurtB.y = 12;
    p->spInf.prop[IDLE][0].hurtB.height = 70;
    p->spInf.prop[IDLE][0].hurtB.width =  36;

    p->spInf.prop[IDLE][1].x = 77;
    p->spInf.prop[IDLE][1].y = 30;
    p->spInf.prop[IDLE][1].w = 63;
    p->spInf.prop[IDLE][1].h = 88;
    p->spInf.prop[IDLE][1].hurtB.x = 13;
    p->spInf.prop[IDLE][1].hurtB.y = 10;
    p->spInf.prop[IDLE][1].hurtB.height = 73;
    p->spInf.prop[IDLE][1].hurtB.width = 35;

    p->spInf.prop[IDLE][2].x = 148;
    p->spInf.prop[IDLE][2].y = 30;
    p->spInf.prop[IDLE][2].w = 63;
    p->spInf.prop[IDLE][2].h = 88;
    p->spInf.prop[IDLE][2].hurtB.x = 13; 
    p->spInf.prop[IDLE][2].hurtB.y = 8;
    p->spInf.prop[IDLE][2].hurtB.height = 75;
    p->spInf.prop[IDLE][2].hurtB.width = 34;

    p->spInf.prop[IDLE][3].x = 219;
    p->spInf.prop[IDLE][3].y = 30;
    p->spInf.prop[IDLE][3].w = 63;
    p->spInf.prop[IDLE][3].h = 88;
    p->spInf.prop[IDLE][3].hurtB.x = 13; 
    p->spInf.prop[IDLE][3].hurtB.y = 8;
    p->spInf.prop[IDLE][3].hurtB.height = 73; 
    p->spInf.prop[IDLE][3].hurtB.width = 35;

    /*--------------------CROUCHING--------------------*/
    p->spInf.prop[CROUCHING][0].x = 1017;
    p->spInf.prop[CROUCHING][0].y = 61;
    p->spInf.prop[CROUCHING][0].w = 57;
    p->spInf.prop[CROUCHING][0].h = 57;
    p->spInf.prop[CROUCHING][0].hurtB.x = 8; 
    p->spInf.prop[CROUCHING][0].hurtB.y = 0;
    p->spInf.prop[CROUCHING][0].hurtB.height = 45; 
    p->spInf.prop[CROUCHING][0].hurtB.width = 43;

    /*---------------------JUMPING---------------------*/
    p->spInf.prop[JUMPING][0].x = 781;
    p->spInf.prop[JUMPING][0].y = 13;
    p->spInf.prop[JUMPING][0].w = 43;
    p->spInf.prop[JUMPING][0].h = 105;
    p->spInf.prop[JUMPING][0].hurtB.x = 4; 
    p->spInf.prop[JUMPING][0].hurtB.y = 8;
    p->spInf.prop[JUMPING][0].hurtB.height = 76; 
    p->spInf.prop[JUMPING][0].hurtB.width = 27;

    p->spInf.prop[JUMPING][1].x = 836;
    p->spInf.prop[JUMPING][1].y = 19;
    p->spInf.prop[JUMPING][1].w = 44;
    p->spInf.prop[JUMPING][1].h = 64;
    p->spInf.prop[JUMPING][1].hurtB.x = 5;
    p->spInf.prop[JUMPING][1].hurtB.y = 0;
    p->spInf.prop[JUMPING][1].hurtB.height = 45; 
    p->spInf.prop[JUMPING][1].hurtB.width = 33;

    p->spInf.prop[JUMPING][2].x = 891;
    p->spInf.prop[JUMPING][2].y = 13;
    p->spInf.prop[JUMPING][2].w = 43;
    p->spInf.prop[JUMPING][2].h = 105;
    p->spInf.prop[JUMPING][2].hurtB.x = 4;
    p->spInf.prop[JUMPING][2].hurtB.y = 7;
    p->spInf.prop[JUMPING][2].hurtB.height = 76; 
    p->spInf.prop[JUMPING][2].hurtB.width = 26;

    /*----------------------PUNCH----------------------*/
    p->spInf.prop[PUNCHING][0].x = 4;
    p->spInf.prop[PUNCHING][0].y = 272;
    p->spInf.prop[PUNCHING][0].w = 74;
    p->spInf.prop[PUNCHING][0].h = 84;
    p->spInf.prop[PUNCHING][0].hurtB.x = 17; 
    p->spInf.prop[PUNCHING][0].hurtB.y = 0;
    p->spInf.prop[PUNCHING][0].hurtB.height = 65;
    p->spInf.prop[PUNCHING][0].hurtB.width = 31;
    p->spInf.prop[PUNCHING][0].xoff0 = 0;
    p->spInf.prop[PUNCHING][0].xoff1 = 12;

    p->spInf.prop[PUNCHING][1].x = 82;
    p->spInf.prop[PUNCHING][1].y = 269;
    p->spInf.prop[PUNCHING][1].w = 93;
    p->spInf.prop[PUNCHING][1].h = 87;
    p->spInf.prop[PUNCHING][1].hitB.x = 81; 
    p->spInf.prop[PUNCHING][1].hitB.y = 19;
    p->spInf.prop[PUNCHING][1].hitB.height = 12; 
    p->spInf.prop[PUNCHING][1].hitB.width = 12;
    p->spInf.prop[PUNCHING][1].hurtB.x = 18;
    p->spInf.prop[PUNCHING][1].hurtB.y = 0;
    p->spInf.prop[PUNCHING][1].hurtB.height = 68; 
    p->spInf.prop[PUNCHING][1].hurtB.width = 30;
    p->spInf.prop[PUNCHING][1].xoff0 = 0;
    p->spInf.prop[PUNCHING][1].xoff1 = 19;

    p->spInf.prop[PUNCHING][2].x = 372;
    p->spInf.prop[PUNCHING][2].y = 272;
    p->spInf.prop[PUNCHING][2].w = 74;
    p->spInf.prop[PUNCHING][2].h = 84;
    p->spInf.prop[PUNCHING][2].hurtB.x = 18; 
    p->spInf.prop[PUNCHING][2].hurtB.y = 7;
    p->spInf.prop[PUNCHING][2].hurtB.height = 58;  
    p->spInf.prop[PUNCHING][2].hurtB.width = 31;
    p->spInf.prop[PUNCHING][2].xoff0 = 0;
    p->spInf.prop[PUNCHING][2].xoff1 = 12;

    p->spInf.prop[PUNCHING][3].x = 4;
    p->spInf.prop[PUNCHING][3].y = 528;
    p->spInf.prop[PUNCHING][3].w = 74;
    p->spInf.prop[PUNCHING][3].h = 53;
    p->spInf.prop[PUNCHING][3].hurtB.x = 30; 
    p->spInf.prop[PUNCHING][3].hurtB.y = 0;
    p->spInf.prop[PUNCHING][3].hurtB.height = 37;
    p->spInf.prop[PUNCHING][3].hurtB.width = 32;
    p->spInf.prop[PUNCHING][3].xoff0 = 0;
    p->spInf.prop[PUNCHING][3].xoff1 = 17;

    p->spInf.prop[PUNCHING][4].x = 85;
    p->spInf.prop[PUNCHING][4].y = 533;
    p->spInf.prop[PUNCHING][4].w = 91;
    p->spInf.prop[PUNCHING][4].h = 48;
    p->spInf.prop[PUNCHING][4].hitB.x = 78;  
    p->spInf.prop[PUNCHING][4].hitB.y = 15;
    p->spInf.prop[PUNCHING][4].hitB.height = 13;
    p->spInf.prop[PUNCHING][4].hitB.width = 12;
    p->spInf.prop[PUNCHING][4].hurtB.x = 23;
    p->spInf.prop[PUNCHING][4].hurtB.y = 0;
    p->spInf.prop[PUNCHING][4].hurtB.height = 47; 
    p->spInf.prop[PUNCHING][4].hurtB.width = 37;
    p->spInf.prop[PUNCHING][4].xoff0 = 0;
    p->spInf.prop[PUNCHING][4].xoff1 = 10;

    p->spInf.prop[PUNCHING][5].x = 183;
    p->spInf.prop[PUNCHING][5].y = 533;
    p->spInf.prop[PUNCHING][5].w = 85;
    p->spInf.prop[PUNCHING][5].h = 48;
    p->spInf.prop[PUNCHING][5].hurtB.x = 31;  
    p->spInf.prop[PUNCHING][5].hurtB.y = 0;
    p->spInf.prop[PUNCHING][5].hurtB.height = 47;  
    p->spInf.prop[PUNCHING][5].hurtB.width = 35;
    p->spInf.prop[PUNCHING][5].xoff0 = 0;

    /*-----------------------BLOCK-----------------------*/
    p->spInf.prop[BLOCKING][0].x = 840;
    p->spInf.prop[BLOCKING][0].y = 275;
    p->spInf.prop[BLOCKING][0].w = 56;
    p->spInf.prop[BLOCKING][0].h = 82;

    p->spInf.prop[BLOCKING][1].x = 905;
    p->spInf.prop[BLOCKING][1].y = 308;
    p->spInf.prop[BLOCKING][1].w = 58;
    p->spInf.prop[BLOCKING][1].h = 49;

    /*------------------------HIT-------------------------*/
    p->spInf.prop[RECOVERING][0].x = 9; 
    p->spInf.prop[RECOVERING][0].y = 1167;
    p->spInf.prop[RECOVERING][0].w = 58;
    p->spInf.prop[RECOVERING][0].h = 88;
    p->spInf.prop[RECOVERING][0].hurtB.x = 8;  
    p->spInf.prop[RECOVERING][0].hurtB.y = 6;
    p->spInf.prop[RECOVERING][0].hurtB.height = 56;  
    p->spInf.prop[RECOVERING][0].hurtB.width = 25;

    p->spInf.prop[RECOVERING][1].x = 7; 
    p->spInf.prop[RECOVERING][1].y = 1415;
    p->spInf.prop[RECOVERING][1].w = 61;
    p->spInf.prop[RECOVERING][1].h = 69;
    p->spInf.prop[RECOVERING][1].hurtB.x = 8;  
    p->spInf.prop[RECOVERING][1].hurtB.y = 9;
    p->spInf.prop[RECOVERING][1].hurtB.height = 35;  
    p->spInf.prop[RECOVERING][1].hurtB.width = 35;

    /*-----------------------KICK-------------------------*/
    p->spInf.prop[KICKING][0].x = 4;
    p->spInf.prop[KICKING][0].y = 404;
    p->spInf.prop[KICKING][0].w = 64;
    p->spInf.prop[KICKING][0].h = 82;
    p->spInf.prop[KICKING][0].hurtB.x = 14; 
    p->spInf.prop[KICKING][0].hurtB.y = 6;
    p->spInf.prop[KICKING][0].hurtB.height = 67; 
    p->spInf.prop[KICKING][0].hurtB.width = 28;
    p->spInf.prop[KICKING][0].xoff0 = 0;
    p->spInf.prop[KICKING][0].xoff1 = 0;

    p->spInf.prop[KICKING][1].x = 74;
    p->spInf.prop[KICKING][1].y = 404;
    p->spInf.prop[KICKING][1].w = 89;
    p->spInf.prop[KICKING][1].h = 82;
    p->spInf.prop[KICKING][1].hurtB.x = 14;
    p->spInf.prop[KICKING][1].hurtB.y = 7;
    p->spInf.prop[KICKING][1].hurtB.height = 66; 
    p->spInf.prop[KICKING][1].hurtB.width = 28;
    p->spInf.prop[KICKING][1].hitB.x = 77;
    p->spInf.prop[KICKING][1].hitB.y = 23;
    p->spInf.prop[KICKING][1].hitB.height = 13;
    p->spInf.prop[KICKING][1].hitB.width = 10;
    p->spInf.prop[KICKING][1].xoff0 = 0;
    p->spInf.prop[KICKING][1].xoff1 = 25;

    p->spInf.prop[KICKING][2].x = 172;
    p->spInf.prop[KICKING][2].y = 404;
    p->spInf.prop[KICKING][2].w = 64;
    p->spInf.prop[KICKING][2].h = 82;
    p->spInf.prop[KICKING][2].hurtB.x = 14; 
    p->spInf.prop[KICKING][2].hurtB.y = 6;
    p->spInf.prop[KICKING][2].hurtB.height = 67;
    p->spInf.prop[KICKING][2].hurtB.width = 28;
    p->spInf.prop[KICKING][2].xoff0 = 0;
    p->spInf.prop[KICKING][2].xoff1 = 0;

    /*---------------------SPECIAL-----------------------*/
    p->spInf.prop[SPECIAL][0].x = 7;
    p->spInf.prop[SPECIAL][0].y = 718;
    p->spInf.prop[SPECIAL][0].w = 54;
    p->spInf.prop[SPECIAL][0].h = 73;
    p->spInf.prop[SPECIAL][0].hurtB.x = 0; 
    p->spInf.prop[SPECIAL][0].hurtB.y = 0;
    p->spInf.prop[SPECIAL][0].hurtB.height = 0;
    p->spInf.prop[SPECIAL][0].hurtB.width = 0;
    p->spInf.prop[SPECIAL][0].hitB.x = 0;
    p->spInf.prop[SPECIAL][0].hitB.y = 9;
    p->spInf.prop[SPECIAL][0].hitB.height = 64; 
    p->spInf.prop[SPECIAL][0].hitB.width = 76;

    p->spInf.prop[SPECIAL][1].x = 70;
    p->spInf.prop[SPECIAL][1].y = 718;
    p->spInf.prop[SPECIAL][1].w = 51;
    p->spInf.prop[SPECIAL][1].h = 73;
    p->spInf.prop[SPECIAL][1].hurtB.x = 0; 
    p->spInf.prop[SPECIAL][1].hurtB.y = 0;
    p->spInf.prop[SPECIAL][1].hurtB.height = 0;
    p->spInf.prop[SPECIAL][1].hurtB.width = 0;

    p->spInf.prop[SPECIAL][2].x = 7;
    p->spInf.prop[SPECIAL][2].y = 718;
    p->spInf.prop[SPECIAL][2].w = 54;
    p->spInf.prop[SPECIAL][2].h = 73;
    p->spInf.prop[SPECIAL][2].hurtB.x = 0; 
    p->spInf.prop[SPECIAL][2].hurtB.y = 0;
    p->spInf.prop[SPECIAL][2].hurtB.height = 0;
    p->spInf.prop[SPECIAL][2].hurtB.width = 0;
    p->spInf.prop[SPECIAL][2].hitB.x = 0;
    p->spInf.prop[SPECIAL][2].hitB.y = 9;
    p->spInf.prop[SPECIAL][2].hitB.height = 64; 
    p->spInf.prop[SPECIAL][2].hitB.width = 76;

    p->spInf.prop[SPECIAL][3].x = 70;
    p->spInf.prop[SPECIAL][3].y = 718;
    p->spInf.prop[SPECIAL][3].w = 51;
    p->spInf.prop[SPECIAL][3].h = 73;
    p->spInf.prop[SPECIAL][3].hurtB.x = 0; 
    p->spInf.prop[SPECIAL][3].hurtB.y = 0;
    p->spInf.prop[SPECIAL][3].hurtB.height = 0;
    p->spInf.prop[SPECIAL][3].hurtB.width = 0;

    p->spInf.prop[SPECIAL][4].x = 397;
    p->spInf.prop[SPECIAL][4].y = 718;
    p->spInf.prop[SPECIAL][4].w = 72;
    p->spInf.prop[SPECIAL][4].h = 73;
    p->spInf.prop[SPECIAL][4].hurtB.x = 0; 
    p->spInf.prop[SPECIAL][4].hurtB.y = 0;
    p->spInf.prop[SPECIAL][4].hurtB.height = 0;
    p->spInf.prop[SPECIAL][4].hurtB.width = 0;
    p->spInf.prop[SPECIAL][4].hitB.x = 0;
    p->spInf.prop[SPECIAL][4].hitB.y = 7;
    p->spInf.prop[SPECIAL][4].hitB.height = 66; 
    p->spInf.prop[SPECIAL][4].hitB.width = 94;

    p->spInf.prop[SPECIAL][5].x = 339;
    p->spInf.prop[SPECIAL][5].y = 718;
    p->spInf.prop[SPECIAL][5].w = 51;
    p->spInf.prop[SPECIAL][5].h = 73;
    p->spInf.prop[SPECIAL][5].hurtB.x = 0; 
    p->spInf.prop[SPECIAL][5].hurtB.y = 0;
    p->spInf.prop[SPECIAL][5].hurtB.height = 0;
    p->spInf.prop[SPECIAL][5].hurtB.width = 0;

    p->spInf.prop[SPECIAL][6].x = 397;
    p->spInf.prop[SPECIAL][6].y = 718;
    p->spInf.prop[SPECIAL][6].w = 72;
    p->spInf.prop[SPECIAL][6].h = 73;
    p->spInf.prop[SPECIAL][6].hurtB.x = 0; 
    p->spInf.prop[SPECIAL][6].hurtB.y = 0;
    p->spInf.prop[SPECIAL][6].hurtB.height = 0;
    p->spInf.prop[SPECIAL][6].hurtB.width = 0;
    p->spInf.prop[SPECIAL][6].hitB.x = 0;
    p->spInf.prop[SPECIAL][6].hitB.y = 7;
    p->spInf.prop[SPECIAL][6].hitB.height = 66; 
    p->spInf.prop[SPECIAL][6].hitB.width = 94;

    p->spInf.prop[SPECIAL][7].x = 339;
    p->spInf.prop[SPECIAL][7].y = 718;
    p->spInf.prop[SPECIAL][7].w = 51;
    p->spInf.prop[SPECIAL][7].h = 73;
    p->spInf.prop[SPECIAL][7].hurtB.x = 0; 
    p->spInf.prop[SPECIAL][7].hurtB.y = 0;
    p->spInf.prop[SPECIAL][7].hurtB.height = 0;
    p->spInf.prop[SPECIAL][7].hurtB.width = 0;
}