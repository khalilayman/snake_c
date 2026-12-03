#define SDL_MAIN_HANDLED

#include <assert.h>
#include <stdio.h>

#include "food.h"
#include "snake.h"
#include "game.h"

extern Game GAME;

void test_get_food_found(void)
{
    GAME.food[0].pos.x = 5;
    GAME.food[0].pos.y = 5;
    GAME.food[0].score = 1;

    Pos p = {5, 5};

    Food *f = get_food(p);

    assert(f != NULL);

    printf("OK test_get_food_found\n");
}

void test_get_food_not_found(void)
{
    GAME.food[0].pos.x = 2;
    GAME.food[0].pos.y = 2;
    GAME.food[0].score = 1;

    Pos p = {10, 10};

    Food *f = get_food(p);

    assert(f == NULL);

    printf("OK test_get_food_not_found\n");
}

void test_check_for_food(void)
{
    Game game = {0};

    game.snake.length = 1;
    game.snake.body[0].x = 7;
    game.snake.body[0].y = 8;

    GAME.food[0].pos.x = 7;
    GAME.food[0].pos.y = 8;
    GAME.food[0].score = 1;

    Food *f = check_for_food(&game);

    assert(f != NULL);

    printf("OK test_check_for_food\n");
}

void test_eat_food(void)
{
    Game game = {0};

    game.snake.length = 1;
    game.snake.dir = DIR_RIGHT;

    game.snake.body[0].x = 5;
    game.snake.body[0].y = 5;

    Food food;

    food.pos.x = 6;
    food.pos.y = 5;
    food.score = 10;

    GAME.global_score = 0;

    eat_food(&game, &food);

    assert(food.score == 0);
    assert(game.snake.length == 2);
    assert(GAME.global_score == 10);

    printf("OK test_eat_food\n");
}

int main(void)
{
    printf("=== Tests Food ===\n");

    test_get_food_found();
    test_get_food_not_found();
    test_check_for_food();
    test_eat_food();

    printf("\nSuper Tous les tests Food sont passes !\n");

    return 0;
}