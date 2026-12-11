#include "drawing.h"
#include "FIZYKA.h"
#include <ncurses.h> // tak jak kazanow  w porjeckice bibltioeko do ryscowanaia 
#include <stdio.h> // glowna blibloteka c 
#include <stdlib.h> 
#include <time.h>        
#include "config_use.h"
#include "ranking.h"
//wyglad albatrosa tutaj zeby prosciej korzystac z chara a nie z define 
const char* look_without[] = {"\\o_o/","[___]","^   ^"};
const char* look_with1[] = {"\\o_o/","[\\_/]",  "^   ^"};
const char* look_with2[] = {"\\o_o/","[/-\\]", "^   ^"};
void init_scr()
{
    initscr(); // typowa funkcja dla ncurses jest to inicjowanie ekranu 
    cbreak(); // uruchamia program bez czekania na enter 
    noecho(); // powoduje to , ze wypisywane znaki z klawaitury nie wyswietlaja sie odrazu na ekranie termianala 
    curs_set(0); //wyłacza kursor

    start_color();
    init_pair(FULLHP_BIRD , COLOR_GREEN , COLOR_BLACK);
    init_pair(MIDDLEHP_BIRD , COLOR_YELLOW , COLOR_BLACK);
    init_pair(LOWHP_BIRD , COLOR_RED , COLOR_BLACK);
    init_pair(Star_colour , COLOR_YELLOW , COLOR_BLACK);
    init_pair(background_colour , COLOR_CYAN , COLOR_BLACK);
    init_pair(second_star_c , COLOR_RED , COLOR_BLACK);
    init_pair(alba_C , COLOR_CYAN , COLOR_BLACK);
    init_pair(8, COLOR_WHITE,COLOR_BLACK );
    init_pair(alba_1 , COLOR_MAGENTA , COLOR_BLACK);
    init_pair(alba_2 , COLOR_CYAN , COLOR_BLACK);
}
void name_of_player_scr(BIRD * ptak)
{
    WINDOW * start_win = newwin(GAME_HEIGHT , GAME_WIDTH , 0 , 0 );
    box(start_win , 0 , 0);
    //centrowanie napisu
    int center_y = LINES / 2;
    int center_x = COLS / 2;
    wattron(start_win, A_BOLD);
    // Wypisujemy tekst wycentrowany: (Szerokość_ekranu - Długość_tekstu) / 2
    mvwprintw(start_win, center_y - 4, center_x-11, "%s", "=== SWALLOW STARS ===");
    wattroff(start_win, A_BOLD);
    mvwprintw(start_win, center_y - 2, center_x-11, "%s", "Enter your name hero:");
    wrefresh(start_win); //ODSIEWAZEMY ZEBY ZOABCZYC TO CO JEST NAPISANE 
    echo();
    curs_set(1);
    int nazwa_y = center_y + 3;
    int nazwa_x = center_x-12;
    mvwprintw(start_win, nazwa_y, nazwa_x , "[________________]");
    mvwgetnstr(start_win, nazwa_y, nazwa_x+1, ptak->name, MAX_SIZE_OF_NAME - 1);
    noecho();
    curs_set(0); //wylaczamy kursor po wpisaniu 
    delwin(start_win); //uswamy nie potrzebne okno 
    clear(); // Czyścimy stdscr po usunięciu okna
    refresh(); // Aplikujemy wyczyszczenie
}
void draw_bird(BIRD *ptak , WINDOW* main_window , int number) //zmiana wygladu ptaka co 2 tiki 
{
    int type_of_colour_depends_on_healtf;
    if (ptak->health>60 )
    type_of_colour_depends_on_healtf=FULLHP_BIRD;
    else if (ptak->health<=60 && ptak->health>=20 )
    type_of_colour_depends_on_healtf=MIDDLEHP_BIRD;
    else
    type_of_colour_depends_on_healtf=LOWHP_BIRD;
    wattron(main_window, COLOR_PAIR(type_of_colour_depends_on_healtf));
    if(number%4==0 || number%4==1)
    {
        mvwprintw(main_window , ptak->y_c_b , ptak->x_c_b , "%s" , look1_bird); 
    }
    else  if (number%4==2 ||number%4==3)
        mvwprintw(main_window , ptak->y_c_b , ptak->x_c_b , "%s" , look2_bird);
    wattroff(main_window, COLOR_PAIR(type_of_colour_depends_on_healtf));
}
void draw_star(WINDOW* main_window , STAR *gwiazda , int time )
{
    if (gwiazda->active)
    {
        if(time % 40 < 20)
        {
            wattron(main_window, A_BOLD);
            wattron(main_window, COLOR_PAIR(second_star_c));
            mvwprintw(main_window , gwiazda->y_c_b , gwiazda->x_c_b ,"%c" , look_star);
            wattroff(main_window, COLOR_PAIR(second_star_c));
            wattroff(main_window, A_BOLD);
            
        }
        else {
             wattron(main_window, COLOR_PAIR(Star_colour));
            mvwprintw(main_window , gwiazda->y_c_b , gwiazda->x_c_b ,"%c" , look_star);
            wattroff(main_window, COLOR_PAIR(Star_colour));
        }
       
    }
    
}
void draw_hunter(WINDOW *main_window , HUNTER * mysliwy )
{

    if(mysliwy->active)
    {
        wattron(main_window, COLOR_PAIR(mysliwy->color));
        if(mysliwy->stop) wattron(main_window, A_BOLD);
        for (int i = 0 ; i < mysliwy->wysokosc ; i++)
        {
            for (int j =0 ; j < mysliwy->szerokosc ; j++)
            {
                mvwprintw(main_window , mysliwy->y_c_h+i , mysliwy->x_c_h +j , "%c" , mysliwy->apperance[i][j]);//+i i +j dlatefo , zeby sie cały czas rysowali ;
            }
        }
        mvwprintw(main_window , mysliwy->y_c_h , mysliwy->x_c_h + mysliwy->szerokosc ,"%d" , mysliwy->bounces_left );
        if (mysliwy->stop > 0) {
            wattroff(main_window, A_BOLD);
        }
        wattroff(main_window, COLOR_PAIR(mysliwy->color));
    }
}
void oknoStatystyk(WINDOW * second_window , BIRD * ptak , STAR  gwiazdy[] ,int stars  , int time_left ,Level * set )
{
    mvwprintw(second_window , 1 , 2 ,  "%s" , "CURRENT_SPEED:"); //okno aktualnej predkosci ptaka;
    mvwprintw(second_window , 1 , 16 , "%d" , ptak->speed);
    mvwprintw(second_window , 1 , 22 ,  "%s" , "STARS_COLLECTED:");
    mvwprintw(second_window , 1 , 38 , "%d" , stars); //ile gwiazd zostało zebranych
    mvwprintw(second_window , 1 , 39 ,  "%s" , "/");
    mvwprintw(second_window , 1 , 40 ,  "%d" , set->star_to_collect);
    mvwprintw(second_window , 1 , 49 , "%s" , "TIME_LEFT:"); //iile czasu zostało 
    mvwprintw(second_window , 1 , 60 , "%3d" , time_left); 
    mvwprintw(second_window , 1 , 66 , "%s" , "BIRD_LVL:"); //level ptaka
    mvwprintw(second_window , 1 , 75 , "%d" , ptak->lvl); //
    mvwprintw(second_window , 1 , 80 , "%s" , "BIRD HEALTH:"); //zycie ptaka
    mvwprintw(second_window , 1 , 93 , "%3d" , ptak->health); 
    mvwprintw(second_window , 1 , 100 , "%s" , "BIRD NAME:"); //imie gracza
    mvwprintw(second_window , 1 , 111 , "%s" , ptak->name); 
    mvwprintw(second_window , 1 , 120 , "%s" , "BIRD POINTS:"); //punkty ptkaa
    mvwprintw(second_window , 1 , 134 , "%d" , ptak->points); 

    
}
void draw_Alba(WINDOW * main , ALBAT * a)
{
    if(a->active)
    {
        wattron(main, COLOR_PAIR(alba_C));
        for (int i = 0 ; i < High_A ; i++)
        {
            mvwprintw(main , a->y_c_a+i , a->x_c_a , "%s" , look_without[i] ); //wystarczy opetla pojedyczna 
            //bo ta funckja działa tak , ze kadze isc do wiersza i naryswoac 
            //czyli idzeimy do  wierksza np 10 rysujemy 3 znaki i nasptenie +i czyli dizemy do wiersza
            //10+1 i rysujemy znowuy 3 kolejne znaki 
        }
       
    }
     wattroff(main, COLOR_PAIR(alba_C));
    
}
void draw_Alba_with_BIRD_1(WINDOW * main , ALBAT * a)
{
    if(a->active)
    {
        wattron(main, COLOR_PAIR(alba_1));
        for (int i = 0 ; i < High_A ; i++)
        {
            mvwprintw(main , a->y_c_a+i , a->x_c_a , "%s" , look_with1[i] ); 
        }
    }
    wattroff(main ,  COLOR_PAIR(alba_1));
}
void draw_Alba_with_BIRD_2(WINDOW * main , ALBAT * a)
{
    if(a->active)
    {
        wattron(main,  COLOR_PAIR(alba_2));
        for (int i = 0 ; i < High_A ; i++)
        {
            mvwprintw(main , a->y_c_a+i , a->x_c_a , "%s" , look_with2[i] ); 
        }
    }
    wattroff(main,  COLOR_PAIR(alba_2));
}
int start(Level *curr_lvl, BIRD *ptak)
{
    srand(time(NULL));
    
    init_scr();
    refresh(); //usuwanie smieci z terminala

    if (!load_level_config("config.txt", 1, curr_lvl)) {
        endwin();
        printf("BLAD\n");
        return 1;
    }

    name_of_player_scr(ptak);

    return 0;
}
