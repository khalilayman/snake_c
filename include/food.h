#ifndef FOOD_H
#define FOOD_H

#include "game.h"

void  init_food(Game *game);
int   allow_refresh_food(void);
Food *get_food(Pos p);
Food *check_for_food(Game *game);
void  eat_food(Game *game, Food *f);
void  update_food(SDL_Renderer *renderer, Game *game);

/* Utilisé par update_food() pour effacer l'ancienne nourriture */
void  remove_food(SDL_Renderer *renderer);

#endif