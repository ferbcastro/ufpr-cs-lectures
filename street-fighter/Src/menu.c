#include "../Include/menu.h"
#include "../Include/aux.h"
#include "../Include/defines.h"
#include "../Include/globals.h"
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_font.h>
#include <allegro5/bitmap.h>
#include <allegro5/color.h>
#include <allegro5/display.h>
#include <allegro5/drawing.h>
#include <allegro5/events.h>
#include <allegro5/keyboard.h>
#include <allegro5/keycodes.h>

static inline void refresh () {al_flip_display ();}

//=============================================================================
// Menu de Opcoes do Jogo
//=============================================================================

void initGameOptions ()
{
    op->mode = 0;
}

unsigned char menuSelect (ALLEGRO_EVENT *e, unsigned char opcaoAnt)
{
    int isFullscreen = al_get_display_flags (janela) & ALLEGRO_FULLSCREEN_WINDOW;

    if (e->type == ALLEGRO_EVENT_DISPLAY_CLOSE) return EXIT;

    if ((e->keyboard.keycode == ALLEGRO_KEY_MINUS && isFullscreen) ||
        (e->keyboard.keycode == ALLEGRO_KEY_EQUALS && !isFullscreen)) return FLIP_SIZE;

    if (e->type == ALLEGRO_EVENT_KEY_DOWN)
    {
        switch (e->keyboard.keycode)
        {
            case ALLEGRO_KEY_ENTER:
                return ENTER;
                break;
            case ALLEGRO_KEY_UP:
                return (opcaoAnt == 0 ? 1 : opcaoAnt - 1);
                break;
            case ALLEGRO_KEY_DOWN:
                return (opcaoAnt == 1 ? 0 : opcaoAnt + 1);
                break;
            default:
                break;
        }
    }

    return opcaoAnt;
}

void setOptionsMenuValues (float T1[], float T2[], float T3[], float T4[], ALLEGRO_FONT *fonte)
{
    T1[0] = (float)(infoDisp.width) / 2 - 5 * (float)(getTxtW (fonte, "Modo de Treinamento")) / 6;
    T2[0] = (float)(infoDisp.width) / 2 - 5 * (float)(getTxtW (fonte, "Modo de Treinamento")) / 6;
    T3[0] = (float)(infoDisp.width) / 2 + (float)(getTxtW (fonte, "Modo de Treinamento")) / 3;
    T4[0] = (float)(infoDisp.width) / 2 + (float)(getTxtW (fonte, "Modo de Treinamento")) / 3;
    T1[1] = (float)infoDisp.height / 2 - OPTIONS_MENU_DIST_PROP * infoDisp.height;
    T2[1] = (float)infoDisp.height / 2 + OPTIONS_MENU_DIST_PROP * infoDisp.height;
    T3[1] = (float)infoDisp.height / 2 - OPTIONS_MENU_DIST_PROP * infoDisp.height;
    T4[1] = (float)infoDisp.height / 2 + OPTIONS_MENU_DIST_PROP * infoDisp.height;
}

void resetColors (ALLEGRO_COLOR colors[])
{
    colors[0] = al_map_rgb (255, 255, 255);
    colors[1] = al_map_rgb (255, 255, 255);
    colors[2] = al_map_rgb (255, 255, 255);
    colors[3] = al_map_rgb (255, 255, 255);
}

