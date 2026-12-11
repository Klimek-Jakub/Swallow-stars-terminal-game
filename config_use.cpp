#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "config_use.h"
int load_level_config(const char* fname, int load, Level * set)
{
    FILE * f = fopen(fname,"r"); //otwieram plik do odczytu 
    if (f == NULL) return 0;
    int is=0;
    char k_w[100];  //jest to tymczsowa zmienna do odczytywania z pliku

    while(fscanf(f , "%s" , k_w)!=EOF) //skanujemy plik zeby znalec level 
    {
        if (strcmp(k_w, "level_ID") == 0) 
        {
            int id_temp;
            fscanf(f , "%d" , &id_temp);
            if(id_temp==load)
            {
                set->level_ID = id_temp;
                is=1;
                break;
            }
        }
    }
    if(!is)
    {
        fclose(f);
        return 0;
    }

    
        load_const_config(f , set);
    
        //teraz wczytuje wyglad i cechy hunterow
        for (int i = 0 ; i < set->NUM_of_hunter_template ; i++)
        {
            HUNTER_TEMPLATE* setH = &set->hunter[i];
            while (fscanf(f, "%s", k_w) != EOF) {
            if (strcmp(k_w, "TEMPLATE_ID") == 0) {
                fscanf(f, "%d", &setH->id);
                break;
            }
            }
            load_hunter_loop(f, setH);
        }
        fclose(f);
        return 1;
}
void load_const_config(FILE * f , Level * set)
{
    char k_w[100];
    while(fscanf(f , "%s" , k_w)!=EOF)
    {
        if(strcmp(k_w , "seed")==0)
        fscanf(f , "%d" , &set->seed);
        else if(strcmp(k_w , "star_to_collect")==0)
        fscanf(f , "%d" , &set->star_to_collect);
        else if (strcmp(k_w , "time_limit")==0)
        fscanf(f , "%d" , &set->time_limit);
        else if (strcmp(k_w , "BIRD_SPEED_MIN")==0)
        fscanf(f , "%d" , &set->BIRD_SPEED_MIN);
        else if (strcmp(k_w , "BIRD_SPEED_MAX")==0)
        fscanf(f , "%d" , &set->BIRD_SPEED_MAX);
        else if (strcmp(k_w , "SPAWN_RATE_HUNTER")==0)
        fscanf(f , "%d" , &set->SPAWN_RATE_HUNTER);
        else if (strcmp(k_w , "p_s")==0)
        fscanf(f , "%d" , &set->p_star);
        else if (strcmp(k_w , "p_time")==0)
        fscanf(f , "%d" , &set->p_time);
        else if (strcmp(k_w , "p_live")==0)
        fscanf(f , "%d" , &set->p_live);
        else if (strcmp(k_w , "tik")==0)
        fscanf(f , "%d" , &set->tik_up);
        else if (strcmp(k_w , "b")==0)
        fscanf(f , "%d" , &set->b_up);
        else if (strcmp(k_w , "NUM_of_hunter_template")==0)
        {
            fscanf(f , "%d" , &set->NUM_of_hunter_template);
            break;
        }
    }
}
void load_hunter_loop(FILE *f, HUNTER_TEMPLATE *setH)
{
    char k_w[100]; 
    
    for(int j=0; j<7; j++) 
    {
        fscanf(f, "%s", k_w);
        
        if (strcmp(k_w, "WIDTH") == 0) fscanf(f, "%d", &setH->width);
        else if (strcmp(k_w, "HEIGHT") == 0) fscanf(f, "%d", &setH->height);
        else if (strcmp(k_w, "SHAPE") == 0)
        {
            for (int r = 0; r < setH->height; r++) {
                fscanf(f, "%s", setH->shape[r]);
            }
        } 
        else if (strcmp(k_w, "SPEED") == 0) fscanf(f, "%f", &setH->speed);
        else if (strcmp(k_w, "BOUNCES") == 0) fscanf(f, "%d", &setH->bounces);
        else if (strcmp(k_w, "DAMAGE") == 0) fscanf(f, "%d", &setH->damage);
        else if (strcmp(k_w, "COLOR") == 0) fscanf(f, "%d", &setH->color);
    }
}



    
