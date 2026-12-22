# Builds the terminal and browser versions of the emulator.
#   make        build build/chip8
#   make web    build the site in build/web
#   make serve  build the site and serve it at http://localhost:8000
#   make deploy build the site and publish it to https://chip8.noahpn.dev
#   make clean  delete everything in build/

CC := gcc

# Keep the -std, -W, and -I flags in sync with compile_flags.txt, which tells the editor how to check the code.
CPPFLAGS := -Isrc
CFLAGS := -std=gnu23 -Wall -Wextra -Wpedantic -g -O0 -fno-omit-frame-pointer -fsanitize=address,undefined
LDFLAGS := -fsanitize=address,undefined

# The core in src/ and the terminal frontend in terminal/. Each object mirrors
# its source path, such as build/src/chip8.o.
SRC := $(wildcard src/*.c terminal/*.c)
OBJ := $(SRC:%.c=build/%.o)
OBJ_DIRS := $(sort $(dir $(OBJ)))
BIN := build/chip8

# The browser build compiles the core and the browser frontend in browser/.
# emsdk is installed outside the project, in ~/.local/share/emsdk.
EMCC := $(HOME)/.local/share/emsdk/upstream/emscripten/emcc
WEB_CFLAGS := -std=gnu23 -Wall -Wextra -Wpedantic -O2
# The C functions JavaScript can call. Emscripten names them with a leading _.
WEB_EXPORTS := _chip8_init,_chip8_load_rom,_chip8_seed,_chip8_set_key,_chip8_tick,_chip8_step,_chip8_disassemble
WEB_EXPORTS := $(WEB_EXPORTS),_web_machine,_web_machine_size,_web_set_platform,_web_set_quirks,_web_memory,_web_registers,_web_i,_web_pc
WEB_EXPORTS := $(WEB_EXPORTS),_web_stack,_web_sp,_web_delay_timer,_web_sound_timer,_web_display,_web_keys
WEB_EXPORTS := $(WEB_EXPORTS),_malloc,_free
WEB_SETTINGS := -sEXPORT_ES6 -sEXPORT_NAME=createChip8 -sEXPORTED_FUNCTIONS=$(WEB_EXPORTS) -sEXPORTED_RUNTIME_METHODS=HEAPU8
WEB_DIR := build/web
WEB_OUT := $(WEB_DIR)/chip8.js $(WEB_DIR)/chip8.wasm
WEB_FILES := index.html 404.html _headers style.css main.js palette.js games.json favicon.ico favicon.svg apple-touch-icon.png og.png $(patsubst browser/%,%,$(wildcard browser/roms/*.ch8 browser/fonts/*))

.PHONY: all web serve deploy clean

all: $(BIN)

web: $(WEB_OUT) $(addprefix $(WEB_DIR)/,$(WEB_FILES))

# Browsers only load WebAssembly over http, not from a file opened directly.
# --bind keeps the server private to this machine.
serve: web
	python3 -m http.server --directory $(WEB_DIR) --bind 127.0.0.1 8000

# Wrangler uploads build/web to Cloudflare, as set in wrangler.jsonc.
deploy: web
	pnpm exec wrangler deploy

$(BIN): $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

build/%.o: %.c | $(OBJ_DIRS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIRS) $(WEB_DIR) $(WEB_DIR)/roms $(WEB_DIR)/fonts:
	mkdir -p $@

# One emcc command writes both files, so they are one grouped target (&:). The
# Makefile is a prerequisite because it holds the export list.
$(WEB_OUT) &: $(wildcard src/*.c src/*.h browser/*.c) Makefile | $(WEB_DIR)
	$(EMCC) $(CPPFLAGS) $(WEB_CFLAGS) $(WEB_SETTINGS) $(filter %.c,$^) -o $(WEB_DIR)/chip8.js

# The pages, the headers, the stylesheet, the scripts, the icons, the share
# image, the fonts, the game list, and the games are copied as they are.
# share.html only makes the share images and icons, so it stays out.
$(WEB_DIR)/%: browser/% | $(WEB_DIR)/roms $(WEB_DIR)/fonts
	cp $< $@

clean:
	rm -rf build

-include $(OBJ:.o=.d)
