#include "actors.h"
#include "FIZYKA.h"
#include "drawing.h"
#include <stdlib.h> // do rand()
#include <math.h>   // do sqrt()
void Init_bird(BIRD *ptak , WINDOW* main_widnow, Level *set)
{
    ptak->x_c_b= (GAME_WIDTH)/2;
    ptak->y_c_b= (GAME_HEIGHT)/2;
    ptak->directory_x = 0;
    ptak->directory_y = 0; 
    ptak->speed = set->BIRD_SPEED_MIN; 
    ptak->health = BIRD_LIVE;
    ptak->lvl = BIRD_START_LVL;
    ptak->points = 0;
}
void Init_star(STAR *gwiazda , WINDOW* main_window)
{
    gwiazda->x_c_b = (rand() % (GAME_WIDTH - 2)) + 1; 
    gwiazda->y_c_b=1; 
    gwiazda->directory_y_star = 1; 
    gwiazda->active = 1; 
    gwiazda->speed = star_speed;
}
void Init_hunter(HUNTER * mysliwy , BIRD * ptak , Level * set)
{
    if (set->NUM_of_hunter_template == 0) return; //zabezpiecznie przed zle zczytanym plkkiem 
    int template_id_hunter = rand() % set->NUM_of_hunter_template;  //losujemu huntera na dany lvl
    HUNTER_TEMPLATE *set_hunter = &set->hunter[template_id_hunter]; //zawsze sie bede zwiracał do hunter[id] wiec taki lokalny zapis jest wygodniejszy 
    //inicjujemy huntera 
    mysliwy->active = 1;
    mysliwy->type = set_hunter->id;
    mysliwy->speed=set_hunter->speed;
    mysliwy->bounces_left = set_hunter->bounces;
    mysliwy->szerokosc = set_hunter->width;
    mysliwy->wysokosc = set_hunter->height;
    mysliwy->damage = set_hunter->damage;
    //teraz globalna dla lvl szansa na spawn
    mysliwy->chance_on_respawn = set->SPAWN_RATE_HUNTER;
    mysliwy->color = set_hunter->color;

    //wyczyszcznie tablicy zeby nie zawierała zadznych smieci
    for(int i=0; i<3; i++) {
        for(int j=0; j<4; j++) {
            mysliwy->apperance[i][j] = ' '; 
        }
    }
    //namalowanie na poczatkowej pozcyji huntera.
    for (int i = 0 ; i < mysliwy->wysokosc ; i++) 
    {
        for (int j = 0; j < mysliwy->szerokosc ; j++) {
             mysliwy->apperance[i][j] = set_hunter->shape[i][j];
        }
    }

    place_spawn_hunter(mysliwy);

    //  Obliczanie wektora ruchu
    calculate_hunter_vector(mysliwy , ptak );
}
void Init_alba(ALBAT * a)
{
    a->x_c_a = 1; 
    int max_y = GAME_HEIGHT - High_A - 2 -safezone;
    a->y_c_a =(rand()%max_y+1); 
    a->active=YES;
    a->color=alba_C;
    a->dx=1;
    a->speed=speed_A;
    a->occupied=NO;
    
}
void spawn_albatros(ALBAT * a)
{
    if(a->active==NO)
    {
        Init_alba(a);
    }
}
void place_spawn_hunter(HUNTER * mysliwy)
{
        int spawn_point = rand()%4; 

    if (spawn_point==0) // GORA
    {
        mysliwy->x_c_h = (rand() % (GAME_WIDTH - mysliwy->szerokosc-2)+1); 
        mysliwy->y_c_h = 1.0; 
    }
    else if (spawn_point==1) // DOL
    {
        mysliwy->x_c_h = (rand() % (GAME_WIDTH - mysliwy->szerokosc-2)+1); 
        mysliwy->y_c_h = GAME_HEIGHT - 1 - mysliwy->szerokosc; 
    }
    else if (spawn_point==2) // LEWO
    {
        mysliwy->x_c_h = 1; 
        mysliwy->y_c_h =(rand()%(GAME_HEIGHT - mysliwy->wysokosc -2)+1); 
    }
    else if (spawn_point==3) // PRAWO
    {
        mysliwy->x_c_h = GAME_WIDTH-mysliwy->szerokosc-1; 
        mysliwy->y_c_h = (rand()%(GAME_HEIGHT - mysliwy->wysokosc -2)+1);
    }
}
void hunter_in_main(WINDOW *gameWindow, HUNTER *tablica_hunterow, Level *current_lvl, BIRD *ptak, ALBAT *a)
{
    for (int i = 0; i < NUMBER_OF_HUNTERS_ON_SCR; i++) {
        if (tablica_hunterow[i].active == 0) {
            // Szansa 5% w każdej klatce, że myśliwy się pojawi
            if ((rand() % 500) < current_lvl->SPAWN_RATE_HUNTER) //narazie tutaj jest 2 ale jak mi sie przypomi to bedzie  zalezne od
            { 
                Init_hunter(&tablica_hunterow[i], ptak, current_lvl);
            }
        }
    }
    for (int i = 0 ; i < NUMBER_OF_HUNTERS_ON_SCR ; i++)
        {
            if(tablica_hunterow[i].active)
            {
                //rusz go 
                move_hunter(gameWindow , &tablica_hunterow[i], ptak , current_lvl , a);

                // narysuj go 
                if (tablica_hunterow[i].active)
                    draw_hunter(gameWindow , &tablica_hunterow[i]);
            }
        }
}
void gwiazd_main(int numer_tika,  STAR *tablica_gwiazd, WINDOW *gameWindow)
{
    //łapanie i ruch gwiazd 
    if (numer_tika%dzielnik_tika==0)
    {
        for (int i = 0 ; i < MAX_STAR_ON_SCR ; i++)
        {
            //inicjujemy nowa gwaizde gdy jakas traci aktywnosc 
            if(tablica_gwiazd[i].active==0)
            {
                Init_star(&tablica_gwiazd[i] , gameWindow);  //inicjujemy wszystkie MAX_STAR_ON)SCR ilosc gwiazd nadajemy pozycje itp
             break; //przerywa funkcje odtazu jak napotka jakies pole w tablicy z dezatywacja 
            }    
        }
        
    }
}
void a_main(ALBAT * a , int tik , WINDOW * main , BIRD * p) 
{
    if(a->active)
        {
            if(!a->occupied)
            {
                move_ALBA_without(main , a , p);
                draw_Alba(main , a);
                
            }
            else 
            {
                
                move_ALBA_with(main , a , p);
                if(tik%4 < 2)
                {
                    draw_Alba_with_BIRD_1(main , a);
                }
                else 
                {
                    draw_Alba_with_BIRD_2(main , a);
                }
            }
        }
}