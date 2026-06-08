#include "../Include/attack.h"
#include "../Include/globals.h"
#include "../Include/defines.h"
#include "../Include/aux.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/bitmap_draw.h>
#include <allegro5/color.h>
#include <allegro5/display.h>
#include <allegro5/keycodes.h>
#include <string.h>
// #include <stdio.h> ~Testes

int damage = LOW_DAMAGE;

unsigned char alive (player *p)
{
    return (p->life > 0);
}

void setPunch (player *p, int id)
{
    int dif;

    p->isAttacking = 1;
    p->frame = 0;
    p->spriteIndex = 0;

    switch (id)
    {
        case RYU:
        case KEN:
            if (p->state == CROUCHING)
                p->spriteIndex = 6;
            else if (p->orientation == ALLEGRO_FLIP_HORIZONTAL)
                p->spriteIndex = 3;
            break;
        case ZANGIEF:
            if (p->state == CROUCHING)
            {
                dif = p->spInf.prop[PUNCHING][3].h - p->height;
                p->posY -= (int)(dif * Scale (p, infoDisp.height));
            }
            /* fall through */
        case BLANKA:
            if (p->state == CROUCHING)
                p->spriteIndex = 3;
            break;
    }

    p->state = PUNCHING; 
}

void setKick (player *p)
{
    p->state = KICKING;
    p->isAttacking = 1;
    p->frame = 0; 
    p->spriteIndex = 0;

    if (p->id == BLANKA)
        p->posY += (p->height - p->spInf.prop[KICKING][0].h) * Scale (p, infoDisp.height);
}

void setSpecial (player *p, int id)
{
    float scale = Scale (p, infoDisp.height);

    p->state = SPECIAL;
    p->isAttacking = 1;
    p->frame = 0; 
    p->spriteIndex = 0; 

    switch (id)
    {
        case RYU:
            p->posY -= (int)(RYU_SPECIAL_YOFFSET * scale);
            break;
        case KEN:
            p->posY -= (int)(KEN_SPECIAL_YOFFSET * scale);
            break;
        case BLANKA:
            p->posY += (int)((p->height - p->spInf.prop[SPECIAL][0].h) * scale);
        default:
            break;
    }
}

char verifySpecial (int buffer[], int id)
{
    char verifica = 1;

    switch (id)
    {
        case 1:
            if (buffer[0] != ALLEGRO_KEY_F)
                verifica = 0;
            if (buffer[1] != ALLEGRO_KEY_F)
                verifica = 0;
            if (buffer[2] != ALLEGRO_KEY_T)
                verifica = 0;
            if (buffer[3] != ALLEGRO_KEY_F)
                verifica = 0;
            break;
        case 2:
            if (buffer[0] != ALLEGRO_KEY_PAD_4)
                verifica = 0;
            if (buffer[1] != ALLEGRO_KEY_PAD_4)
                verifica = 0;
            if (buffer[2] != ALLEGRO_KEY_PAD_8)
                verifica = 0;
            if (buffer[3] != ALLEGRO_KEY_PAD_4)
                verifica = 0;
            break;
    }

    if (verifica) memset (buffer, 0, sizeof (buffer[0]) * TAM_ATTACK_BUFFER);

    return verifica;
}

void registerKeyToBuffer (player *p, int key)
{
    for (int i = 0; i < (TAM_ATTACK_BUFFER - 1); i++)
        p->attackBuffer[i] = p->attackBuffer[i + 1];

    p->attackBuffer[TAM_ATTACK_BUFFER - 1] = key;
}

void checkAttack (player *p, int id)
{
    if (p->state == IDLE || p->state == CROUCHING)
    {
        if (p->state == IDLE && verifySpecial (p->attackBuffer, id))
            setSpecial (p, p->id);
        else if (p->state == IDLE && p->controle.chute)
            setKick (p);
        else if (p->controle.soco) 
            setPunch (p, p->id);
    }
}

