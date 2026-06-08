#include "../Include/player.h"
#include "../Include/globals.h"
#include "../Include/aux.h"
#include "../Include/sprites_aux.h"
#include <allegro5/bitmap_draw.h>
#include <allegro5/display.h>
//#include <stdio.h> ~Testes

//=============================================================================
// Funcoes auxiliares
//=============================================================================

void flipPlayer (player *p)
{
    p->orientation = (p->orientation == 0 ? ALLEGRO_FLIP_HORIZONTAL : 0);
}

int crouchYPos (player *p)
{
    int aux = p->spInf.prop[IDLE][0].h - p->spInf.prop[CROUCHING][0].h;

    return IniPosY (infoDisp.height, p) + (int)(aux * Scale (p, infoDisp.height));
}

void returnToPreviousState (player *p, int id)
{
    if (p->state == KICKING || p->state == SPECIAL)
    {
        p->state = IDLE;
        return;
    }
    else
    {
        switch (id)
        {
            case RYU:
            case KEN:
                if (p->spriteIndex <= 5)
                    p->state = IDLE;
                else
                    p->state = CROUCHING;
                
                break;
            case ZANGIEF:
            case BLANKA:
                if (p->spriteIndex <= 2)
                    p->state = IDLE;
                else
                    p->state = CROUCHING;

                break;
            default:
                break;
        }
    }
}

//=============================================================================
// Funcoes declaradas no arquivo header
//=============================================================================

void createPlayer (player *p, char player)
{
    char idPlayer = (player == 1 ? op->idPlayer1 : op->idPlayer2);

    startControl (&p->controle);
    memset (p->attackBuffer, 0, sizeof (p->attackBuffer[0]) * TAM_ATTACK_BUFFER);
    p->state = IDLE;
    p->spriteIndex = 0;
    p->isAttacking = 0;
    p->victories = 0;
    p->frame = 0;
    p->life = 0xff;
    p->id = idPlayer;
    
    switch (player)
    {
        case 1:
            p->orientation = 0;
            p->posX = INIPOSX_PLAYER1 * infoDisp.width;
            break;
        case 2:
            p->orientation = ALLEGRO_FLIP_HORIZONTAL;
            p->posX = INIPOSX_PLAYER2 * infoDisp.width;
            break;
        default:
            break;
    }

    switch (idPlayer)
    {
        case RYU:
            p->spInf.sprites = al_load_bitmap ("./Assets/Images/Characters/RyuSprites.png");
            fillSpritesRyu (p);
            p->idealsize = RYU_IDEALSIZE;
            break;
        case KEN:
            p->spInf.sprites = al_load_bitmap ("./Assets/Images/Characters/KenSprites.png");
            fillSpritesKen (p);
            p->idealsize = KEN_IDEALSIZE;
            break;
        case ZANGIEF:
            p->spInf.sprites = al_load_bitmap ("./Assets/Images/Characters/ZangiefSprites.png");
            fillSpritesZangief (p);
            p->idealsize = ZANGIEF_IDEALSIZE;
            break;
        case BLANKA:
            p->spInf.sprites = al_load_bitmap ("./Assets/Images/Characters/BlankaSprites.png");
            fillSpritesBlanka (p);
            p->idealsize = BLANKA_IDEALSIZE;
            break;
    }

    if (!p->spInf.sprites) falha ("Erro ao carregar folha de sprites");

    p->spInf.x = p->spInf.prop[IDLE][0].x;
    p->spInf.y = p->spInf.prop[IDLE][0].y;
    p->width = p->spInf.prop[IDLE][0].w;
    p->height = p->spInf.prop[IDLE][0].h;
    p->posY = IniPosY (infoDisp.height, p);
}

void destroyPlayer (player *p)
{
    al_destroy_bitmap (p->spInf.sprites);
}

unsigned char freezePlayers (player *p1, player *p2)
{
    return (p1->isAttacking || p2->isAttacking);
}

