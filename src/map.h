#ifndef MAP_H
#define MAP_H
#include <stdbool.h>

#define MAP_SIZE 5

extern int map[MAP_SIZE][MAP_SIZE];
void print_map(void);
bool add_random_tile(void);
bool move_left(void);
bool move_right(void);
bool move_up(void);
bool move_down(void);
bool can_move(void);
int get_score(void);
#endif