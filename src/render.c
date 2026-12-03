#include "render.h"
#include <math.h>

void render_game(SDL_Renderer *renderer, Game *game) {
  scc(SDL_SetRenderDrawColor(renderer, HEX_COLOR(BACKGROUND_COLOR)));
  scc(SDL_RenderClear(renderer));

  render_snake(renderer, game);
  render_food(renderer, game);

  SDL_RenderPresent(renderer);
}

void render_snake(SDL_Renderer *renderer, Game *game) {
  Snake *snake = &game->snake;
  scc(SDL_SetRenderDrawColor(renderer, HEX_COLOR(SNAKE_COLOR)));

  /* tête */
  SDL_Rect head = {
    (int) floorf(snake->body[snake->length - 1].x * CELL_WIDTH),
    (int) floorf(snake->body[snake->length - 1].y * CELL_HEIGHT),
    (int) floorf(CELL_WIDTH),
    (int) floorf(CELL_HEIGHT),
  };
  scc(SDL_RenderFillRect(renderer, &head));

  /* corps */
  for (int i = snake->length - 2; i >= 0; i--) {
    SDL_Rect rect = {
      (int) floorf(snake->body[i].x * CELL_WIDTH),
      (int) floorf(snake->body[i].y * CELL_HEIGHT),
      (int) floorf(CELL_WIDTH),
      (int) floorf(CELL_HEIGHT),
    };
    scc(SDL_RenderFillRect(renderer, &rect));
  }
}

void render_food(SDL_Renderer *renderer, Game *game) {
  scc(SDL_SetRenderDrawColor(renderer, HEX_COLOR(FOOD_COLOR)));

  for (int i = 0; i < FOODS_COUNT; i++) {
    Food f = game->food[i];
    if (f.score == 0) continue;

    SDL_Rect rect = {
      (int) floorf(f.pos.x * CELL_WIDTH),
      (int) floorf(f.pos.y * CELL_HEIGHT),
      (int) floorf(CELL_WIDTH),
      (int) floorf(CELL_HEIGHT),
    };
    scc(SDL_RenderFillRect(renderer, &rect));
  }
}