#include "game.h"
#include "snake.h"
#include "food.h"
#include "render.h"
#include <time.h>

int main(int argc, char **argv) {
  srand(time(0));

  scc(SDL_Init(SDL_INIT_VIDEO));
  SDL_Window *const window = scp(SDL_CreateWindow(
      "Snake", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE));
  SDL_Renderer *const renderer = scp(SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED));
  scc(SDL_RenderSetLogicalSize(renderer, SCREEN_WIDTH, SCREEN_HEIGHT));

  init_game(&GAME);

  SDL_SetWindowTitle(window,"Snake - Score : 0");

  while (!GAME.quit) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        GAME.quit = 1;
        break;
      }
      if (event.type == SDL_KEYDOWN) {
        switch (event.key.keysym.sym) {
        case SDLK_UP:    move_snake(&GAME, DIR_UP, 1);    break;
        case SDLK_DOWN:  move_snake(&GAME, DIR_DOWN, 1);  break;
        case SDLK_LEFT:  move_snake(&GAME, DIR_LEFT, 1);  break;
        case SDLK_RIGHT: move_snake(&GAME, DIR_RIGHT, 1); break;
        case SDLK_ESCAPE:GAME.quit = 1;  break;
        
        }
      }
    }

    move_snake(&GAME, GAME.snake.dir, 0);

    Food *f = check_for_food(&GAME);
    if (f) {
      eat_food(&GAME, f);
      update_game_speed(&GAME);
      char title[64];

      sprintf(title, "Snake - Score : %d", GAME.global_score);

      SDL_SetWindowTitle(window, title); 
    }
    update_food(renderer, &GAME);

    render_game(renderer, &GAME);
  }

  SDL_Quit();
  return 0;
}