CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -Isrc
TARGET = discrete_adventure
SRCS = $(wildcard src/*.c src/engine/*.c src/game/*.c)
HEADERS = $(wildcard src/engine/*.h src/game/*.h)
TEST_SRCS = tests/test_game.c src/game/ending_calc.c src/game/endings_data.c src/game/puzzle_util.c src/game/stats.c src/engine/framebuffer.c src/engine/renderer.c src/engine/sprites.c src/engine/input.c src/engine/config.c

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS) Makefile
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

test: $(TARGET) test_runner
	./test_runner
	sh tests/test_cli.sh ./$(TARGET)

test_runner: $(TEST_SRCS) $(HEADERS) Makefile
	$(CC) $(CFLAGS) $(TEST_SRCS) -o $@

clean:
	rm -f $(TARGET) test_runner *.o

.PHONY: all test clean
