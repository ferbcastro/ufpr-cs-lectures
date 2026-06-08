#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/bitmap.h>
#include <allegro5/blender.h>
#include <allegro5/display.h>
#include <allegro5/drawing.h>
#include <allegro5/events.h>
#include <allegro5/keyboard.h>
#include <allegro5/keycodes.h>
#include <allegro5/allegro5.h>
#include <allegro5/timer.h>
#include "../Include/player.h"
#include "../Include/control.h"
#include "../Include/globals.h"
#include "../Include/menu.h"
#include "../Include/attack.h"
#include "../Include/aux.h"
#include "../Include/bot.h"

#define NUM_ROUNDS 3
#define DRAW 8

static inline void refresh () {al_flip_display ();}

gameOptions *op;

unsigned char setPlayersAndBkg (player *p1, player *p2)
{
    unsigned char opcaoEscolhida;

    opcaoEscolhida = playerAndBkgMenuUI ();
    if (opcaoEscolhida == EXIT) return EXIT;

    createPlayer (p1, 1);
    createPlayer (p2, 2);

    return 0;
}

void checkPressedKeys (ALLEGRO_KEYBOARD_STATE *infoKbd)
{
    al_get_keyboard_state (infoKbd);
    while (al_key_down (infoKbd, ALLEGRO_KEY_A) || al_key_down (infoKbd, ALLEGRO_KEY_W) || 
           al_key_down (infoKbd, ALLEGRO_KEY_S) || al_key_down (infoKbd, ALLEGRO_KEY_D) ||
           al_key_down (infoKbd, ALLEGRO_KEY_J) || al_key_down (infoKbd, ALLEGRO_KEY_I) || 
           al_key_down (infoKbd, ALLEGRO_KEY_K) || al_key_down (infoKbd, ALLEGRO_KEY_L) ||
           al_key_down (infoKbd, ALLEGRO_KEY_F)) al_get_keyboard_state (infoKbd);
}

void queueOn (ALLEGRO_EVENT_QUEUE *fila, ALLEGRO_TIMER *timer)
{
    al_register_event_source (fila, al_get_keyboard_event_source());
    al_register_event_source (fila, al_get_display_event_source (janela));
    al_register_event_source (fila, al_get_timer_event_source (timer));
}

void queueOff (ALLEGRO_EVENT_QUEUE *fila, ALLEGRO_TIMER *timer)
{
    al_unregister_event_source (fila, al_get_keyboard_event_source());
    al_unregister_event_source (fila, al_get_display_event_source (janela));
    al_unregister_event_source (fila, al_get_timer_event_source (timer));
}

unsigned char setGameOptions ()
{
    unsigned char opcaoEscolhida;

    opcaoEscolhida = menuUI ();
    while (opcaoEscolhida != 0 && opcaoEscolhida != EXIT)
    {
        /* Opcao escolhida foi 'Option Mode' */
        opcaoEscolhida = optionsMenuUI ();
        if (opcaoEscolhida == EXIT) break;
        opcaoEscolhida = menuUI ();
    }

    return opcaoEscolhida;
}

void blinkTextOnScreen (ALLEGRO_FONT *f, char *texto)
{
    int yT, xT;

    xT = (infoDisp.width - al_get_text_width (f, texto)) / 2;
    yT = ((9 * infoDisp.height) / 20);
    for (int i = 3; i != 0; i--)
    {
        al_draw_text (f, al_map_rgb (0, 0, 200), xT, yT, 0, texto);
        refresh ();
        al_rest (0.2);

        al_clear_to_color (al_map_rgb (0, 0, 0));
        refresh ();
        al_rest (0.17);
    }
}

void drawPlayer (player *p)
{
    al_draw_tinted_scaled_rotated_bitmap_region (p->spInf.sprites, p->spInf.x, p->spInf.y, 
                                                 p->width, p->height, al_map_rgba_f (1, 1, 1, 1), 
                                                 0, 0, p->posX, p->posY, infoDisp.height / p->idealsize, 
                                                 infoDisp.height / p->idealsize, 0, p->orientation); 
}

