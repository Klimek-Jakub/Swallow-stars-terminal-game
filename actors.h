#ifndef ACTORS_H
#define ACTORS_H
#include "structures.h"
void Init_bird(BIRD *ptak , WINDOW* main_widnow , Level*set ); //PTAK
void Init_star(STAR *gwiazda , WINDOW* main_window); //GWIAZDA
void Init_hunter(HUNTER *mysliwy, BIRD *ptak, Level *set); //HUNTER
void Init_alba( ALBAT * a);
void spawn_albatros(ALBAT * a);
void place_spawn_hunter(HUNTER * mysliwy);
void hunter_in_main(WINDOW *gameWindow, HUNTER *tablica_hunterow, Level *current_lvl, BIRD *ptak, ALBAT *a);
void gwiazd_main(int numer_tika,  STAR *tablica_gwiazd, WINDOW *gameWindow);
void a_main(ALBAT * a , int tik , WINDOW * main , BIRD * p);
#endif