void updateBox (player *p, char flag)
{
    float scale = Scale (p, infoDisp.height);
    box *ptr;

    switch (flag) 
    {
        case HITBOX:
            if (p->state == SPECIAL)
            {
                if (p->frame == 0 || p->frame == 16)
                    p->hitB = p->spInf.prop[p->state][0].hitB;
                else
                    p->hitB = p->spInf.prop[p->state][2].hitB;
            }
            else
            {
                p->hitB = p->spInf.prop[p->state][p->spriteIndex].hitB;
            }

            ptr = &p->hitB;
            break;
        case HURTBOX:
            if (p->state == RECOVERING) return;
            p->hurtB = p->spInf.prop[p->state][p->spriteIndex].hurtB;
            ptr = &p->hurtB;
            break;
        default:
            return;
    }

    ptr->y = p->posY + ptr->y * scale;
    if (p->orientation == ALLEGRO_FLIP_HORIZONTAL)
        ptr->x = p->posX + (p->width - ptr->x) * scale; 
    else 
        ptr->x = p->posX + ptr->x * scale;
}

void verifyDamage (player *atk, player *def)
{
    double scaleAtk = Scale (atk, infoDisp.height), scaleDef = Scale (def, infoDisp.height);
    double auxScale;
    unsigned char activeFrame = 0, wasHit = 0, valid = 0;
    int distX, distY, auxH; 
    
    /* players entram em estado BLOCKING somente em caso de ataque do oponente */
    if ((def->orientation == 0 && def->controle.esquerda) ||
        (def->orientation == ALLEGRO_FLIP_HORIZONTAL && def->controle.direita)) {
            if (def->state == IDLE)
            {
                auxH = (def->spInf.prop[IDLE][0].h - def->spInf.prop[BLOCKING][0].h);
                def->state = BLOCKING;
                def->spriteIndex = 0;
                valid = 1;
            }
            else if (def->state == CROUCHING)
            {
                auxH = (def->spInf.prop[CROUCHING][0].h - def->spInf.prop[BLOCKING][1].h);
                def->state = BLOCKING;
                def->spriteIndex = 1;
                valid = 1;
            }
            
            if (valid)
            {
                def->posY += (int)(auxH * scaleDef);
                setSprite (def);
            }
    }
    else
    {
        distX = abs (atk->hitB.x - def->hurtB.x);
        distY = abs (atk->hitB.y - def->hurtB.y);
        if (def->hurtB.y < atk->hitB.y) 
        {
            auxH = def->hurtB.height;
            auxScale = scaleDef;
        }
        else
        {
            auxH = atk->hitB.height;
            auxScale = scaleAtk;
        }

        if (atk->state == SPECIAL)
        {
            if (atk->id == RYU || atk->id == KEN)
            {
                if (atk->frame == 0 || atk->frame == 8 || atk->frame == 16 || atk->frame == 24)
                    activeFrame = 1;
            }  
            else if (atk->id == ZANGIEF)
            {
                if (atk->frame == 6 || atk->frame == 12 || atk->frame == 18)
                    activeFrame = 1;
            }
            else if (atk->id == BLANKA)
            {
                if (atk->frame == 0 || atk->frame == 6 || atk->frame == 12 || atk->frame == 18)
                    activeFrame = 1;
            }

            if (activeFrame && (distX <= (def->hurtB.width * scaleDef + atk->hitB.width * scaleAtk)) && 
                (distY < auxH * auxScale))
                {
                    wasHit = 1;
                    if (def->life % 15 != 0) 
                    {
                        def->life -= damage;
                        damage = (damage == LOW_DAMAGE ? damage + 1 : LOW_DAMAGE);
                    }
                    else 
                    {
                        def->life -= HIGH_DAMAGE;
                    }
                }
        }
        else if (def->state != RECOVERING)
        {
            if ((atk->frame == 4) && (distY < auxH * auxScale) && 
                (distX <= (def->hurtB.width * scaleDef + atk->hitB.width * scaleAtk)))
                {
                    wasHit = 1;
                    def->life -= damage;
                    damage = (damage == LOW_DAMAGE ? damage + 1 : LOW_DAMAGE);
                }
        }
    }

    if (wasHit)
    {
        /* ataque eh invalidado em caso de dano */
        def->isAttacking = 0;
        def->frame = 0;
        if (def->state == CROUCHING)
        {
            def->spriteIndex = 1;
            def->posY += (int)((def->height - def->spInf.prop[RECOVERING][1].h) * scaleDef);
        }    
        else
        {
            def->spriteIndex = 0;
            def->posY += (int)((def->height - def->spInf.prop[RECOVERING][0].h) * scaleDef);
        }
        def->state = RECOVERING;
        setSprite (def);
    }
}

