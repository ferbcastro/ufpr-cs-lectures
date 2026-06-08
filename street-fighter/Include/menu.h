#ifndef __MENU__
#define __MENU__

#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>

typedef struct gameOptions
{
    unsigned char mode;
    unsigned char idPlayer1;
    unsigned char idPlayer2;
    unsigned char background;
} gameOptions;

extern gameOptions *op;

void initGameOptions ();

unsigned char menuUI ();

unsigned char optionsMenuUI ();

unsigned char playerAndBkgMenuUI ();

void setBackground (ALLEGRO_AUDIO_STREAM **msc, ALLEGRO_BITMAP **bkg, unsigned char bkgIndex);

unsigned char pauseMenuUI (ALLEGRO_BITMAP *bkg);
#endif