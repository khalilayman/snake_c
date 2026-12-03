#ifndef SNAKE_H
#define SNAKE_H

#include "game.h"

Pos  *get_snake_head(Snake *snake);
Pos   peak_next_pos(Snake *snake, Dir dir);
int   allow_snake_movement(int manual);
void  move_snake(Game *game, Dir new_dir, int manual);
void  print_snake(Game *game);

#endif