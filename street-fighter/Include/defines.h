#ifndef __DEFINES__
#define __DEFINES__

#define abs(a) (a > 0 ? a : -(a))
#define getBmpH al_get_bitmap_height
#define getBmpW al_get_bitmap_width
#define getTxtW al_get_text_width

#define MAX_LIFE_BLOCKS 15
#define MAX_FRAMES 30

#define HB1_XPROP 0.05 
#define HB1_YPROP 0.04
#define HB2_XPROP 0.98
#define HB2_YPROP 0.04
#define HB_WPROP 0.00052
#define HB_HPROP 0.00092

#define LOW_DAMAGE 8
#define HIGH_DAMAGE 17

#define HITBOX 0
#define HURTBOX 1

#define RYU_SPECIAL_XOFFSET 0.04f
#define RYU_SPECIAL_YOFFSET 36
#define KEN_SPECIAL_YOFFSET 36

#define NUM_ATTACKS 3
#define MAX_ATTACK_FRAMES 4

#define INIPOSX_PLAYER1 0.165f
#define INIPOSX_PLAYER2 0.716f
#define INIPOSY_PLAYER_DINF 0.920f
#define INIPOSY_PLAYER_PASSARELA 0.920f
#define INIPOSY_PLAYER_CORREDOR 0.920f
#define INIPOSY_PLAYER_SALA 0.970f
#define MOV 0.012
#define HITOFF 0.02
#define JUMP_PROP 0.0048f
#define GRAVITY 1
#define SPEED_Y 15
#define SHADOWLEN 6

#define TAM_ATTACK_BUFFER 4
#define NUM_STATES 8
#define SPRITE_INDEX_MAX 9
#define IDLE 0
#define CROUCHING 1
#define JUMPING 2
#define PUNCHING 3 
#define KICKING 4
#define BLOCKING 5
#define RECOVERING 6
#define SPECIAL 7

#define RYU_IDEALSIZE 200.0f
#define RYU 0
#define KEN_IDEALSIZE 200.0f
#define KEN 1
#define ZANGIEF_IDEALSIZE 220.0f
#define ZANGIEF 2
#define BLANKA_IDEALSIZE 220.0f
#define BLANKA 3

#define NUM_PLAYERS 4
#define NUM_BKGS 4
#define SELECT_C1 3
#define SELECT_C2 4
#define SELECT_LOCAL 5

#define C_WPROP 0.37 
#define C_HPROP 0.33
#define C_XPROP 0.07
#define C_YPROP 0.5

#define L_WPROP 0.37 
#define L_HPROP 0.166
#define L_XPROP 0.57
#define L_YPROP 0.5

#define S1_XPROP 0.0582
#define S1_YPROP 0.47
#define S1_HPROP 0.205

#define S2_XPROP 0.0582
#define S2_YPROP 0.635
#define S2_HPROP 0.214

#define S3_XPROP 0.558
#define S3_YPROP 0.47
#define S3_HPROP 0.205

#define FONT_PROP 0.039
#define OPTIONS_MENU_FONT_PROP 0.04
#define OPTIONS_MENU_DIST_PROP 0.12

#define S_WPROP 0.12
#define S_OFFSET 0.0927

#define NORMAL_MODE_NO_BOT 0
#define NORMAL_MODE_BOT 1
#define TRAINING_MODE_NO_BOT 2
#define TRAINING_MODE_BOT 3
#define RETURN_TO_GAME 0
#define RETURN_TO_MENU 1

#define ENTER 7
#define EXIT 4
#define FLIP_SIZE 6
#define PAUSE 5

#define DINF 0
#define PASSARELA 1
#define CORREDOR 2
#define SALA 3
#define VOL_MSC 0.5f

#endif