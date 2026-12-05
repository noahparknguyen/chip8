# Resources

Every resource used in the development of this project.

## CHIP-8

- **[Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)** by Tobias V. I. Langhoff. A high-level guide to building an emulator, without code.
- **[Cowgod's Chip-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)** by Thomas P. Greene. Reference for the memory layout, registers and instruction set, and the mnemonics used by the disassembler.
- **[CHIP-8 Variant Opcode Table](https://chip8.gulrak.net/)** compiled by Steffen "Gulrak" Schümann. Instruction behaviour compared across CHIP-8 and its variants.
- **[Chip-8 on the COSMAC VIP](https://www.laurencescotford.net/2020/07/25/chip-8-on-the-cosmac-vip-index/)** by Laurence Scotford. Analysis of the original COSMAC VIP interpreter.
- **[CHIP-8 extensions and compatibility](https://chip-8.github.io/extensions/)** on the CHIP-8 community site. Instruction behaviour of CHIP-8 and its extensions.
- **[CHIP-8 database](https://github.com/chip-8/chip-8-database)** by the CHIP-8 database authors ([MIT](https://github.com/chip-8/chip-8-database/blob/master/LICENSE.md)). The quirk settings of each platform, used for the quirk presets.

## Test ROMs

- **[CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)** by Timendus ([GPL-3.0](https://github.com/Timendus/chip8-test-suite/blob/main/LICENSE)). Tests for the display, opcodes, flags and quirks.
    - The Corax+ test is adapted from the **[CHIP-8 test rom](https://github.com/corax89/chip8-test-rom)** by corax89 ([MIT](https://github.com/corax89/chip8-test-rom/blob/master/LICENSE)).
- **[Chip8 Community Archive](https://github.com/JohnEarnest/chip8Archive)** curated by John Earnest ([CC0](https://creativecommons.org/publicdomain/zero/1.0/)). Public domain CHIP-8 games and programs, including the games on the page and their settings.
    - The settings use the quirk names of **[Octo](https://github.com/JohnEarnest/Octo)** by John Earnest. Its [emulator source](https://github.com/JohnEarnest/Octo/blob/gh-pages/js/emulator.js) defines what each quirk does.

## C

- **[Beej's Guide to C Programming](https://beej.us/guide/bgc/)** by Brian "Beej Jorgensen" Hall. An introduction to the C language.
- **[C reference](https://en.cppreference.com/w/c)** on cppreference.com. Reference for the C language and standard library.
- **[Xorshift RNGs](https://doi.org/10.18637/jss.v008.i14)** by George Marsaglia ([CC BY](https://creativecommons.org/licenses/by/3.0/)). The random number generator used by CXNN.
- **[Warning options](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html)**, **[instrumentation options](https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html)** and **[preprocessor options](https://gcc.gnu.org/onlinedocs/gcc/Preprocessor-Options.html)** from the GCC manual. The compiler flags used in the Makefile.
- **[AddressSanitizer](https://github.com/google/sanitizers/wiki/AddressSanitizer)** from the Google sanitizers wiki. The memory error detector used in debug builds.
- **[GNU Make manual](https://www.gnu.org/software/make/manual/html_node/index.html)**, in particular **[automatic variables](https://www.gnu.org/software/make/manual/html_node/Automatic-Variables.html)** and **[prerequisite types](https://www.gnu.org/software/make/manual/html_node/Prerequisite-Types.html)**. The build system.
- **[clangd](https://clangd.llvm.org/installation.html)**. Editor support configured through `compile_flags.txt`.

## WebAssembly

- **[WebAssembly concepts](https://developer.mozilla.org/en-US/docs/WebAssembly/Guides/Concepts)** on MDN. Modules, memory and instances.
- **[Compiling a new C module to WebAssembly](https://developer.mozilla.org/en-US/docs/WebAssembly/Guides/C_to_Wasm)** on MDN. Compiling C to WebAssembly with Emscripten.
- **[Download and install](https://emscripten.org/docs/getting_started/downloads.html)** from the Emscripten docs. Installing Emscripten.
- **[Interacting with code](https://emscripten.org/docs/porting/connecting_cpp_and_javascript/Interacting-with-code.html)** from the Emscripten docs. Calling between C and JavaScript.
- **[Emscripten runtime environment](https://emscripten.org/docs/porting/emscripten-runtime-environment.html)** from the Emscripten docs. How programs run in the browser, including the main loop.