void changePosition (player *p, int id, unsigned char freeze)
{
    float scale = Scale (p, infoDisp.height);

    if (p->state == SPECIAL)
    {
        switch (id)
        {
            case RYU:
            case KEN:
                if (p->frame == 28)
                    p->posY = IniPosY (infoDisp.height, p);
                if (p->frame != 0 && p->frame % 4 == 0)
                {
                    if (p->orientation == ALLEGRO_FLIP_HORIZONTAL)
                        p->posX -= (int)(RYU_SPECIAL_XOFFSET * infoDisp.width);
                    else
                        p->posX += (int)(RYU_SPECIAL_XOFFSET * infoDisp.width);
                }

                break;
            default:
                break;
        }
    }
    else if (p->isAttacking) 
    {
        if (id == ZANGIEF && p->state == PUNCHING && p->spriteIndex == 5)
            if (p->frame == 12) p->posY = crouchYPos (p);
        if (id == BLANKA && p->state == KICKING)
            if (p->frame == 12) p->posY = IniPosY (infoDisp.height, p);

        if (p->orientation == ALLEGRO_FLIP_HORIZONTAL)
        {
            if (p->frame == 0)
                p->posX -= (int)(p->spInf.prop[p->state][p->spriteIndex].xoff1 * scale);
            else if (p->frame == 4)
                p->posX -= (int)(p->spInf.prop[p->state][p->spriteIndex + 1].xoff1 * scale);
            else if (p->frame == 8)
                p->posX += (int)(p->spInf.prop[p->state][p->spriteIndex].xoff1 * scale);
            else if (p->frame == 12)
                p->posX += (int)(p->spInf.prop[p->state][p->spriteIndex - 2].xoff1 * scale);
        }
        else 
        {
            if (p->frame == 0)
                p->posX -= (int)(p->spInf.prop[p->state][p->spriteIndex].xoff0 * scale);
            else if (p->frame == 4)
                p->posX -= (int)(p->spInf.prop[p->state][p->spriteIndex + 1].xoff0 * scale);
            else if (p->frame == 8)
                p->posX += (int)(p->spInf.prop[p->state][p->spriteIndex].xoff0 * scale);
            else if (p->frame == 12)
                p->posX += (int)(p->spInf.prop[p->state][p->spriteIndex - 2].xoff0 * scale);
        }
    }
    else if (p->state == RECOVERING)
    {
        /* Knockback */
        if (p->frame == 5)
        {
            if (p->orientation == ALLEGRO_FLIP_HORIZONTAL)
                p->posX += (int)(HITOFF * infoDisp.width);
            else
                p->posX -= (int)(HITOFF * infoDisp.width);
        }
        else if (p->frame == 10)
        {
            if (p->spriteIndex == 0)
                p->posY = IniPosY (infoDisp.height, p);
            else
                p->posY = crouchYPos (p);
        }
    }

    if (p->controle.baixo) 
    {
        /* Fazer player agachar */
        if (!p->controle.cima && p->state == IDLE)
        {
            p->posY = crouchYPos (p);
            p->state = CROUCHING;
            p->spriteIndex = 0;
            p->frame = 0;
        }
    }
    else 
    {
        /* Desfazer agachamento */ 
        if (p->state == CROUCHING)
        {
            p->state = IDLE;
            p->posY = IniPosY (infoDisp.height, p); 
            p->spriteIndex = 0; 
        }
        else
        {
            /* Players ficam imoveis durante ataques e recuperacoes */
            if (p->controle.direita && !freeze) p->posX += (int)(MOV * infoDisp.width);
            if (p->controle.esquerda && !freeze) p->posX -= (int)(MOV * infoDisp.width);
            if (p->controle.cima && p->state == IDLE)
            {
                p->state = JUMPING;
                p->spriteIndex = 0;
                p->frame = 0;
                p->speedYAxis = -SPEED_Y;
            }
        }
    }

    if (p->state == JUMPING)
    {
        p->speedYAxis += GRAVITY;
        p->posY += (int)(p->speedYAxis * (JUMP_PROP * infoDisp.height));
        
        /* Fim do pulo */
        if (p->posY == IniPosY (infoDisp.height, p))
        {
            p->state = IDLE;
            p->spriteIndex = 0;
        }
    }
}

void checkPositions (player *p1, player *p2)
{
    int distX, distY, auxH;
    float scaleP1 = Scale (p1, infoDisp.height), scaleP2 = Scale (p2, infoDisp.height);
    float modifier, auxScale;

    /* Verifica orientacao errada */
    if ((p1->orientation == 0 && p1->posX > p2->posX) || 
        (p1->orientation == ALLEGRO_FLIP_HORIZONTAL && p1->posX < p2->posX)) {
            flipPlayer (p1);
            flipPlayer (p2);
    }

    /* Impede sprites fora da tela */
    if (p1->posX < 0) 
        p1->posX = 0;
    else if (p1->posX + scaleP1 * p1->width > infoDisp.width) 
        p1->posX = infoDisp.width - scaleP1 * p1->width;

    if (p2->posX < 0) 
        p2->posX = 0;
    else if (p2->posX + scaleP2 * p2->width > infoDisp.width) 
        p2->posX = infoDisp.width - scaleP2 * p2->width;

    /* Nao ocorre verificacao de sobreposicao em ataques */
    if (p1->isAttacking || p2->isAttacking) return;

    /* Impede sobreposicao de sprites */
    distX = abs(p1->posX - p2->posX);
    distY = abs(p1->posY - p2->posY);
    if (al_get_display_flags (janela) & ALLEGRO_FULLSCREEN_WINDOW) modifier = 0.0005; 
    else modifier = 0.001;
    if (p1->posY < p2->posY)
    {
        auxH = p1->height;
        auxScale = scaleP1;
    }
    else
    {
        auxH = p2->height;
        auxScale = scaleP2;
    }

    if (p1->orientation == 0)
    {
        if ((distY < auxH * auxScale) && (distX < (p1->width - SHADOWLEN) * scaleP1))
        {
            if (p1->controle.direita)
            {
                if (p2->controle.esquerda) 
                    p2->posX += MOV * infoDisp.width;

                p1->posX -= (MOV - modifier) * infoDisp.width;
            }
            else if (p2->controle.esquerda)
            {
                p2->posX += MOV * infoDisp.width;
            }
            else 
            {
                p1->posX -= MOV * infoDisp.width / 2;
                p2->posX += MOV * infoDisp.width / 2;
            }
        }      
    }
    else 
    {
        if ((distY < auxH * auxScale) && (distX < (p2->width - SHADOWLEN) * scaleP2))
        {
            if (p1->controle.esquerda)
            {
                if (p2->controle.direita) 
                    p2->posX -= (MOV - modifier) * infoDisp.width;

                p1->posX += MOV * infoDisp.width;
            }
            else if (p2->controle.direita) 
            {
                p2->posX -= (MOV - modifier) * infoDisp.width;
            }
            else 
            {
                p1->posX += MOV * infoDisp.width / 2;
                p2->posX -= MOV * infoDisp.width / 2;
            }
        }
    }
}

