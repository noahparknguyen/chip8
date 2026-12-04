# Builds the terminal version of the emulator.
#   make        build build/chip8
#   make clean  delete everything in build/

CC := gcc

# Keep the -std and -W flags in sync with compile_flags.txt, which tells the editor how to check the code.
CFLAGS := -std=gnu23 -Wall -Wextra -Wpedantic -g -O0 -fno-omit-frame-pointer -fsanitize=address,undefined
LDFLAGS := -fsanitize=address,undefined

SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=build/%.o)
BIN := build/chip8

.PHONY: all clean

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p $@

clean:
	rm -rf build

-include $(OBJ:.o=.d)
