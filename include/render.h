#ifndef RENDER_H
#define RENDER_H

#include "game.h"

void render_game(SDL_Renderer *renderer, Game *game);
void render_snake(SDL_Renderer *renderer, Game *game);
void render_food(SDL_Renderer *renderer, Game *game);

#endif