void undoBlocking (player *p)
{
    double scale = Scale (p, infoDisp.height);

    if (p->state == BLOCKING)
    {
        if (p->spriteIndex == 0) 
            p->state = IDLE;
        if (p->spriteIndex == 1)
            p->state = CROUCHING;
        p->spriteIndex = 0;
        setSprite (p);

        p->posY = IniPosY (infoDisp.height, p);
        p->posY += (int)((p->spInf.prop[IDLE][0].h - p->spInf.prop[p->state][0].h) * scale); 
    }
}

void checkDamage (player *p1, player *p2)
{
    /* inicialmente assume que players nao estao no modo BLOCKING */
    undoBlocking(p1);
    undoBlocking(p2);

    if (p1->isAttacking)
    {
        updateBox (p1, HITBOX);
        updateBox (p2, HURTBOX);
        verifyDamage(p1, p2); 
    }
        
    if (p2->isAttacking)
    {
        updateBox (p2, HITBOX);
        updateBox (p1, HURTBOX);
        verifyDamage(p2, p1);
    }
}

//=============================================================================
// Barra de vida dos players
//=============================================================================
void getName (char *name, int id)
{
    switch (id)
    {
        case RYU:
            strcpy (name, "Ryu");
            break;
        case KEN:
            strcpy (name, "Ken");
            break;
        case ZANGIEF:
            strcpy (name, "Zangief");
            break;
        case BLANKA:
            strcpy (name, "Blanka");
            break;
        default:
            break;
    }
}

void drawHealthBars (ALLEGRO_BITMAP *bar, player *p1, player *p2)
{
    int wD, hD, xBar1, xBar2, yBar1, yBar2, dif, aux, fontSize;
    float scale = HB_WPROP * infoDisp.width;
    char name[12];
    ALLEGRO_COLOR cor;
    ALLEGRO_FONT *fonte;

    fontSize = (int)(FONT_PROP * infoDisp.width);
    fonte = al_load_ttf_font("./Assets/Fonts/arcadeFont.ttf", fontSize, 0);
    if (!fonte) falha ("Erro ao carregar barra de vida");

    wD = infoDisp.width; hD = infoDisp.height;
    xBar1 = HB1_XPROP * wD;
    yBar1 = HB1_YPROP * hD;
    xBar2 = HB2_XPROP * wD;
    yBar2 = HB2_YPROP * hD;

    al_draw_scaled_rotated_bitmap (bar, 0, 0, xBar1, yBar1, scale, scale, 90 * (ALLEGRO_PI / 180), 0);
    al_draw_scaled_rotated_bitmap (bar, 0, 0, xBar2, yBar2, scale, scale, 90 * (ALLEGRO_PI / 180), 0);

    cor = al_map_rgb (0, 20, 100);
    getName(name, p1->id);
    strcat (name, "'s");
    aux = xBar1 + 12 * scale; 
    al_draw_text (fonte, cor, aux, yBar1, 0, name);
    al_draw_text (fonte, cor, aux, yBar1 + (int)(fontSize * 5 / 6), 0, "Life");

    getName(name, p2->id);
    strcat (name, "'s");
    aux = xBar2 - getBmpH (bar) * scale - getTxtW (fonte, name) - 6 * scale;
    al_draw_text (fonte, cor, aux, yBar2, 0, name);
    aux += getTxtW (fonte, name) - getTxtW (fonte, "Life");
    al_draw_text (fonte, cor, aux, yBar2 + (int)(fontSize * 5 / 6), 0, "Life");

    cor = al_map_rgb (150, 150, 150);
    dif = (0xff - p1->life) / 17;
    if (dif > 0)
    {
        al_draw_filled_rectangle (xBar1 - 53 * scale, yBar1 + 15 * scale, xBar1 - 17 * scale,
                                  yBar1 + (13 + dif * 26) * scale, cor);
    }
    
    dif = (0xff - p2->life) / 17;
    if (dif > 0)
    {
        al_draw_filled_rectangle (xBar2 - 53 * scale, yBar2 + 15 * scale, xBar2 - 17 * scale,
                                  yBar2 + (13 + dif * 26) * scale, cor);
    }

    al_destroy_font (fonte);   
}