#include "FIZYKA.h"
#include "drawing.h"
#include "points.h"
#include "config_use.h"
#include "actors.h"
#include <ncurses.h> // tak jak kazanow  w porjeckice bibltioeko do ryscowanaia 
#include <stdio.h> // glowna blibloteka c 
#include <stdlib.h> 
#include <math.h>
int move_BIRD (BIRD *ptak , WINDOW* main, int tick , STAR gwiazdy[] , int *stars_coll , HUNTER t_hunterow[], Level * set , ALBAT *a , int map[x_map_H][x_map_W])//musi byc wskaznik na stars collected bo tyllko wdy mozemy modyfikowac wartosc static int 
{
    mvwprintw(main , ptak->y_c_b , ptak->x_c_b, "   ");//usuwanie w celu nadania nowej pozycji 
    int m_key = wgetch(main);
    //spawn albatrosa
    if(m_key=='r')
    {
        spawn_albatros(a);
    }
    //ustawiamy kierunek w ktorym porsza sie ptaszek 
    bird_direction(ptak , m_key);
    change_speed_of_BIRD(ptak , m_key , set);
    int c_speed = ptak->speed;
    for (int i = 0 ; i < c_speed ; i++) //sprawdzamy kazda pozycje ptaka nawet przy predkosci 5 , zeby pozbyc sie baga z nie załapana gwaizda 
    {
        mini_steps_bird(main, ptak);
        int col = check_coll(map, ptak, gwiazdy, t_hunterow, set, main, stars_coll , a) ;
        if(col == 1)
        {
           
            ptak->x_c_b -= ptak->directory_x;
            ptak->y_c_b -= ptak->directory_y;
            break; 
        }
        else if(col == 2) 
        {
            return m_key; 
        }
        if(*stars_coll>=set->star_to_collect)
        {
            *stars_coll=0;
            ptak->lvl++;
        }
       
                    
    }
    //zmiana kierunku ruchu ptaka po napotkaniu sciany. zmiany koordynatow sa wykonwaywane wzgledem okna gameWidnow
    //stale dla boxa
    wall_bounce_BIRD(ptak);
    draw_bird(ptak , main , tick);
    return m_key;


}
void moveStar (WINDOW * main_window , STAR gwiazdy[] , BIRD * ptak  ,int time)
{
    for (int i = 0 ; i < MAX_STAR_ON_SCR ; i++)
    {
        if (gwiazdy[i].active)
        {
             
                mvwprintw(main_window , gwiazdy[i].y_c_b , gwiazdy[i].x_c_b , " "); //usuwamy gwaizde ze starj pozycji 
                gwiazdy[i].y_c_b+=gwiazdy[i].directory_y_star * gwiazdy[i].speed; // zmieniamy pozdycje gwiady o 1 
                if(gwiazdy[i].y_c_b == GAME_HEIGHT-1)//sprawdzamy stan giwazdy 
                {
                    gwiazdy[i].active=0; // jesli napotka przeszkode lub zostanie złapana na 0 
                }
                else 
                draw_star(main_window , &gwiazdy[i] , time);  //w przeciwnym razie jak nie zostanie złapana rysujemy.     
        }
       
    }
    
}
int move_hunter(WINDOW * main_window , HUNTER * m , BIRD *ptak , Level * set, ALBAT *a )
{
    
    if(hunter_dash(main_window , ptak , m)==1) return 0;
    if (m->active)
    {
        for (int i = 0 ; i < m->wysokosc ; i++)
        {
            for (int j = 0 ; j < m->szerokosc ; j++)
            {
                mvwprintw(main_window , (int)m->y_c_h+i , (int)m->x_c_h+j , "%c" , ' ');
                
            }
            
        }
         mvwprintw(main_window , m->y_c_h , m->x_c_h + m->szerokosc ,"%s" ,"    ");
        //zabezpiecznie przed przelatywaniem ptaka przez hunterow tak samo jak dla gwaizdy w zaleznosci od speeda 
        int current_hunter_speed = m->speed;
        //rozbicie kroku huntera na male kroczki 
        float mini_step_X = m->dx/ current_hunter_speed;
        float mini_step_Y = m->dy/ current_hunter_speed;
        for (int i = 0 ; i < current_hunter_speed ; i++)
        {
             m->x_c_h+=mini_step_X;
             m->y_c_h+=mini_step_Y;
        }
        //odbicia od sciany 
        hunter_bounces(m);
        check_if_dash(m, ptak);
    }
    else 
    {
        for(int i=0; i<m->wysokosc; i++) 
        {
            for(int j=0; j<m->szerokosc; j++)
            {
                mvwprintw(main_window, (int)m->y_c_h + i, (int)m->x_c_h + j, "%c" , ' '); // musimy rzutowa na inta bo dunkcja mvwprintw musi dostac inta a nie float
            }
        }
         mvwprintw(main_window , m->y_c_h , m->x_c_h + m->szerokosc ,"%c" ,' ');
    }
    return 0 ;
}
int hunter_dash(WINDOW *main_window , BIRD * ptak , HUNTER * m ) 
{
    if(m->stop>0)
    {
        m->stop--;
        for (int i = 0 ; i < m->wysokosc ; i++)
        {
            for (int j = 0 ; j < m->szerokosc ; j++)
            {
                mvwprintw(main_window , m->y_c_h+i, m->x_c_h +j, "%c" , m->apperance[i][j]);
            }
        }
        
        if(m->stop==0)
        {
             m->speed+=3;
            calculate_hunter_vector(m , ptak);
        }
        return 1 ; 
    }
    return 0;
}
void calculate_hunter_vector(HUNTER *mysliwy, BIRD *ptak)
{
    float diff_x = ptak->x_c_b - mysliwy->x_c_h;
    float diff_y = ptak->y_c_b - mysliwy->y_c_h;
    float distance_b_h = sqrt((diff_x*diff_x)+(diff_y*diff_y));
    //teraz metoda trojkatow podobnym zmiejszamy dlugosc wektora tak , aby nue był wieszky od 1
    mysliwy->dx = (diff_x / distance_b_h) * mysliwy->speed;
    mysliwy->dy = (diff_y / distance_b_h) * mysliwy->speed;
}
void check_if_dash(HUNTER * m , BIRD * p )
{
    if (m->stop == 0 && abs(m->y_c_h - p->y_c_b) < 2.0 && (rand() % 100 < 5)) //sprawdzmy czy hunter ma stop 0 czy jest na pozcyji 
    //ptaka i dodajemy procent szans na dasha 
    {
        
        m->stop = (S_H_TIME * 1000) / frame_time; 
        m->bounces_left=1;
    }
}
void change_during_level(WINDOW * m_w , Level * set , int time)
{
    if(time>0 && time%set->tik_up==0) //znalzałem !!! bo 0 %700 to dalej 0 
    {
        set->SPAWN_RATE_HUNTER+=set->b_up; //tutaj z zadania 8 dodaje liczbe hunterow hunter counts 
        for(int i = 0; i < set->NUM_of_hunter_template; i++)
        {
            set->hunter[i].bounces += 1; // tutaj dodaje zgoneie z zad 8 odicie 
        }
    }
}
void move_ALBA_with(WINDOW * main , ALBAT * a  , BIRD * p )
{
   for(int i = 0; i < 3; i++)
    {
        mvwprintw(main, a->y_c_a + i, a->x_c_a, "     ");
    
    }
    a->x_c_a+=a->dx*a->speed;
    //aktualizajca ruchu ptaka +1 bo siedzi w srodku 
    p->x_c_b = (int)a->x_c_a + 1;
    p->y_c_b = (int)a->y_c_a + 1;
    if(wgetch(main)=='e')
    {
        a->occupied=NO;
        p->x_c_b -= safezone;    
    }
    if(a->x_c_a>COLS-4)
    {
        a->occupied=NO;
        a->active=NO;

    }

   
}
void move_ALBA_without(WINDOW * main , ALBAT * a  , BIRD * p )
{
    for(int i = 0; i < 3; i++)
    {
        mvwprintw(main, a->y_c_a + i, a->x_c_a, "     ");
    
    }
    a->x_c_a+=a->dx*a->speed;
    if(a->x_c_a>COLS-4)
    {
        a->occupied=NO;
        a->active=NO;

    }
}
void h_dmg(HUNTER * mysliwy , BIRD * ptak , Level * set)
{
    int dmg = set->hunter[mysliwy->type].damage;
    if (mysliwy->type==0) ptak->health -=  dmg;
    else if (mysliwy->type==1) ptak->health -=dmg;
    else if (mysliwy->type==2) ptak->health -=dmg;
    else if (mysliwy->type==3) ptak->health -=dmg;
    else if (mysliwy->type==4) ptak->health -=dmg;
    else if (mysliwy->type==5) ptak->health -=dmg;
    mysliwy->active = 0;
}
void hunter_bounces(HUNTER * mysliwy)
{
    //odbicia od sciany 
        if (mysliwy->x_c_h <= 1 || mysliwy->x_c_h >= GAME_WIDTH - 1 - mysliwy->szerokosc) {
            mysliwy->dx = (-1)*mysliwy->dx;  
            mysliwy->bounces_left--;    
        }
        
        if (mysliwy->y_c_h <= 1 || mysliwy->y_c_h >= GAME_HEIGHT - 1 - mysliwy->wysokosc) {
            mysliwy->dy = (-1)*mysliwy->dy; 
            mysliwy->bounces_left--;    
        }
        if(mysliwy->bounces_left<=0)
        {
            mysliwy->active=0;
        }
}
void bird_direction(BIRD * ptak , int move_key)
{
      //ustawiamy kierunek w ktorym porsza sie ptaszek 
    if(move_key == top)
    {
        ptak->directory_y = -1;
        ptak->directory_x=0;
    }
    else if(move_key == down)
    {
        ptak->directory_y =1;
        ptak->directory_x=0;
    }
    else if(move_key == left)
    {
        ptak->directory_y = 0;
        ptak->directory_x = -1;
    }
    else if(move_key == right)
    {
        ptak->directory_y =0;
        ptak->directory_x = 1;
    }
}
void wall_bounce_BIRD(BIRD * ptak)
{
    const int MIN_X = 1;
    const int MAX_X = GAME_WIDTH - 1 - szerokosc_ptaka;
    const int MIN_Y = 1;
    const int MAX_Y = GAME_HEIGHT - 2; //poneiwaz y-1 to jes jescze box
    if(ptak->x_c_b<=MIN_X) // poczatkowo uzylem == ale to prowaadzialo do bagowania sie po dodaniu predkosci wiec zemineilem na >= etc. i działa
    {
        ptak->directory_x=1; 
        ptak->x_c_b=MIN_X ;
    }
    else if (ptak->x_c_b>=MAX_X)
    {
        ptak->directory_x=-1;
        ptak->x_c_b=MAX_X ;
        
    }
    else if (ptak->y_c_b<=MIN_Y)
    {
        ptak->directory_y=1 ;
        ptak->y_c_b = MIN_Y;
        
    }
    else if (ptak->y_c_b>=MAX_Y)
    {
        ptak->directory_y=-1;
        ptak->y_c_b = MAX_Y;
        
    }
}
void change_speed_of_BIRD(BIRD * ptak , int move_key , Level * set)
{
    if (move_key=='p' && set->BIRD_SPEED_MAX >ptak->speed)
    {
        ptak->speed += 1; 
    }
    if (move_key=='o' && ptak->speed>set->BIRD_SPEED_MIN)
    {
        ptak->speed -= 1; 
    }
}
void mini_steps_bird(WINDOW * main_window , BIRD * ptak)
{
    mvwprintw(main_window , ptak->y_c_b , ptak->x_c_b, "   ");//usuwanie w celu nadania nowej pozycji 
    ptak->x_c_b  = ptak->x_c_b + ptak->directory_x ;//tutaj bedzie zmiana predkosci zmiana wektora w zaleznosci od wektora predekosci 
    ptak->y_c_b  = ptak->y_c_b + ptak->directory_y ;
}
void no_dmg_h(HUNTER * mysliwy , ALBAT * a , BIRD * ptak , Level* set)
{
    
        if (mysliwy->type==0) ptak->health -= 0; 
        else if (mysliwy->type==1) ptak->health -=0;
        else if (mysliwy->type==2) ptak->health -=0;
        else if (mysliwy->type==3) ptak->health -=0;
        else if (mysliwy->type==4) ptak->health -=0;
        else if (mysliwy->type==5) ptak->health -=0;
}
void update_map_col(int map[x_map_H][x_map_W], HUNTER hunters[] , int h_count , STAR stars[] , int s_count , ALBAT * a ,WINDOW * main)
{
    //czyscimy mape 
    for (int i = 0 ; i < x_map_H ; i++)
    {
        for (int j = 0 ; j < x_map_W ; j++)
        {
            map[i][j] = ID_O;
        }
    }
    //dodanie do mapy koordynaty hunterow
    for (int k = 0 ; k < h_count ; k++)
    {
        int hy = (int)hunters[k].y_c_h;
        int hx = (int)hunters[k].x_c_h;
        for (int i = 0 ; i < hunters[k].wysokosc ; i++)
        {
            for (int j = 0 ; j < hunters[k].szerokosc ; j++)
            {
                if(hy+i < x_map_H && hx+j < x_map_W) //ograniczenie zeby nie wysjc poza mape 
                map[hy +i][hx+ j] = ID_H + k; //kazdy hunter ma inny wymiar 
            }
        }
    }
    for(int i=0; i<s_count; i++) {
        if(stars[i].active) {
            int sy = stars[i].y_c_b;
            int sx = stars[i].x_c_b;
            if(sy >= 0 && sy < x_map_H && sx >= 0 && sx < x_map_W) 
            {
                map[sy][sx] = ID_S + i; 
            }
        }
    }
    // i na koniece ddoamy alatorsa 
    if(a->active && a->occupied==NO)
    {
        int ay= a->y_c_a;
        int ax= a->x_c_a;
        for (int i = 0 ; i < High_A ; i++)
        {
            for (int j = 0 ; j < Widt_A ; j++)
            {
                if(ay + i >= 0 && ay + i < x_map_H && ax + j >= 0 && ax + j < x_map_W)
                map[ay+i][ax+j]=ID_A;
            }
        }
    }
    
}
int check_map(int check_x, int check_y, int map[x_map_H][x_map_W])
{
    if(check_x >= 0 && check_x < x_map_W && check_y >= 0 && check_y < x_map_H)
    {
        return map[check_y][check_x];
    }

    return ID_O;
}
int check_coll(int map[x_map_H][x_map_W] , BIRD * p , STAR star[] , HUNTER h[] , Level * set  ,WINDOW * main , int *s_coll , ALBAT * a)
{
    int hitted = 0;
    
    // Sprawdzamy każdy punkt szerokości ptaka
    for(int w = 0; w < szerokosc_ptaka; w++)
    {
        int p_x = p->x_c_b + w; 
        int p_y = p->y_c_b;     


        int hit = check_map(p_x, p_y, map); 
        

        if (hit != ID_O) 
        {

            if (hit >= ID_S) {
                int s_idx = hit - ID_S;

                if(s_idx >= 0 && s_idx < MAX_STAR_ON_SCR && star[s_idx].active)
                {
                    star[s_idx].active = NO; 
                    (*s_coll)++;
                    

                    mvwprintw(main , star[s_idx].y_c_b , star[s_idx].x_c_b , " ");
                    p->points += set->p_star * s_point;

                    map[p_y][p_x] = ID_O; 
                }
            }

            else if (hit >= ID_H) {
                int h_idx = hit - ID_H;

                if(h_idx >= 0 && h_idx < NUMBER_OF_HUNTERS_ON_SCR && h[h_idx].active)
                {
                    if(!a->occupied)
                    {
                        h_dmg(&h[h_idx], p, set);
                        h[h_idx].active = 0; 
                        for(int ai=0; ai<h[h_idx].wysokosc; ai++)
                        {
                            for(int aj=0; aj<h[h_idx].szerokosc; aj++)
                            {
                                mvwprintw(main , (int)h[h_idx].y_c_h + ai, (int)h[h_idx].x_c_h + aj, " ");
                            }
                     }
                     mvwprintw(main, (int)h[h_idx].y_c_h, (int)h[h_idx].x_c_h + h[h_idx].szerokosc, "%s", "    ");
                     hitted=1;
                    }
                    else
                    {
                        no_dmg_h(h , a , p , set);
                    }
                }
            }
            else if (hit==ID_A)
            {
                if(a->active && !a->occupied)
                {
                    mvwprintw(main, p->y_c_b, p->x_c_b, "   "); // Czyścimy starą pozycję ptaka
                    a->occupied = 1;
                    map[p_y][p_x] = ID_O;
                    hitted=2;
                }
            }
            
        }
    }
    return hitted;
}
int time(int *total_time_ticks, int *time_display, BIRD *ptak) 
{
    if (*total_time_ticks > 0)
    {
        (*total_time_ticks)--;
    }

    if (*total_time_ticks % GAME_TIK == 0)
    {
        (*time_display)--;
    }

    if (*total_time_ticks % GAME_TIK == 50)
    {
        ptak->points += 2; 
    }

    if (*time_display < 0)
    {
        return 1;  // break
    }

    return 0; //dalej gra 
}
int levelLOADING(BIRD *ptak, Level *current_lvl, int *time_display, POINTS *p, WINDOW *gameWindow, int *total_time_ticks, int *numer_tika, HUNTER *tablica_hunterow, STAR *tablica_gwiazd)
{
    if (ptak->lvl > current_lvl->level_ID)
    {
        //czyscze ekran i odrazu towrze nowy na lvl 2 
        int time_left = current_lvl->time_limit - *time_display;
        t_points(time_left , p , current_lvl , ptak); //dodawanie punktow za czas 
        l_points(p , current_lvl , ptak); //dodawania za zycie 
        wclear(gameWindow);
        box(gameWindow, 0, 0);
        //wczytujemy nowy leveel 
        if(load_level_config("config.txt" , ptak->lvl , current_lvl) ) //jesli zwroci jeden to sie wczyta jesli nie to znaczy ze jest gdzies vład 
        {
            if (current_lvl->seed != 0) 
            {
                srand(current_lvl->seed); // Ustawiamy seed z pliku (powtarzalny poziom)
            }
            //w nowym levelu musimy wszystko zresetowac zeby wczytac to na nowo i nic nie zostało ze starego lvl
            *time_display = current_lvl->time_limit;
            *total_time_ticks = current_lvl->time_limit * GAME_TIK;
            ptak->speed = current_lvl->BIRD_SPEED_MIN;
            
            *numer_tika = 0;

            for(int i = 0 ; i < NUMBER_OF_HUNTERS_ON_SCR ; i++)
            {
                tablica_hunterow[i].active=0;
            }
            for (int axas= 0 ; axas < MAX_STAR_ON_SCR ; axas++)
            {
                tablica_gwiazd[axas].active = 0;
            }
        }
        else{
            //nie ma wiecej poziomow , wiec wygrałes !!!
            return 1;
        }
    }
    return 0;
}
void update_actors(int tik, STAR t_star[], WINDOW *gameW, HUNTER t_hunterow[], Level *curr_lvl, BIRD *ptak, ALBAT *a)
{
    gwiazd_main(tik,  t_star, gameW);
    hunter_in_main(gameW , t_hunterow , curr_lvl , ptak , a );
    a_main(a , tik , gameW , ptak) ;
    moveStar(gameW , t_star , ptak ,tik) ; //cala tablica idzie do funckji move star i zaczyna sie poruszanie gwaizd.
        
}