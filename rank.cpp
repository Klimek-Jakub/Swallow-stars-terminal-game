#include "ranking.h"
#include <stdio.h>
#include <string.h>
#include <ncurses.h>
void game_over(WINDOW * main , char * player , int final_score)
{
    Score Table[TOP_SCORES+1];
    int count=0;
    FILE *file = fopen(RANK_FILE , "r");
    
    if(file!=NULL)
    {
        while (count < TOP_SCORES && fscanf(file, "%19s %d", Table[count].name, &Table[count].score) == 2) {
        count++;}
        fclose(file);
    }
    strncpy(Table[count].name, player, 19);
    Table[count].name[19] = '\0';
    for (int i = 0; Table[count].name[i] != '\0'; i++)
    {
        if (Table[count].name[i] == ' ') Table[count].name[i] = '_';
    }
    Table[count].score = final_score;
    count++;
    //teraz sortkowanie od top 1 do top 5
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (Table[j].score < Table[j+1].score) {
                // sortowanie rankignu 
                Score temp = Table[j];
                Table[j] = Table[j+1];
                Table[j+1] = temp;
            }
        }
    }
    file = fopen(RANK_FILE, "w");
    if (file != NULL) {
        for (int i = 0; i < count && i < TOP_SCORES; i++) {
            fprintf(file, "%s %d\n", Table[i].name, Table[i].score);
        }
        fclose(file);
    }
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x); //pobirwam wymiary okna
    int h = 12, w = 30;
    WINDOW *win = newwin(h, w, (max_y - h)/2, (max_x - w)/2);
    mvwprintw(win, 0, (w-9)/2, "GAME OVER");         
    mvwprintw(win, 2, 0, "Player: %s", player); 
    mvwprintw(win, 3, 0, "Score:  %d", final_score);   

    mvwprintw(win, 5, 0, "--- TOP 5 ---");
    for(int i = 0; i < count && i < TOP_SCORES; i++) 
    {
        mvwprintw(win, 6 + i, 0, "%d. %-10s %d", i+1, Table[i].name, Table[i].score);
    }
    wrefresh(win);
    wgetch(win);
    delwin(win);
    
}