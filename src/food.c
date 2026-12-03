#include "food.h"
#include <sys/time.h>
#include <math.h>
#include "snake.h"

void init_food(Game *game) {
  for (int i = 0; i < FOODS_COUNT; i++) {
    game->food[i].score = 1;
    game->food[i].pos = random_empty_board_pos(game);
  }
}

int allow_refresh_food(void) {
  static struct timeval old_t = {0};
  static struct timeval new_t = {0};
  static int init = -1;
  double time_elapsed = -1;

  if (init == -1) {
    init = 1;
    gettimeofday(&old_t, NULL);
    return 1;
  }

  gettimeofday(&new_t, NULL);
  time_elapsed = (double) (new_t.tv_usec - old_t.tv_usec) / 1000000 +
                 (double) (new_t.tv_sec  - old_t.tv_sec);

  if (time_elapsed < DELAY_FOOD_SPAWN) {
    return 0;
  } else {
    old_t = new_t;
    return 1;
  }
}

Food *get_food(Pos p) {
  for (int i = 0; i < FOODS_COUNT; i++) {
    Food *f = &GAME.food[i];
    if (f->pos.x == p.x && f->pos.y == p.y && f->score > 0)
      return f;
  }
  return NULL;
}

Food *check_for_food(Game *game) {
  Pos head_pos = *get_snake_head(&game->snake);
  return get_food(head_pos);
}

void eat_food(Game *game, Food *f) {
  Snake *snake = &game->snake;

  GAME.global_score += f->score;
  f->score = 0;

  Pos next_pos = peak_next_pos(snake, snake->dir);
  snake->length += 1;
  snake->body[snake->length - 1] = next_pos;
}

void remove_food(SDL_Renderer *renderer) {
  scc(SDL_SetRenderDrawColor(renderer, HEX_COLOR(BACKGROUND_COLOR)));

  for (int i = 0; i < FOODS_COUNT; i++) {
    Food f = GAME.food[i];
    if (!f.score) continue;

    SDL_Rect rect = {
      (int) floorf(f.pos.x * CELL_WIDTH),
      (int) floorf(f.pos.y * CELL_HEIGHT),
      (int) floorf(CELL_WIDTH),
      (int) floorf(CELL_HEIGHT),
    };
    scc(SDL_RenderFillRect(renderer, &rect));
  }
}

void update_food(SDL_Renderer *renderer, Game *game) {
  if (allow_refresh_food()) {
    remove_food(renderer);
    init_food(game);
  }
}