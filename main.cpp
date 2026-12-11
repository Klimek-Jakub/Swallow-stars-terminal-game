#include <ncurses.h> // tak jak kazanow  w porjeckice bibltioeko do ryscowanaia 
#include <stdio.h> // glowna blibloteka c 
#include <stdlib.h> //biblioteka ktora dodaje rand
#include <time.h> //bibliotea do operdaji czasowych 
#include <unistd.h> // biblioteka uzywana w systemach operacyjnych ktora odpowaiada za komende usleep 
#include <math.h> // biblioteka uzywana do sQrt pierwiastka do huntera 
#include "config.h"
#include "structures.h"
#include "actors.h"
#include "FIZYKA.h"
#include "drawing.h"
#include "config_use.h"
#include "points.h"
#include "ranking.h"
void game_loop(BIRD *ptak, Level *curr_lvl, int *t_dis, POINTS *p, WINDOW *gameW, int *totalTicks, HUNTER t_hunterow[], STAR t_star[], ALBAT *a, int map[x_map_H][x_map_W], WINDOW *statsW)
{
    while (true)
    {
        static int s_coll= 0 ; 
        static int tik= 0 ; //tak jak uczono na zajeciach static int jest incjowany na 0 a potem zostaiwa swoja wartosc.
        tik++;
        //wczytywanie aktualnego levelu 
        if (levelLOADING(ptak, curr_lvl, t_dis, p, gameW, totalTicks, &tik, t_hunterow, t_star) == 1)
        {
            break;
        }
        update_actors(tik, t_star, gameW, t_hunterow, curr_lvl, ptak, a);
        //operacje na czasie ktory został do konca petli 
       if(time(totalTicks , t_dis , ptak)==1)
       {
            break;
       }
       update_map_col(map, t_hunterow, NUMBER_OF_HUNTERS_ON_SCR, t_star, MAX_STAR_ON_SCR, a , gameW);
        if (!a->active || (a->active && !a->occupied)) 
        {
            if (move_BIRD(ptak, gameW, tik, t_star, &s_coll, t_hunterow, curr_lvl, a, map) == quit) 
            break;
        }
        oknoStatystyk(statsW , ptak , t_star , s_coll , *t_dis , curr_lvl); 
        
        change_during_level(gameW , curr_lvl, tik);
        if (ptak->health <= 0) { 
            break; 
        }
        box(gameW, 0 , 0 ); //rysowanie boxa
        box(statsW, 0 , 0 ); //rysowanie boxa
        wrefresh(gameW);// odswierzanie aktualnego ekranu 
        wrefresh(statsW);//odswierzanie aktualnego staniu okna statystk
        usleep(frame_time * 1000);  //uzwam daletego poniewaz petal wykonuje sie setki razy na sekunde i nie da sie kontreolowa szybkosci ptaka 

    }
}
int main()
{
    POINTS p;
    //ustawienie levela wg configu 
    int map[x_map_H][x_map_W];
    Level curr_lvl;
    BIRD ptak;
    HUNTER t_hunterow[NUMBER_OF_HUNTERS_ON_SCR]={};
    STAR t_star[MAX_STAR_ON_SCR]={}; //incjuje tablice gwaizd , zeby respic wiecej niz jedna gwiazde na niebie 
    ALBAT a={0};
    t_star->active=0; // ustawiamy na poczatku gwaizdy jako nie aktywne zeby potem je zaaktywac w inicjacji
    if (start(&curr_lvl , &ptak) != 0) return 1;
    WINDOW * gameW = newwin(GAME_HEIGHT ,  GAME_WIDTH, start_y , start_x) ;
    WINDOW * statsW = newwin(y_stat , GAME_WIDTH , y_start_stat , start_x);
    wbkgd(gameW, COLOR_PAIR(8));
    nodelay(gameW, TRUE); // typ , ktora nie blokuje zmiany klatek 
    box(gameW, 0 , 0 ); //rysowanie boxa
    box(statsW , 0 , 0);//rysownaie boxa statystyk
    Init_bird(&ptak , gameW ,&curr_lvl);
    Init_points(&p , &curr_lvl);
    int t_dis = curr_lvl.time_limit;
    int totalTicks = curr_lvl.time_limit * GAME_TIK; 
        //najwazniejsza fukcja głowa ptela gry 
    game_loop(&ptak, &curr_lvl, &t_dis, &p, gameW, &totalTicks, t_hunterow, t_star, &a, map, statsW);


    box(gameW, 0 , 0 ); //rysowanie boxa
    box(statsW, 0 , 0 ); //rysowanie boxa
    wrefresh(gameW);
    wrefresh(statsW);
    game_over(gameW , ptak.name , ptak.points);
    //refresh(); //odsiewrza ekran i umozliwia płyne zmienie sie klatek animacji oraz wyswietla zmiany 
   // wgetch(gameW); //czeka az uzytkownik poda nacisnie jakis przycisk i po nacisnieciu odrazu przechodzi dalej przey czym czyta jakis znak rowniez
    //refresh();
    delwin(gameW);
    delwin(statsW);
    endwin(); 
    return 0;
    
}