unsigned char optionsMenuUI ()
{
    ALLEGRO_EVENT e;
    ALLEGRO_EVENT_QUEUE* fila;
    ALLEGRO_FONT* fonte;
    ALLEGRO_BITMAP* img;
    ALLEGRO_COLOR colors[4];
    unsigned char opcaoAnt, opcao = op->mode, coluna = 0;
    float infoT1[2], infoT2[2], infoT3[2], infoT4[2];

    fila = al_create_event_queue ();
    fonte = al_load_ttf_font("./Assets/Fonts/PixelFont.ttf", OPTIONS_MENU_FONT_PROP * infoDisp.height, 0);
    img = al_load_bitmap ("./Assets/Images/bAndWBackground.bmp");
    if (!fila || !fonte || !img) falha ("Erro ao carregar menu de opcoes");

    al_register_event_source (fila, al_get_keyboard_event_source());
    al_register_event_source (fila, al_get_display_event_source (janela));
    setOptionsMenuValues (infoT1, infoT2, infoT3, infoT4, fonte);

    while (opcao != ENTER && opcao != EXIT)
    {
        al_clear_to_color (al_map_rgb (0, 0, 0));
        al_draw_tinted_scaled_bitmap (img, al_map_rgba_f (0.3, 0.3, 0.3, 1), 0, 0,
                                      getBmpW (img), getBmpH (img), 0, 0, 
                                      infoDisp.width, infoDisp.height, 0);

        resetColors (colors);
        switch (opcao)
        {
            case NORMAL_MODE_NO_BOT:
                colors[0] = al_map_rgb (204, 26, 66);
                colors[2] = al_map_rgb (204, 26, 66);
                break;
            case TRAINING_MODE_NO_BOT:
                colors[1] = al_map_rgb (204, 26, 66);
                colors[2] = al_map_rgb (204, 26, 66);
                break;
            case NORMAL_MODE_BOT:
                colors[0] = al_map_rgb (204, 26, 66);
                colors[3] = al_map_rgb (204, 26, 66);
                break;
            case TRAINING_MODE_BOT:
                colors[1] = al_map_rgb (204, 26, 66);
                colors[3] = al_map_rgb (204, 26, 66);
                break;
            default:
                break;
        }
        al_draw_text (fonte, colors[0], infoT1[0], infoT1[1], 0, "Modo Normal");
        al_draw_text (fonte, colors[1], infoT2[0], infoT2[1], 0, "Modo de Treinamento");
        al_draw_text (fonte, colors[2], infoT3[0], infoT3[1], 0, "Multiplayer");
        al_draw_text (fonte, colors[3], infoT4[0], infoT4[1], 0, "Singleplayer");
        refresh ();

        opcaoAnt = opcao;
        al_wait_for_event (fila, &e);
        if (e.type == ALLEGRO_EVENT_KEY_UP || e.type == ALLEGRO_EVENT_KEY_CHAR) continue;

        if (e.type == ALLEGRO_EVENT_DISPLAY_CLOSE) opcao = EXIT;
        else if (e.keyboard.keycode == ALLEGRO_KEY_ENTER) opcao = ENTER;
        else if ((e.keyboard.keycode == ALLEGRO_KEY_MINUS && infoDisp.width == fullscreenW) ||
                 (e.keyboard.keycode == ALLEGRO_KEY_EQUALS && infoDisp.width != fullscreenW)) opcao = FLIP_SIZE;
        else
        {
            if (e.keyboard.keycode == ALLEGRO_KEY_RIGHT && coluna == 0) coluna = 1; 
            else if (e.keyboard.keycode == ALLEGRO_KEY_LEFT && coluna == 1) coluna = 0;
            else if (e.keyboard.keycode == ALLEGRO_KEY_UP || e.keyboard.keycode == ALLEGRO_KEY_DOWN)
            {
                if (coluna == 0)
                {
                    if (opcao == NORMAL_MODE_BOT) opcao = TRAINING_MODE_BOT;
                    else if (opcao == NORMAL_MODE_NO_BOT) opcao = TRAINING_MODE_NO_BOT;
                    else if (opcao == TRAINING_MODE_BOT) opcao = NORMAL_MODE_BOT;
                    else if (opcao == TRAINING_MODE_NO_BOT) opcao = NORMAL_MODE_NO_BOT;
                }
                else if (coluna == 1)
                {
                    if (opcao == NORMAL_MODE_BOT) opcao = NORMAL_MODE_NO_BOT;
                    else if (opcao == NORMAL_MODE_NO_BOT) opcao = NORMAL_MODE_BOT;
                    else if (opcao == TRAINING_MODE_BOT) opcao = TRAINING_MODE_NO_BOT;
                    else if (opcao == TRAINING_MODE_NO_BOT) opcao = TRAINING_MODE_BOT;
                }
            }
        }

        if (opcao == FLIP_SIZE)
        {
            flipDisplaySize ();
            al_destroy_font (fonte);
            fonte = al_load_ttf_font("./Assets/Fonts/PixelFont.ttf", OPTIONS_MENU_FONT_PROP * infoDisp.height, 0);
            setOptionsMenuValues (infoT1, infoT2, infoT3, infoT4, fonte);
            opcao = opcaoAnt;
        }
    }

    op->mode = opcaoAnt;

    al_destroy_font (fonte);
    al_destroy_bitmap (img);
    al_destroy_event_queue (fila);

    return (opcao == EXIT ? opcao : opcaoAnt);
}

//=============================================================================
// Menu principal do jogo
//=============================================================================

