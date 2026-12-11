#ifndef CONFIG_H
#define CONFIG_H
#include <ncurses.h>

// WYMIARY EKRANU
#define GAME_HEIGHT (LINES - 3)
#define GAME_WIDTH COLS
#define start_y 0
#define start_x 0

//STATYSTYKI
#define y_stat 3
#define y_start_stat GAME_HEIGHT 

// STEROWANIE 
#define top 'w'
#define left 'a'
#define right 'd'
#define down 's' 
#define quit 'q'

// WYGLĄD 
#define look1_bird "\\_/"
#define look2_bird "/-\\"
#define szerokosc_ptaka 3
#define look_star '*'

// FIZYKA I CZAS 
#define frame_time 60
#define bird_speed 1
#define MAX_SPEED_BIRD 5
#define star_speed 1
#define MAX_STAR_ON_SCR 8
#define BIRD_LIVE 100
#define BIRD_START_LVL 1
#define MAX_SIZE_OF_NAME 30

// KOLORY 
#define FULLHP_BIRD 1
#define MIDDLEHP_BIRD 2
#define LOWHP_BIRD 3
#define background_colour 4
#define Star_colour 5
#define second_star_c 6
#define alba_C 7
#define alba_1 9
#define alba_2 10

// LOGIKA 
#define YES 1 
#define NO 0
#define GAME_TIK ((1000/frame_time)+1)
#define Game_time_in_sec 105
#define dzielnik_tika 10

// HUNTERZY 
#define hunters_bounces 5
#define NUMBER_OF_HUNTERS_ON_SCR 10 
#define MAX_HUNTER_TEMPLATES 5
#define S_H_TIME 2

// ALBATROS 
#define High_A 3
#define Widt_A 5
#define speed_A 1
#define safezone 12

// PUNKTY 
#define s_point 10

// MAPA 
#define x_map_H 500
#define x_map_W 300

// ID OBIEKTÓW  
#define ID_O 0      
#define ID_A 50 
#define ID_H 100   
#define ID_S 200    

#endif