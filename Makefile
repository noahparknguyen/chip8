# Builds the terminal and browser versions of the emulator.
#   make        build build/chip8
#   make web    build web/chip8.js and web/chip8.wasm
#   make clean  delete everything both builds made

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

# The browser build compiles only the core. emsdk is installed outside the
# project, in ~/.local/share/emsdk.
EMCC := $(HOME)/.local/share/emsdk/upstream/emscripten/emcc
WEB_CFLAGS := -std=gnu23 -Wall -Wextra -Wpedantic -O2
# The C functions JavaScript can call. Emscripten names them with a leading _.
WEB_EXPORTS := _chip8_init,_chip8_load_rom,_chip8_seed,_chip8_set_key,_chip8_tick,_chip8_step,_chip8_disassemble,_malloc,_free
WEB_SETTINGS := -sEXPORT_ES6 -sEXPORT_NAME=createChip8 -sEXPORTED_FUNCTIONS=$(WEB_EXPORTS) -sEXPORTED_RUNTIME_METHODS=HEAPU8
WEB_OUT := web/chip8.js web/chip8.wasm

.PHONY: all web clean

all: $(BIN)

web: $(WEB_OUT)

$(BIN): $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

build/%.o: %.c | $(OBJ_DIRS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIRS):
	mkdir -p $@

# One emcc command writes both files, so they are one grouped target (&:).
$(WEB_OUT) &: $(wildcard src/*.c src/*.h)
	$(EMCC) $(WEB_CFLAGS) $(WEB_SETTINGS) $(filter %.c,$^) -o web/chip8.js

clean:
	rm -rf build $(WEB_OUT)

-include $(OBJ:.o=.d)
