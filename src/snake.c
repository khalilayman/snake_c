#include "snake.h"
#include <sys/time.h>

Pos *get_snake_head(Snake *snake) {
  return &snake->body[snake->length - 1];
}

Pos peak_next_pos(Snake *snake, Dir dir) {
  Pos new_pos;
  Pos *head_pos = get_snake_head(snake);

  switch (dir) {
  case DIR_RIGHT:
    new_pos.x = (head_pos->x + 1) % BOARD_WIDTH;
    new_pos.y = head_pos->y;
    break;
  case DIR_LEFT:
    new_pos.x = head_pos->x == 0 ? BOARD_WIDTH - 1 : head_pos->x - 1;
    new_pos.y = head_pos->y;
    break;
  case DIR_UP:
    new_pos.y = head_pos->y == 0 ? BOARD_HEIGHT - 1 : head_pos->y - 1;
    new_pos.x = head_pos->x;
    break;
  case DIR_DOWN:
    new_pos.y = (head_pos->y + 1) % BOARD_HEIGHT;
    new_pos.x = head_pos->x;
    break;
  }
  return new_pos;
}

int allow_snake_movement(int manual) {
  static struct timeval old_t = {0};
  static struct timeval new_t = {0};
  static int init = -1;
  double time_elapsed = -1;

  if (init == -1) {
    init = 1;
    gettimeofday(&old_t, NULL);
    return manual ? 1 : 0;
  }

  gettimeofday(&new_t, NULL);
  time_elapsed = (double) (new_t.tv_usec - old_t.tv_usec) / 1000000 +
                 (double) (new_t.tv_sec  - old_t.tv_sec);

  if (!manual && time_elapsed < GAME.game_speed) {
    return 0;
  } else {
    old_t = new_t;
    return 1;
  }
}

void move_snake(Game *game, Dir new_dir, int manual) {
  if (!allow_snake_movement(manual)) return;

  Snake *snake = &game->snake;
  Pos new_pos = peak_next_pos(snake, new_dir);

  if (snake->length >= 2 &&
      new_pos.x == snake->body[snake->length - 2].x &&
      new_pos.y == snake->body[snake->length - 2].y)
    return;

  Pos *head_pos = get_snake_head(snake);
  Pos old_pos = *head_pos;
  Pos tmp_pos = old_pos;

  *head_pos = new_pos;
  snake->dir = new_dir;

  for (int i = snake->length - 2; i >= 0; i--) {
    tmp_pos = snake->body[i];
    snake->body[i] = old_pos;
    old_pos = tmp_pos;
  }
}

void print_snake(Game *game) {
  Snake *snake = &game->snake;
  printf("snake body {\n\t");
  for (int i = 0; i < snake->length; i++)
    printf("(%d, %d), ", snake->body[i].x, snake->body[i].y);
  printf("\n}\n");
}