unsigned char menuUI ()
{
    ALLEGRO_EVENT evento;
    ALLEGRO_EVENT_QUEUE *fila;
    ALLEGRO_BITMAP *img[2];
    ALLEGRO_SAMPLE *msc;
    unsigned char opcaoAnt, opcao = 0;

    msc = al_load_sample ("./Assets/Audio/menuSong.ogg");
    fila = al_create_event_queue ();
    img[0] = al_load_bitmap ("./Assets/Images/menuImg1.bmp");
    img[1] = al_load_bitmap ("./Assets/Images/menuImg2.bmp"); 
    if (!fila || !img[0] || !img[1] || !msc) 
        falha ("Erro ao carregar menu principal");

    al_play_sample (msc, 1.2, 0, 1, ALLEGRO_PLAYMODE_LOOP, NULL);
    al_register_event_source (fila, al_get_keyboard_event_source());
    al_register_event_source (fila, al_get_display_event_source (janela));
    while (opcao != ENTER && opcao != EXIT)
    {
        al_clear_to_color (al_map_rgb (0, 0, 0));
        al_draw_scaled_bitmap(img[opcao], 0, 0, getBmpW (img[opcao]), 
                              getBmpH (img[opcao]), 0, 0, infoDisp.width, 
                              infoDisp.height, 0);
        
        refresh ();
        al_wait_for_event (fila, &evento);
        opcaoAnt = opcao;
        opcao = menuSelect (&evento, opcao);
        if (opcao == FLIP_SIZE)
        {
            flipDisplaySize ();
            opcao = opcaoAnt;
        }
    }

    fadeOut (al_clone_bitmap (al_get_backbuffer (janela)));

    al_destroy_event_queue (fila);
    al_destroy_sample (msc);
    al_destroy_bitmap (img[0]);
    al_destroy_bitmap (img[1]);

    return (opcao == EXIT ? opcao : opcaoAnt);
}

//=============================================================================
// Menu de personagens e locais
//=============================================================================

ALLEGRO_BITMAP *setCharactersMenuBkg (int id, float i[][4], ALLEGRO_BITMAP *bmps[], ALLEGRO_FONT *f)
{
    int id1, id2;
    float wD = (float)infoDisp.width, hD = (float)infoDisp.height;
    float xC, yC, wC, hC, xL, yL, hL;
    char str1[] = "PLAYER SELECT", str2[] = "LOCATION SELECT"; 

    xC = wD * C_XPROP;
    yC = hD * C_YPROP;
    wC = wD * C_WPROP;
    hC = hD * C_HPROP;
    xL = wD * L_XPROP;
    yL = hD * L_YPROP;
    hL = hD * L_HPROP;

    al_clear_to_color (al_map_rgb (0, 0, 0));
    al_draw_scaled_bitmap (bmps[0], 0, 0, getBmpW (bmps[0]), getBmpH (bmps[0]), 0, 0, wD, hD, 0);
    al_draw_rectangle (10, 10, wD / 2, hD - 10, al_map_rgb (128, 128, 128), 20);
    al_draw_rectangle (wD / 2, 10, wD - 10, hD - 10, al_map_rgb (128, 128, 128), 20);
    al_draw_text (f, al_map_rgb (0, 50, 200), wD / 4 - (float)getTxtW (f, str1) / 2, hD / 5, 0, str1);
    al_draw_text (f, al_map_rgb (0, 50, 200), 3 * wD / 4 - (float)getTxtW (f, str2) / 2, hD / 5, 0, str2);
    al_draw_scaled_bitmap (bmps[1], 0, 0, getBmpW (bmps[1]), getBmpH (bmps[1]), xC, yC, wC, hC, 0);
    al_draw_scaled_bitmap (bmps[2], 0, 0, getBmpW (bmps[2]), getBmpH (bmps[2]), xL, yL, wC, hL, 0);

    id1 = (id == SELECT_C1 ? SELECT_C2 : (id == SELECT_C2 ? SELECT_LOCAL : SELECT_C1));
    id2 = (id == SELECT_C1 ? SELECT_LOCAL : (id == SELECT_C2 ? SELECT_C1 : SELECT_C2));
    al_draw_scaled_bitmap (bmps[id1], 0, 0, getBmpW (bmps[id1]), getBmpH (bmps[id1]), 
                           i[id1 - 3][0], i[id1 - 3][1], i[id1 - 3][2], i[id1 - 3][3], 0);
    al_draw_scaled_bitmap (bmps[id2], 0, 0, getBmpW (bmps[id2]), getBmpH (bmps[id2]), 
                           i[id2 - 3][0], i[id2 - 3][1], i[id2 - 3][2], i[id2 - 3][3], 0);

    return al_clone_bitmap (al_get_backbuffer (janela));
}

