#include "../Include/aux.h"
#include <allegro5/allegro_audio.h>

//=============================================================================
// Funcoes auxiliares gerais
//=============================================================================

static inline void refresh () {al_flip_display ();}

void falha (char *str)
{
    fprintf (stderr, "%s\n", str);
    exit (EXIT_FAILURE);
}

void fadeOut (ALLEGRO_BITMAP* tela)
{
    for (float i = 2; i <= 10; i++)
    {
        al_clear_to_color (al_map_rgb (0, 0, 0));
        al_draw_bitmap (tela, 0, 0, 0);
        al_draw_filled_rectangle (0, 0, infoDisp.width, infoDisp.height, al_map_rgba_f (0, 0, 0, i / 10));
        refresh ();
        al_rest (0.03);
    }

    al_destroy_bitmap (tela);
}

void fadeMusic (ALLEGRO_AUDIO_STREAM* musica)
{
    float volume = 0.5;

    for (float i = 0; i <= 5; i++)
    {
        al_set_audio_stream_gain (musica, volume - (i / 10));
        al_rest (0.15);
    }

    al_detach_audio_stream (musica);
}

void flipDisplaySize ()
{
    if (infoDisp.height == fullscreenH)
    {
        infoDisp.height = fullscreenH / 2;
        infoDisp.width = fullscreenW / 2;
        al_set_display_flag (janela, ALLEGRO_FULLSCREEN_WINDOW, false);
    }
    else
    {
        infoDisp.height = fullscreenH;
        infoDisp.width = fullscreenW;
        al_set_display_flag (janela, ALLEGRO_FULLSCREEN_WINDOW, true);
    }

    al_resize_display(janela, infoDisp.width, infoDisp.height);
}

//=============================================================================
// Funcoes auxiliares de player.c e attack.c
//=============================================================================

double Scale (player *p, int h) {return h / p->idealsize;}

int IniPosY (int h, player *p) 
{
    switch (op->background) 
    {
        case DINF:
            return INIPOSY_PLAYER_DINF * h - p->spInf.prop[IDLE][0].h * Scale(p, h);
            break;
        case PASSARELA:
            return INIPOSY_PLAYER_PASSARELA * h - p->spInf.prop[IDLE][0].h * Scale(p, h);
            break;
        case CORREDOR:
            return INIPOSY_PLAYER_CORREDOR * h - p->spInf.prop[IDLE][0].h * Scale(p, h);
            break;
        case SALA:
            return INIPOSY_PLAYER_SALA * h - p->spInf.prop[IDLE][0].h * Scale(p, h);
            break;
        default:
            return 0;
            break;
    }
}

void setSprite (player *p)
{
    p->spInf.x = p->spInf.prop[p->state][p->spriteIndex].x;
    p->spInf.y = p->spInf.prop[p->state][p->spriteIndex].y;
    p->width = p->spInf.prop[p->state][p->spriteIndex].w;
    p->height = p->spInf.prop[p->state][p->spriteIndex].h; 
}