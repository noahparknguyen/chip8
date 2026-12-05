# Builds the terminal version of the emulator.
#   make        build build/chip8
#   make clean  delete everything in build/

CC := gcc

# Keep the -std, -W and -I flags in sync with compile_flags.txt, which tells the editor how to check the code.
CPPFLAGS := -Isrc
CFLAGS := -std=gnu23 -Wall -Wextra -Wpedantic -g -O0 -fno-omit-frame-pointer -fsanitize=address,undefined
LDFLAGS := -fsanitize=address,undefined

# The core in src/ and the terminal frontend in terminal/. Each object mirrors
# its source path, such as build/src/chip8.o.
SRC := $(wildcard src/*.c terminal/*.c)
OBJ := $(SRC:%.c=build/%.o)
OBJ_DIRS := $(sort $(dir $(OBJ)))
BIN := build/chip8

.PHONY: all clean

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

build/%.o: %.c | $(OBJ_DIRS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIRS):
	mkdir -p $@

clean:
	rm -rf build

-include $(OBJ:.o=.d)
