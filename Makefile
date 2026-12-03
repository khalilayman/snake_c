CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -O2 -Iinclude `sdl2-config --cflags`
LDFLAGS := `sdl2-config --libs` -lm

SRC_DIR   := src
BUILD_DIR := build
BIN_DIR   := bin
TARGET    := $(BIN_DIR)/snake

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

# --- Cible par défaut ---
all: $(TARGET)

test_snake:
	$(CC) tests/test_snake.c src/snake.c src/game.c src/food.c -Iinclude -lSDL2 -o bin/test_snake
	./bin/test_snake

test_game:
	$(CC) tests/test_game.c src/game.c src/food.c src/snake.c -Iinclude -lSDL2 -o bin/test_game
	./bin/test_game

test_food:
	$(CC) tests/test_food.c src/food.c src/game.c src/snake.c -Iinclude -lSDL2 -o bin/test_food
	./bin/test_food

tests: test_snake test_game test_food

# --- Édition de liens ---
$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# --- Compilation ---
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# --- Création des dossiers ---
$(BUILD_DIR) $(BIN_DIR):
	mkdir -p $@

# --- Raccourcis ---
run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

re: clean all

# Dépendances automatiques (.h modifiés -> .o recompilés)
-include $(OBJS:.o=.d)

.PHONY: all run clean re test_snake test_game test_food tests