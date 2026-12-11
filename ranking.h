#ifndef RANKING_H
#define RANKING_H
#include <ncurses.h>
#define TOP_SCORES 5
#define RANK_FILE "ranking.txt"

typedef struct {
    char name[20];
    int score;
} Score;

// Funkcja, która zapisuje wynik, wczytuje topkę i wyświetla ekran końcowy
void game_over(WINDOW *main_win, char *player_name, int final_score);

#endif