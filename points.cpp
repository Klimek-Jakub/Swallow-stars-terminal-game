#include <iostream>
#include "points.h"
#include "structures.h"
void Init_points(POINTS * p , Level * set)
{
    p->multi_time=set->p_time;
    p->multi_live=set->p_live;
    p->multi_star=set->p_star;
}
void t_points(int time , POINTS * p , Level * set , BIRD * ptak)
{
    int new_time=0;
    new_time = set->time_limit-time;
    ptak->points+=new_time*p->multi_time;
}
void l_points (POINTS * p  , Level * set , BIRD * ptak)
{
    ptak->points+=ptak->health*p->multi_live;
}