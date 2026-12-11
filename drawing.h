#ifndef DRAW_H
#define DRAW_H
#include "structures.h"
void init_scr(); //inicjowanie ekran
void name_of_player_scr(BIRD * ptak) ; //tworzenie ekranu wczytywanania nzawy gracza 
void draw_bird(BIRD *ptak, WINDOW* main_window, int number); // rysowanie ptaka
void draw_star(WINDOW* main_window, STAR *gwiazda , int time); //rysowanie gwiazd
void draw_hunter(WINDOW *main_window, HUNTER *mysliwy); //ryswoanie huntera
void oknoStatystyk(WINDOW * second_window , BIRD * ptak , STAR  gwiazdy[] ,int stars  , int time_left ,Level * set ); //okno statystyk 
void draw_Alba(WINDOW * main , ALBAT * a);
void draw_Alba_with_BIRD_1(WINDOW * main , ALBAT * a);
void draw_Alba_with_BIRD_2(WINDOW * main , ALBAT * a);
int start(Level *curr_lvl, BIRD *ptak);
#endif