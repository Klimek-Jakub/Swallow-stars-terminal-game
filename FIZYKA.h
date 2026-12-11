#ifndef PHYSICS_H
#define PHYSICS_H
#include "structures.h"


//ruchy aktorow :
int move_BIRD (BIRD *ptak , WINDOW* main_window , int number_of_tick , STAR gwiazdy[] , int *stars_collected , HUNTER tablica_hunterow[] , Level * set , ALBAT *a , int map[x_map_H][x_map_W]);//musi byc wskaznik na stars collected bo tyllko wdy mozemy modyfikowac wartosc static int 
void moveStar (WINDOW * main_window , STAR gwiazdy[] , BIRD * ptak , int time);
int move_hunter(WINDOW * main_window , HUNTER * mysliwy , BIRD *ptak , Level * set , ALBAT * a); //zwraca czy dalej stoi czy juz sie skonczyło 
int hunter_dash(WINDOW *main_window , BIRD * ptak , HUNTER * m );
void calculate_hunter_vector(HUNTER *mysliwy, BIRD *ptak);
void check_if_dash(HUNTER * m , BIRD * p );
void change_during_level(WINDOW * m_w , Level * set , int time);
void move_ALBA_with(WINDOW * main , ALBAT * a  , BIRD * p );
void move_ALBA_without(WINDOW * main , ALBAT * a  , BIRD * p );
void h_dmg(HUNTER * mysliwy , BIRD * ptak , Level * set);
void hunter_bounces(HUNTER * mysliwy);
void bird_direction(BIRD * ptak , int move_key);
void wall_bounce_BIRD(BIRD * ptak);
void change_speed_of_BIRD(BIRD * ptak , int move_key , Level * set);
void mini_steps_bird(WINDOW * main_window , BIRD * ptak);
void no_damage_hunter(HUNTER * mysliwy , ALBAT * a , BIRD * ptak , Level* set);
void update_map_col(int map[x_map_H][x_map_W], HUNTER hunters[] , int h_count , STAR stars[] , int s_count , ALBAT * a , WINDOW * main);
int check_map(int j , int i , int map[x_map_H][x_map_W]);
int check_coll(int map[x_map_H][x_map_W] , BIRD * ptak , STAR gwiazdy[] , HUNTER t_hunterow[] , Level * set  ,WINDOW * main , int *stars_coll  , ALBAT * a);
int time(int *total_time_ticks, int *time_display, BIRD *ptak);
int levelLOADING(BIRD *ptak, Level *current_lvl, int *time_display, POINTS *p, WINDOW *gameWindow, int *total_time_ticks, int *numer_tika, HUNTER *tablica_hunterow, STAR *tablica_gwiazd);
void update_actors(int tik, STAR t_star[], WINDOW *gameW, HUNTER t_hunterow[], Level *curr_lvl, BIRD *ptak, ALBAT *a);
#endif