int main ()
{
    ALLEGRO_TIMER* timer;
    ALLEGRO_EVENT evento;
    ALLEGRO_BITMAP *backgroundImg, *bar, *tela;
    ALLEGRO_AUDIO_STREAM *backgroundMsc;
    ALLEGRO_FONT *fonte;
    ALLEGRO_KEYBOARD_STATE infoKbd;
    ALLEGRO_EVENT_QUEUE *filaEventos;
    player *jogador1, *jogador2;
    decisionTree *arv;
    int hB, wB, rounds, frames, framesUntilDecision = 0;
    unsigned char imovel, auxFlag, opcaoEscolhida = 0;
    char rText[][8] = {"Round 1", "Round 2", "Round 3"};
    char cText[][14] = {"Ryu +1", "Ken +1", "Zangief +1", "Blanka +1", "Ryu Wins!",
                        "Ken Wins!", "Blanka Wins!", "Zangief Wins!", "Draw"};

    /* Inicializa biblioteca */
    if (!al_init ()) 
        falha ("Erro ao iniciar Allegro");
    /* Inicializacoes para uso de Imagens */
    if (!al_init_image_addon () || !al_init_primitives_addon ()) 
        falha ("Erro ao iniciar addon de imagem");
    /* Inicializacoes para uso de Audio */
    if (!al_install_audio() || !al_init_acodec_addon() || !al_reserve_samples(1))
        falha ("Erro ao iniciar addon de audio");
    /* Inicializacoes para uso de Teclado */
    if (!al_install_keyboard ())
        falha ("Erro ao iniciar addon de teclado");
    /* Inicializacoes para uso de Texto */
    if (!al_init_font_addon() || !al_init_ttf_addon())
        falha ("Erro ao iniciar addon de texto");

    /* Inicializacao dos players e barra de vida */
    jogador1 = (player*)malloc (sizeof (player));
    jogador2 = (player*)malloc (sizeof (player));
    bar = al_load_bitmap ("./Assets/Images/healthBar.bmp");
    if (!jogador1 || !jogador2 || !bar) 
        falha ("Erro ao criar players");
    /* Inicializacao das opcoes de jogo */ 
    op = (gameOptions*)malloc (sizeof (gameOptions));
    if (!op) falha ("Erro ao criar estrutura de dados do jogo");
    /* Alocao da arvore de decisao para o bot */
    arv = (decisionTree*)malloc (sizeof (decisionTree));
    if (!arv) falha ("Erro ao alocar arvore de decisao");
    fillDecisionTree (arv);

    /* Reconhecimento do tamanho da tela sendo usada */ 
    al_set_new_display_flags (ALLEGRO_WINDOWED);
    al_get_display_mode (0, &infoDisp);
    fullscreenW = infoDisp.width; 
    fullscreenH = infoDisp.height;
    infoDisp.width /= 2;
    infoDisp.height /= 2;
    
    janela = al_create_display (infoDisp.width, infoDisp.height);
    if (!janela) falha ("Falha ao criar janela");
    filaEventos = al_create_event_queue ();
    if (!filaEventos) falha ("Falha ao criar fila de eventos");
    timer = al_create_timer (1.0 / 30.0);
    if (!timer) falha ("Falha ao criar timer");
    fonte = al_load_ttf_font("./Assets/Fonts/PixelFont.ttf", 0.07 * infoDisp.height, 0);
    if (!fonte) falha ("Falha ao baixar fonte");

    al_set_window_title (janela, "Street Fighter: BCC");

    initGameOptions ();
    while (opcaoEscolhida != EXIT)
    {
        opcaoEscolhida = setGameOptions ();
        if (opcaoEscolhida == EXIT) continue;
        opcaoEscolhida = setPlayersAndBkg (jogador1, jogador2);
        if (opcaoEscolhida == EXIT) continue;
        setBackground (&backgroundMsc, &backgroundImg, op->background);
        wB = al_get_bitmap_width (backgroundImg);
        hB = al_get_bitmap_height (backgroundImg);

        rounds = 0;
        while (((op->mode == NORMAL_MODE_BOT || op->mode == NORMAL_MODE_NO_BOT) && rounds < NUM_ROUNDS) || 
               (op->mode == TRAINING_MODE_BOT || op->mode == TRAINING_MODE_NO_BOT)) {
            al_rest (0.05);

            al_clear_to_color(al_map_rgb (0, 0, 0));
            if (op->mode == NORMAL_MODE_BOT || op->mode == NORMAL_MODE_NO_BOT)
                blinkTextOnScreen(fonte, rText[rounds]);
            else
                al_rest (1);

            al_seek_audio_stream_secs (backgroundMsc, 0);
            al_set_audio_stream_gain (backgroundMsc, 0.5);
            al_attach_audio_stream_to_mixer (backgroundMsc, al_get_default_mixer());

            queueOn (filaEventos, timer);
            al_start_timer (timer);

            checkPressedKeys (&infoKbd);
            al_flush_event_queue (filaEventos);

            frames = 0;
            while (alive (jogador1) && alive (jogador2))
            {
                al_wait_for_event (filaEventos, &evento);
                auxFlag = 0;

                switch (evento.type)
                {
                    case ALLEGRO_EVENT_DISPLAY_CLOSE:
                        opcaoEscolhida = EXIT;
                        break;
                    case ALLEGRO_EVENT_TIMER:
                        if (op->mode == NORMAL_MODE_BOT || op->mode == TRAINING_MODE_BOT)
                        {
                            if (frames >= framesUntilDecision)
                            {
                                framesUntilDecision = operateBot (jogador1, jogador2, arv);
                                frames = 0;
                            }

                            ++frames;
                        }

                        imovel = freezePlayers (jogador1, jogador2);
                        changePosition (jogador1, op->idPlayer1, imovel);
                        changePosition (jogador2, op->idPlayer2, imovel);
                        changeSprite (jogador1, op->idPlayer1);
                        changeSprite (jogador2, op->idPlayer2);
                        checkDamage (jogador1, jogador2);
                        updateFrame (jogador1);
                        updateFrame (jogador2);
                        
                        checkPositions (jogador1, jogador2);
                        
                        al_clear_to_color (al_map_rgb (0, 0, 0));
                        al_draw_scaled_bitmap (backgroundImg, 0, 0, wB, hB, 0, 0, infoDisp.width, infoDisp.height, 0);
                        drawHealthBars (bar, jogador1, jogador2);
                        drawPlayer (jogador1);
                        drawPlayer (jogador2);
                        refresh ();
                        
                        break;
                    case ALLEGRO_EVENT_KEY_DOWN:
                        if (evento.keyboard.keycode == ALLEGRO_KEY_CAPSLOCK)
                        {
                            al_get_keyboard_state (&infoKbd);
                            if (al_key_down (&infoKbd, ALLEGRO_KEY_A))
                                controlLeft (&jogador1->controle);
                        }

                        if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
                        {
                            al_set_audio_stream_playing (backgroundMsc, 0);
                            queueOff (filaEventos, timer);
                            al_stop_timer (timer);

                            opcaoEscolhida = pauseMenuUI (al_clone_bitmap (al_get_backbuffer (janela)));
                            if (opcaoEscolhida == RETURN_TO_GAME)
                            {
                                al_set_audio_stream_playing (backgroundMsc, 1);
                                queueOn (filaEventos, timer);
                                al_start_timer (timer);
                            }
                                
                            break;
                        }

                        if ((evento.keyboard.keycode == ALLEGRO_KEY_MINUS && infoDisp.width == fullscreenW) ||
                            (evento.keyboard.keycode == ALLEGRO_KEY_EQUALS && infoDisp.width != fullscreenW)) {
                            resizeDisplay (jogador1, jogador2);
                        }

                            if (evento.keyboard.keycode == ALLEGRO_KEY_F) {controlPunch (&jogador1->controle); auxFlag = 1;}
                            if (evento.keyboard.keycode == ALLEGRO_KEY_T) {controlKick (&jogador1->controle); auxFlag = 1;}
                        if (op->mode == NORMAL_MODE_NO_BOT || op->mode == TRAINING_MODE_NO_BOT)
                        {
                            if (evento.keyboard.keycode == ALLEGRO_KEY_PAD_4) {controlPunch (&jogador2->controle); auxFlag = 2;}
                            if (evento.keyboard.keycode == ALLEGRO_KEY_PAD_8) {controlKick (&jogador2->controle); auxFlag = 2;}
                        }

                        if (auxFlag == 1 && jogador1->state == IDLE)
                            registerKeyToBuffer (jogador1, evento.keyboard.keycode);
                        else if (auxFlag == 2 && jogador2->state == IDLE)
                            registerKeyToBuffer (jogador2, evento.keyboard.keycode);

                        checkAttack (jogador1, 1);
                        checkAttack (jogador2, 2);
                        jogador1->controle.chute = jogador1->controle.soco = 0;
                        jogador2->controle.chute = jogador2->controle.soco = 0;
                        /* fall through */
                    case ALLEGRO_EVENT_KEY_UP:
                        if (evento.keyboard.keycode == ALLEGRO_KEY_A) controlLeft (&jogador1->controle);
                        if (evento.keyboard.keycode == ALLEGRO_KEY_W) controlUp (&jogador1->controle);
                        if (evento.keyboard.keycode == ALLEGRO_KEY_S) controlDown (&jogador1->controle);
                        if (evento.keyboard.keycode == ALLEGRO_KEY_D) controlRight (&jogador1->controle);

                        if (op->mode == NORMAL_MODE_NO_BOT || op->mode == TRAINING_MODE_NO_BOT)
                        {
                            if (evento.keyboard.keycode == ALLEGRO_KEY_I) controlUp (&jogador2->controle);
                            if (evento.keyboard.keycode == ALLEGRO_KEY_J) controlLeft (&jogador2->controle);
                            if (evento.keyboard.keycode == ALLEGRO_KEY_K) controlDown (&jogador2->controle);
                            if (evento.keyboard.keycode == ALLEGRO_KEY_L) controlRight (&jogador2->controle); 
                        }
                        break;
                    default:
                        break; 
                }

                if (opcaoEscolhida == EXIT || opcaoEscolhida == RETURN_TO_MENU) break;
            }

            queueOff (filaEventos, timer);
            al_stop_timer (timer);

            al_rest (0.1);
            tela = al_clone_bitmap (al_get_backbuffer (janela));
            if (!tela) falha ("Erro ao gerar copia da janela atual");
            fadeOut (tela);
            al_rest (0.1);

            if (opcaoEscolhida == EXIT || opcaoEscolhida == RETURN_TO_MENU) break;

            al_clear_to_color (al_map_rgb (0, 0, 0));
            if (jogador1->life > jogador2->life)
            {
                blinkTextOnScreen(fonte, cText[op->idPlayer1]);
                ++jogador1->victories;
            } 
            else if (jogador2->life > jogador1->life)
            {
                blinkTextOnScreen(fonte, cText[op->idPlayer2]);
                ++jogador2->victories;
            }
            
            resetPlayers (jogador1, jogador2);
            fadeMusic (backgroundMsc);
            al_rest (0.5);

            ++rounds;
        }

        if (opcaoEscolhida != EXIT && opcaoEscolhida != RETURN_TO_MENU)
        {
            al_clear_to_color (al_map_rgb (0, 0, 0));
            if (op->mode == NORMAL_MODE_BOT || op->mode == NORMAL_MODE_NO_BOT)
            {
                if (jogador1->victories > jogador2->victories)
                    blinkTextOnScreen (fonte, cText[op->idPlayer1 + 4]);
                else if (jogador2->victories > jogador1->victories)
                    blinkTextOnScreen (fonte, cText[op->idPlayer2 + 4]);
                else
                    blinkTextOnScreen (fonte, cText[DRAW]);
            }
            al_rest (0.5);
        }

        destroyPlayer (jogador1);
        destroyPlayer (jogador2);
        al_destroy_bitmap (backgroundImg);
        al_destroy_audio_stream (backgroundMsc);
    }

    free (jogador1);
    free (jogador2);
    free (arv);
    free (op);

    /* Free da memoria alocada pela biblioteca */
    al_uninstall_audio ();
    al_uninstall_keyboard ();
    al_destroy_event_queue (filaEventos);   
    al_destroy_display (janela);
    al_destroy_timer (timer);
    al_destroy_bitmap (bar);

    return 0;
}