unsigned char characterSelect (ALLEGRO_EVENT *e, unsigned char opcaoAnt)
{
    if (e->type == ALLEGRO_EVENT_DISPLAY_CLOSE) return EXIT;

    if ((e->keyboard.keycode == ALLEGRO_KEY_MINUS && infoDisp.width == fullscreenW) ||
        (e->keyboard.keycode == ALLEGRO_KEY_EQUALS && infoDisp.width != fullscreenW)) return FLIP_SIZE;

    if (e->type == ALLEGRO_EVENT_KEY_DOWN)
    {
        switch (e->keyboard.keycode)
        {
            case ALLEGRO_KEY_ENTER:
                return ENTER;
                break;
            case ALLEGRO_KEY_RIGHT:
                return (opcaoAnt == (NUM_PLAYERS - 1) ? 0 : opcaoAnt + 1);
                break;
            case ALLEGRO_KEY_LEFT:
                return (opcaoAnt == 0 ? (NUM_PLAYERS - 1) : opcaoAnt - 1);
                break;
        }
    }

    return opcaoAnt;
}

void setLoopValues (float i[][4], int prevW, char firstUse)
{
    float prop;

    if (!firstUse)
    {
        prop = i[SELECT_C1 - 3][0] / prevW;
        i[SELECT_C1 - 3][0] = prop * infoDisp.width;
        prop = i[SELECT_C2 - 3][0] / prevW;
        i[SELECT_C2 - 3][0] = prop * infoDisp.width;
        prop = i[SELECT_LOCAL - 3][0] / prevW;
        i[SELECT_LOCAL - 3][0] = prop * infoDisp.width;
    }
    else
    {
        i[SELECT_C1 - 3][0] = S1_XPROP * infoDisp.width;
        i[SELECT_C2 - 3][0] = S2_XPROP * infoDisp.width;
        i[SELECT_LOCAL - 3][0] = S3_XPROP * infoDisp.width;
    }

    i[SELECT_C1 - 3][1] = S1_YPROP * infoDisp.height;
    i[SELECT_C1 - 3][2] = S_WPROP * infoDisp.width;
    i[SELECT_C1 - 3][3] = S1_HPROP * infoDisp.height;

    i[SELECT_C2 - 3][1] = S2_YPROP * infoDisp.height;
    i[SELECT_C2 - 3][2] = S_WPROP * infoDisp.width;
    i[SELECT_C2 - 3][3] = S2_HPROP * infoDisp.height;

    i[SELECT_LOCAL - 3][1] = S3_YPROP * infoDisp.height;
    i[SELECT_LOCAL - 3][2] = S_WPROP * infoDisp.width;
    i[SELECT_LOCAL - 3][3] = S3_HPROP * infoDisp.height;

    i[3][0] = C_XPROP * infoDisp.width;
    i[3][1] = (C_YPROP + 0.34) * infoDisp.height;
    i[4][0] = L_XPROP * infoDisp.width;
    i[4][1] = (L_YPROP + 0.17) * infoDisp.height;
}