void changeSprite (player *p, int id)
{
    if (p->state == JUMPING)
    {
        if (p->speedYAxis == -5 || p->speedYAxis == 5)
            ++p->spriteIndex;
    }
    else if (p->state == PUNCHING || p->state == KICKING)
    {
        if (p->frame == 12)
        {
            returnToPreviousState (p, id);
            p->isAttacking = 0;
            p->spriteIndex = 0;
        }
        else
        {
            if (p->frame != 0 && p->frame % 4 == 0)
                ++p->spriteIndex;
        }
    }
    else if (p->state == SPECIAL)
    {
        switch (id)
        {
            case RYU:
            case KEN:
                if (p->frame == 28)
                {
                    returnToPreviousState (p, id);
                    p->isAttacking = 0;
                    p->spriteIndex = 0;
                    break;
                }

                if (p->frame == 16)
                    p->spriteIndex = 0;
                else if (p->frame != 0 && p->frame % 4 == 0)
                    ++p->spriteIndex;

                break;
            case ZANGIEF:
            case BLANKA:
                if (p->frame == 24)
                {
                    returnToPreviousState (p, id);
                    p->posY = IniPosY (infoDisp.height, p);
                    p->isAttacking = 0;
                    p->spriteIndex = 0;
                    break;
                }
                
                if (p->frame != 0 && p->frame % 3 == 0)
                    ++p->spriteIndex;

                break;
        }
    }
    else if (p->state == RECOVERING)
    {
        if (p->frame == 10)
        {
            if (p->spriteIndex == 0)
                p->state = IDLE;
            if (p->spriteIndex == 1)
                p->state = CROUCHING;

            p->spriteIndex = 0;
        }
    }
    else if (p->state == IDLE) 
    {
        if (p->frame == 28) 
            p->spriteIndex = 0;
        else if (p->frame != 0 && p->frame % 7 == 0) 
            ++p->spriteIndex;
    }

    setSprite (p);
}

void updateFrame (player *p)
{
    ++p->frame;
    p->frame = p->frame % MAX_FRAMES;
}

void resetPlayers (player *p1, player *p2)
{
    p1->spriteIndex = p1->frame = p2->spriteIndex = p2->frame = 0;
    p1->posY = IniPosY (infoDisp.height, p1);
    p2->posY = IniPosY (infoDisp.height, p2);
    p1->isAttacking = p2->isAttacking = 0;
    p1->life = p2->life = 0xff;

    p1->posX = INIPOSX_PLAYER1 * infoDisp.width;
    p1->state = IDLE;
    setSprite (p1);
    startControl (&p1->controle);
    memset (p1->attackBuffer, 0, sizeof (p1->attackBuffer[0]) * TAM_ATTACK_BUFFER);
    
    p2->posX = INIPOSX_PLAYER2 * infoDisp.width;
    p2->state = IDLE;
    setSprite (p2);
    startControl (&p2->controle);
    memset (p2->attackBuffer, 0, sizeof (p2->attackBuffer[0]) * TAM_ATTACK_BUFFER);
}

void resizeDisplay (player *p1, player *p2)
{
    float xPropjog1, xPropjog2;

    if (p1->state != IDLE || p2->state != IDLE) return;

    xPropjog1 = (float)p1->posX / infoDisp.width;
    xPropjog2 = (float)p2->posX / infoDisp.width;

    flipDisplaySize ();

    p1->posX = xPropjog1 * infoDisp.width;
    p2->posX = xPropjog2 * infoDisp.width;
    p1->posY = IniPosY (infoDisp.height, p1);
    p2->posY = IniPosY (infoDisp.height, p2);
}