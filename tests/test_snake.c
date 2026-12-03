#define SDL_MAIN_HANDLED

#include <assert.h>
#include <stdio.h>

#include "snake.h"
#include "game.h"

void test_get_snake_head(void)
{
    Snake snake = {0};

    snake.length = 2;

    snake.body[1].x = 10;
    snake.body[1].y = 20;

    Pos *head = get_snake_head(&snake);

    assert(head->x == 10);
    assert(head->y == 20);

    printf("OK test_get_snake_head\n");
}

void test_peak_next_pos_right(void)
{
    Snake snake = {0};

    snake.length = 1;
    snake.body[0].x = 5;
    snake.body[0].y = 5;

    Pos next = peak_next_pos(&snake, DIR_RIGHT);

    assert(next.x == 6);
    assert(next.y == 5);

    printf("OK test_peak_next_pos_right\n");
}

void test_peak_next_pos_left(void)
{
    Snake snake = {0};

    snake.length = 1;
    snake.body[0].x = 5;
    snake.body[0].y = 5;

    Pos next = peak_next_pos(&snake, DIR_LEFT);

    assert(next.x == 4);
    assert(next.y == 5);

    printf("OK test_peak_next_pos_left\n");
}

void test_peak_next_pos_up(void)
{
    Snake snake = {0};

    snake.length = 1;
    snake.body[0].x = 5;
    snake.body[0].y = 5;

    Pos next = peak_next_pos(&snake, DIR_UP);

    assert(next.x == 5);
    assert(next.y == 4);

    printf("OK test_peak_next_pos_up\n");
}

void test_peak_next_pos_down(void)
{
    Snake snake = {0};

    snake.length = 1;
    snake.body[0].x = 5;
    snake.body[0].y = 5;

    Pos next = peak_next_pos(&snake, DIR_DOWN);

    assert(next.x == 5);
    assert(next.y == 6);

    printf("OK test_peak_next_pos_down\n");
}

void test_wrap_right(void)
{
    Snake snake = {0};

    snake.length = 1;
    snake.body[0].x = BOARD_WIDTH - 1;
    snake.body[0].y = 0;

    Pos next = peak_next_pos(&snake, DIR_RIGHT);

    assert(next.x == 0);
    assert(next.y == 0);

    printf("OK test_wrap_right\n");
}

void test_wrap_left(void)
{
    Snake snake = {0};

    snake.length = 1;
    snake.body[0].x = 0;
    snake.body[0].y = 0;

    Pos next = peak_next_pos(&snake, DIR_LEFT);

    assert(next.x == BOARD_WIDTH - 1);
    assert(next.y == 0);

    printf("OK test_wrap_left\n");
}

void test_wrap_up(void)
{
    Snake snake = {0};

    snake.length = 1;
    snake.body[0].x = 0;
    snake.body[0].y = 0;

    Pos next = peak_next_pos(&snake, DIR_UP);

    assert(next.x == 0);
    assert(next.y == BOARD_HEIGHT - 1);

    printf("OK test_wrap_up\n");
}

void test_wrap_down(void)
{
    Snake snake = {0};

    snake.length = 1;
    snake.body[0].x = 0;
    snake.body[0].y = BOARD_HEIGHT - 1;

    Pos next = peak_next_pos(&snake, DIR_DOWN);

    assert(next.x == 0);
    assert(next.y == 0);

    printf("OK test_wrap_down\n");
}

int main(void)
{
    printf("=== Tests Snake ===\n");

    test_get_snake_head();

    test_peak_next_pos_right();
    test_peak_next_pos_left();
    test_peak_next_pos_up();
    test_peak_next_pos_down();

    test_wrap_right();
    test_wrap_left();
    test_wrap_up();
    test_wrap_down();

    printf("\nSuper Tous les tests Snake sont passes !\n");

    return 0;
}