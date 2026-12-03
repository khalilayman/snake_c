#define SDL_MAIN_HANDLED

#include <assert.h>
#include <stdio.h>

#include "game.h"
#include "food.h"

void test_init_game(void)
{
    Game game = {0};

    init_game(&game);

    assert(game.snake.length == 1);
    assert(game.global_score == 0);
    assert(game.game_speed == MAX_SNAKE_MOVEMENT);

    assert(game.snake.body[0].x >= 0);
    assert(game.snake.body[0].x < BOARD_WIDTH);

    assert(game.snake.body[0].y >= 0);
    assert(game.snake.body[0].y < BOARD_HEIGHT);

    printf("OK test_init_game\n");
}

void test_update_game_speed(void)
{
    Game game = {0};

    game.global_score = 2;
    game.game_speed = MAX_SNAKE_MOVEMENT;

    update_game_speed(&game);

    assert(game.game_speed < MAX_SNAKE_MOVEMENT);

    printf("OK test_update_game_speed\n");
}

void test_update_game_speed_min_limit(void)
{
    Game game = {0};

    game.global_score = 1000;
    game.game_speed = MAX_SNAKE_MOVEMENT;

    update_game_speed(&game);

    assert(game.game_speed == MIN_SNAKE_MOVEMENT);

    printf("OK test_update_game_speed_min_limit\n");
}

void test_pos_is_not_empty_snake(void)
{
    Game game = {0};

    game.snake.length = 1;
    game.snake.body[0].x = 5;
    game.snake.body[0].y = 5;

    Pos p = {5, 5};

    assert(pos_is_not_empty(&game, p) == 1);

    printf("OK test_pos_is_not_empty_snake\n");
}

void test_pos_is_not_empty_food(void)
{
    Game game = {0};

    game.food[0].pos.x = 10;
    game.food[0].pos.y = 10;

    Pos p = {10, 10};

    assert(pos_is_not_empty(&game, p) == 1);

    printf("OK test_pos_is_not_empty_food\n");
}

void test_pos_is_not_empty_empty_cell(void)
{
    Game game = {0};

    game.snake.length = 1;
    game.snake.body[0].x = 1;
    game.snake.body[0].y = 1;

    game.food[0].pos.x = 2;
    game.food[0].pos.y = 2;

    Pos p = {15, 15};

    assert(pos_is_not_empty(&game, p) == 0);

    printf("OK test_pos_is_not_empty_empty_cell\n");
}

int main(void)
{
    printf("=== Tests Game ===\n");

    test_init_game();

    test_update_game_speed();
    test_update_game_speed_min_limit();

    test_pos_is_not_empty_snake();
    test_pos_is_not_empty_food();
    test_pos_is_not_empty_empty_cell();

    printf("\nSuper Tous les tests Game sont passes !\n");

    return 0;
}