char playerAndBkgLoop (int id, float i[][4], ALLEGRO_BITMAP *bmps[], char *strings[], unsigned char *op) 
{
    ALLEGRO_EVENT evento;
    ALLEGRO_EVENT_QUEUE *fila;
    ALLEGRO_BITMAP *plano;
    ALLEGRO_FONT *fonteColorida = NULL, *fontePixel = NULL;
    unsigned char opcao = 0, opcaoAnt;
    int idTexto, prevWidth;
    float x;

    fila = al_create_event_queue ();
    fontePixel = al_load_ttf_font ("./Assets/Fonts/PixelFont.ttf", FONT_PROP * infoDisp.height, 0);
    fonteColorida = al_load_ttf_font ("./Assets/Fonts/largeColourFont.ttf", FONT_PROP * infoDisp.height, 0);
    if (!fila || !fontePixel || !fonteColorida) falha ("Erro ao carregar menu de players e locais");

    al_register_event_source (fila, al_get_display_event_source (janela));
    al_register_event_source (fila, al_get_keyboard_event_source());
    plano = setCharactersMenuBkg (id, i, bmps, fonteColorida);
    idTexto = (id == SELECT_C1 ? 3 : (id == SELECT_C2 ? 3 : 4));

    while (opcao != ENTER && opcao != EXIT)
    {
        al_clear_to_color (al_map_rgb (0, 0, 0));
        al_draw_bitmap (plano, 0, 0, 0);
        switch (opcao)
        {
            case 0:
                x = i[id - 3][0]; 
                break;
            case 1:
                x = i[id - 3][0] + S_OFFSET * infoDisp.width; 
                break;
            case 2:
                x = i[id - 3][0] + 2 * S_OFFSET * infoDisp.width;
                break;
            case 3:
                x = i[id - 3][0] + 3 * S_OFFSET * infoDisp.width;
                break;    
            default:
                break;
        }

        al_draw_text (fontePixel, al_map_rgb (0, 0, 150), i[idTexto][0], i[idTexto][1], 0, strings[opcao]);
        al_draw_scaled_bitmap (bmps[id], 0, 0, getBmpW (bmps[id]), getBmpH (bmps[id]), x, 
                               i[id - 3][1], i[id - 3][2], i[id - 3][3], 0);

        refresh ();
        opcaoAnt = opcao;
        al_wait_for_event (fila, &evento);
        opcao = characterSelect (&evento, opcaoAnt);
        if (opcao == FLIP_SIZE)
        {
            prevWidth = infoDisp.width;
            flipDisplaySize ();
            setLoopValues (i, prevWidth, 0);

            al_destroy_bitmap (plano);
            al_destroy_font (fonteColorida);
            al_destroy_font (fontePixel);
            fontePixel = al_load_ttf_font ("./Assets/Fonts/PixelFont.ttf", FONT_PROP * infoDisp.height, 0); 
            fonteColorida = al_load_ttf_font ("./Assets/Fonts/largeColourFont.ttf", FONT_PROP * infoDisp.height, 0);
            if (!fonteColorida || !fontePixel) falha ("Erro ao carregar fonte");

            plano = setCharactersMenuBkg (id, i, bmps, fonteColorida);
            opcao = opcaoAnt;
        }
    }

    i[id - 3][0] = x;
    *op = opcaoAnt;

    al_destroy_event_queue (fila);
    al_destroy_font (fonteColorida);
    al_destroy_font (fontePixel);
    al_destroy_bitmap (plano);

    return opcao;
}

unsigned char playerAndBkgMenuUI ()
{
    ALLEGRO_BITMAP *bmps[6], *tela;
    ALLEGRO_SAMPLE *msc = NULL;
    ALLEGRO_SAMPLE_ID mscId;
    unsigned char opcao;
    char *characters[] = {"Ryu", "Ken", "Zangief", "Blanka"};
    char *locations[] = {"Lab", "Passarela", "Corredor", "Sala"};
    float info[5][4];

    bmps[0] = al_load_bitmap ("./Assets/Images/Backgrounds/mural.bmp");
    bmps[1] = al_load_bitmap ("./Assets/Images/Characters/characters.bmp");
    bmps[2] = al_load_bitmap ("./Assets/Images/locations.bmp");
    bmps[3] = al_load_bitmap ("./Assets/Images/Characters/selectPlayer1.bmp"); 
    bmps[4] = al_load_bitmap ("./Assets/Images/Characters/selectPlayer2.bmp");
    bmps[5] = al_load_bitmap ("./Assets/Images/selectLocation.bmp");
    msc = al_load_sample ("./Assets/Audio/CharacterSelectTheme.ogg");

    al_play_sample (msc, 0.5, 0, 1, ALLEGRO_PLAYMODE_LOOP, &mscId);
    setLoopValues (info, 0, 1);

    /* Escolha do primeiro jogador */
    opcao = playerAndBkgLoop (SELECT_C1, info, bmps, characters, &op->idPlayer1);
    if (opcao == EXIT) return EXIT;

    /* Escolha do segundo jogador */
    opcao = playerAndBkgLoop (SELECT_C2, info, bmps, characters, &op->idPlayer2);
    if (opcao == EXIT) return EXIT;

    /* Escolha do plano de fundo */
    opcao = playerAndBkgLoop (SELECT_LOCAL, info, bmps, locations, &op->background);
    if (opcao == EXIT) return EXIT;

    tela = al_clone_bitmap (al_get_backbuffer (janela));
    if (!tela) falha ("Erro ao gerar copia da janela");
    fadeOut (tela);

    al_destroy_sample (msc);
    for (int i = 0; i < 6; i++) al_destroy_bitmap (bmps[i]);

    return 0;
}

