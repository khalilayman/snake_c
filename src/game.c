#include "game.h"
#include"food.h"

Game GAME = {0};

int scc(int code) {
  if (code < 0) {
    printf("SDL error: %s\n", SDL_GetError());
    exit(1);
  }
  return code;
}

void *scp(void *ptr) {
  if (ptr == NULL) {
    printf("SDL error: %s\n", SDL_GetError());
    exit(1);
  }
  return ptr;
}

int random_int_range(int low, int high) {
  return (rand() % (high - low)) + low;
}

Dir random_dir(void) {
  return (Dir) random_int_range(0, 4);
}

Pos random_board_pos(void) {
  Pos p = {0};
  p.x = random_int_range(0, BOARD_WIDTH);
  p.y = random_int_range(0, BOARD_HEIGHT);
  return p;
}

int pos_is_not_empty(Game *game, Pos p) {
  for (int i = 0; i < FOODS_COUNT; i++)
    if (p.x == game->food[i].pos.x && p.y == game->food[i].pos.y)
      return 1;

  for (int i = 0; i < game->snake.length; i++)
    if (p.x == game->snake.body[i].x && p.y == game->snake.body[i].y)
      return 1;

  return 0;
}

Pos random_empty_board_pos(Game *game) {
  Pos p = {0};
  do {
    p = random_board_pos();
  } while (pos_is_not_empty(game, p));
  return p;
}

void init_game(Game *game) {
  game->snake.body[0] = random_board_pos();
  game->snake.length = 1;
  game->snake.dir = random_dir();

  init_food(game);

  game->global_score = 0;
  game->game_speed = MAX_SNAKE_MOVEMENT;
}

void update_game_speed(Game *game) {
  double step_update = game->global_score * STEP_SNAKE_MOVEMENT;

  if (game->game_speed - step_update < MIN_SNAKE_MOVEMENT) {
    game->game_speed = MIN_SNAKE_MOVEMENT;
  } else {
    game->game_speed = MAX_SNAKE_MOVEMENT - step_update;
  }
}