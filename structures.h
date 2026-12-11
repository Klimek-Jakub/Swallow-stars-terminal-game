#ifndef STRUCTURES_H
#define STRUCTURES_H
#include <ncurses.h>
#include "config.h"
typedef struct {
    WINDOW* wind;
    int xw , yw ;
    int rows , cols;
    int color;
}WIN;
typedef struct {
    float x_c_b , y_c_b; //x obbecna pozycja ptaka i y obecna pozycja 
    int directory_x , directory_y; //wektory predkosci ptaka for x=1 right x=-1 left and similarty for y
    int speed ;  
    int color;
    int health; 
    int lvl; 
    char name[MAX_SIZE_OF_NAME];
    int points;
}BIRD; 
//struktura gwiazdy
typedef struct {
    int x_c_b , y_c_b; //x obbecna pozycja ptaka i y obecna pozycja 
    int directory_y_star;
    int speed; 
    int active; //odpowiedzialne za sprawdzenie czy gwiazda jest aktywna czy juz została zlapana lub zakonczyła swoj tor ruchu
    int color;
}STAR;
typedef enum {
    H_1x2,      // 0
    H_2x1,      // 1
    H_2x2,      // 2
    H_1x3,      // 3
    H_3x1,      // 4
    Numbers_of_hunters_type , //łaczna ilosc potzebna pozniej 
} HunterType;

// 2. Szablon Huntera (to co jest stale dla danego typu)
typedef struct {
    int id;             // ID szablonu z pliku (TEMPLATE_ID)
    int width, height;  // SIZE_W_H
    int bounces;        // BOUNCES
    char shape[4][5];   // SHAPE 
    float speed;        // SPEED
    int damage;         // DAMAGE czyli aimed*(-1)
    int color;          
} HUNTER_TEMPLATE;

// 3. Zaktualizowana struktura Huntera (to co lata po ekranie)
typedef struct {
    float x_c_h, y_c_h; // Pozycja (float dla ruchu)
    float dx, dy;       // Wektor ruchu
    char apperance[4][5]; //trzyma wyglad huntera 
    int szerokosc , wysokosc ;// 
    int bounces_left;   // Aktualne odbicia
    int active;         // Czy zyje
    int type;           // Jaki to typ np 0 1  2 3 4 
    float speed;
    int chance_on_respawn;
    int damage;
    int stop;
    int color;
} HUNTER;

//tutaj informacje o levelu 
typedef struct{
    //konfiguracja levela
    int level_ID ;
    int star_to_collect ;
    int time_limit ;
    int BIRD_SPEED_MIN ;
    int BIRD_SPEED_MAX ;
    int SPAWN_RATE_HUNTER ;
    int p_star ;
    int p_time ;
    int p_live;
    int seed;
    int tik_up;
    int b_up;
    int color;
    //configuracja mysliwych w lvl
    int NUM_of_hunter_template ;
    HUNTER_TEMPLATE hunter[MAX_HUNTER_TEMPLATES];

}Level;
typedef struct {
    int x_c_a , y_c_a ;
    float speed ;
    float dx;
    int active;
    int color;
    int occupied;
}ALBAT;
typedef struct{
    int multi_star;
    int multi_live;
    int multi_time;
}POINTS;
#endif