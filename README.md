# CHIP-8 Emulator

A CHIP-8 emulator written in C and compiled to WebAssembly. Try it at **[chip8.noahpn.dev](https://chip8.noahpn.dev)**.

![The emulator running Br8kout, with the debugger panels around the display.](.github/screenshot.png)

This was a fun personal project to help me get more familiar with C.

## Features

- **Games:** a selection of games from the Chip8 Community Archive, each run with the speed and quirks it was made for. Any other ROM can be opened from a file.
- **Themes:** 1-bit colour palettes inspired by retro computers and games.
- **Input:** an on-screen keypad, or the keyboard.
- **Controls:** pause, step, step back, reset, and mute.
- **Debugging panels:**
  - **CPU:** the registers V0 to VF, I, the program counter, the stack pointer, and the delay and sound timers.
  - **Stack:** the return addresses on the stack.
  - **Instructions:** the program in memory, disassembled and tracked by the program counter.
  - **Memory:** the contents of memory, tracked by the index register.

## How it works

The emulator core is plain C with no input or output of its own. Emscripten compiles it to WebAssembly. A page in HTML, CSS, and JavaScript runs the core in the browser and draws the display and panels. Cloudflare Workers serves the built page as static files.

## Building

| Command       | Result                                                                  |
| ------------- | ----------------------------------------------------------------------- |
| `make`        | Builds the terminal version in `build/chip8`, run as `build/chip8 ROM`. |
| `make web`    | Builds the site in `build/web`.                                         |
| `make serve`  | Builds the site and serves it at `http://localhost:8000`.               |
| `make deploy` | Builds the site and publishes it to Cloudflare.                         |
| `make clean`  | Deletes everything in `build/`.                                         |

The terminal version needs GCC 14 or newer, and has no keypad input. The site needs [Emscripten](https://emscripten.org/docs/getting_started/downloads.html), installed with emsdk in `~/.local/share/emsdk`. Deploying needs pnpm, and `pnpm install` installs Wrangler.

The share image (`browser/og.png`), the GitHub preview (`.github/social-preview.png`), and the icons are made from `browser/share.html`. Each is screenshotted at its exact size: 1200×630 for the share image, 1280×640 for GitHub, 32×32 for the icon in `favicon.ico`, and 180×180 for `apple-touch-icon.png`. `favicon.ico` holds the 32px PNG as it is, behind a 22-byte ICO header. The build leaves `share.html` out. The GitHub preview is uploaded by hand, in the repository's settings under "Social preview".

## Credits

Every resource used in this project is listed in [RESOURCES.md](RESOURCES.md).

There's no licence, and I'm not taking contributions.
