#ifndef CONFIG_USE_H
#define CONFIG_USE_H
#include "structures.h"
int load_level_config(const char* filename, int level_to_load, Level * set);
void load_const_config(FILE* plik,  Level * set);
void load_hunter_loop(FILE *f, HUNTER_TEMPLATE *setH);
#endif