void setPauseMenuValues (float infoT[], ALLEGRO_FONT *f)
{
    infoT[0] = (float)(infoDisp.width - getTxtW (f, "Return to Game")) / 2;
    infoT[1] = (float)infoDisp.height / 2 - 70;
    infoT[2] = (float)infoDisp.height / 2 + 70;
}

unsigned char pauseMenuUI (ALLEGRO_BITMAP *bkg)
{
    ALLEGRO_EVENT_QUEUE *fila;
    ALLEGRO_EVENT evento;
    ALLEGRO_SAMPLE *msc;
    ALLEGRO_SAMPLE_ID idMsc;
    ALLEGRO_FONT *fonte;
    unsigned char opcao = 0, opcaoAnt;
    float infoT[3];

    fila = al_create_event_queue ();
    fonte = al_load_ttf_font("./Assets/Fonts/PixelFont.ttf", 36, 0);
    msc = al_load_sample ("./Assets/Audio/pause.ogg");
    if (!fila || !fonte || !msc) falha ("Erro ao carregar menu de pause");

    al_register_event_source (fila, al_get_keyboard_event_source());
    al_register_event_source (fila, al_get_display_event_source (janela));
    setPauseMenuValues(infoT, fonte);

    al_play_sample(msc, 0.5, 0, 1, ALLEGRO_PLAYMODE_ONCE, &idMsc);
    while (opcao != ENTER && opcao != EXIT)
    {
        al_clear_to_color (al_map_rgb (0, 0, 0));
        al_draw_scaled_bitmap (bkg, 0, 0, getBmpW (bkg), getBmpH (bkg), 0, 0, 
                               infoDisp.width, infoDisp.height, 0);
        switch (opcao)
        {
            case RETURN_TO_GAME:
                al_draw_text(fonte, al_map_rgb (204, 26, 66), infoT[0], infoT[1], 0, "Return to Game");
                al_draw_text(fonte, al_map_rgb (255, 255, 255), infoT[0], infoT[2], 0, "Return to Menu");
                break;
            case RETURN_TO_MENU:
                al_draw_text(fonte,  al_map_rgb (255, 255, 255), infoT[0], infoT[1], 0, "Return to Game");
                al_draw_text(fonte, al_map_rgb (204, 26, 66), infoT[0], infoT[2], 0, "Return to Menu");
                break;            
        }
        refresh ();

        opcaoAnt = opcao;
        al_wait_for_event (fila, &evento);
        opcao = menuSelect (&evento, opcaoAnt);
        if (opcao == FLIP_SIZE)
            opcao = opcaoAnt;
    }

    al_destroy_event_queue (fila);
    al_destroy_bitmap (bkg);
    al_destroy_sample (msc);

    return (opcao == EXIT ? opcao : opcaoAnt);
}

void setBackground (ALLEGRO_AUDIO_STREAM **msc, ALLEGRO_BITMAP **bkg, unsigned char bkgIndex)
{
    *msc = NULL; *bkg = NULL;

    switch (bkgIndex)
    {
        case DINF:
            *msc = al_load_audio_stream ("./Assets/Audio/Ryu_Theme.ogg", 4, 2048);
            break;
        case PASSARELA:
            *msc = al_load_audio_stream ("./Assets/Audio/Ken_Theme.ogg", 4, 2048);
            break;
        case CORREDOR:
            *msc = al_load_audio_stream ("./Assets/Audio/Blanka_Theme.ogg", 4, 2048);
            break;
        case SALA:
            *msc = al_load_audio_stream ("./Assets/Audio/Zangief_Theme.ogg", 4, 2048);
            break;
        default:
            break;
    }

    switch (bkgIndex)
    {
        case DINF:
            *bkg = al_load_bitmap ("./Assets/Images/Backgrounds/dinf.bmp");
            break;
        case PASSARELA:
            *bkg = al_load_bitmap ("./Assets/Images/Backgrounds/entrada.bmp");
            break;
        case CORREDOR:
            *bkg = al_load_bitmap ("./Assets/Images/Backgrounds/corredor.bmp");
            break;
        case SALA:
            *bkg = al_load_bitmap ("./Assets/Images/Backgrounds/sala.png");
            break;
        default:
            break;
    }

    if (!(*msc) || !(*bkg)) falha ("Erro ao carregar plano de fundo do jogo");
    al_set_audio_stream_playmode (*msc, ALLEGRO_PLAYMODE_LOOP);
}