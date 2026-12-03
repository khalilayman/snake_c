#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>
#include <stdlib.h>
#include <stdio.h>

#define BOARD_WIDTH 30
#define BOARD_HEIGHT 30

#define SCREEN_WIDTH 600
#define SCREEN_HEIGHT 600

#define CELL_WIDTH  ((float) SCREEN_WIDTH / BOARD_WIDTH)
#define CELL_HEIGHT ((float) SCREEN_HEIGHT / BOARD_HEIGHT)

#define MAX_SNAKE_MOVEMENT 0.15
#define MIN_SNAKE_MOVEMENT 0.06
#define STEP_SNAKE_MOVEMENT 0.03

#define DELAY_FOOD_SPAWN 3
#define FOODS_COUNT 1

#define MAX_SNAKE_LENGTH ((BOARD_WIDTH) * (BOARD_HEIGHT))

#define BACKGROUND_COLOR 0x000000FF
#define SNAKE_COLOR      0xEE72F100
#define FOOD_COLOR       0x77B28C00
#define SCORE_COLOR      0xFFFFFF00

#define HEX_COLOR(hex)        \
  ((hex) >> (3 * 8)) & 0xFF,  \
  ((hex) >> (2 * 8)) & 0xFF,  \
  ((hex) >> (1 * 8)) & 0xFF,  \
  ((hex) >> (0 * 8)) & 0xFF

/* --- Types partagés --- */

typedef enum {
  DIR_RIGHT = 0,
  DIR_UP,
  DIR_LEFT,
  DIR_DOWN,
} Dir;

typedef struct {
  int x;
  int y;
} Pos;

typedef struct {
  Pos body[MAX_SNAKE_LENGTH];
  int length;
  Dir dir;
} Snake;

typedef struct {
  Pos pos;
  int score;
} Food;

typedef struct {
  Snake snake;
  Food food[FOODS_COUNT];
  int global_score; // score du joueur
  double game_speed;
  int quit;
} Game;

/* --- Variable globale --- */
extern Game GAME;

/* --- Utils --- */
int   scc(int code);
void *scp(void *ptr);
int   random_int_range(int low, int high);
Dir   random_dir(void);
Pos   random_board_pos(void);
int   pos_is_not_empty(Game *game, Pos p);
Pos   random_empty_board_pos(Game *game);

/* --- Cycle de vie du jeu --- */
void init_game(Game *game);
void update_game_speed(Game *game);

#endif