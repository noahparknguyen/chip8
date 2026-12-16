# Resources

Every resource used in the development of this project.

## CHIP-8

- **[Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)** by Tobias V. I. Langhoff. A high-level guide to building an emulator, without code.
- **[Cowgod's Chip-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)** by Thomas P. Greene. Reference for the memory layout, the registers, the instruction set, and the mnemonics used by the disassembler.
- **[CHIP-8 Variant Opcode Table](https://chip8.gulrak.net/)** compiled by Steffen "Gulrak" Schümann. Instruction behaviour compared across CHIP-8 and its variants.
- **[Chip-8 on the COSMAC VIP](https://www.laurencescotford.net/2020/07/25/chip-8-on-the-cosmac-vip-index/)** by Laurence Scotford. Analysis of the original COSMAC VIP interpreter.
- **[CHIP-8 extensions and compatibility](https://chip-8.github.io/extensions/)** on the CHIP-8 community site. Instruction behaviour of CHIP-8 and its extensions.
- **[CHIP-8 database](https://github.com/chip-8/chip-8-database)** by the CHIP-8 database authors ([MIT](https://github.com/chip-8/chip-8-database/blob/master/LICENSE.md)). The quirk settings of each platform, used for the quirk presets.

## Test ROMs

- **[CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)** by Timendus ([GPL-3.0](https://github.com/Timendus/chip8-test-suite/blob/main/LICENSE)). Tests for the display, opcodes, flags, and quirks.
    - The Corax+ test is adapted from the **[CHIP-8 test rom](https://github.com/corax89/chip8-test-rom)** by corax89 ([MIT](https://github.com/corax89/chip8-test-rom/blob/master/LICENSE)).
- **[Chip8 Community Archive](https://github.com/JohnEarnest/chip8Archive)** curated by John Earnest ([CC0](https://creativecommons.org/publicdomain/zero/1.0/)). Public domain CHIP-8 games and programs, including the games on the page and their settings.
    - The settings use the quirk names of **[Octo](https://github.com/JohnEarnest/Octo)** by John Earnest. Its [emulator source](https://github.com/JohnEarnest/Octo/blob/gh-pages/js/emulator.js) defines what each quirk does.

## C

- **[Beej's Guide to C Programming](https://beej.us/guide/bgc/)** by Brian "Beej Jorgensen" Hall. An introduction to the C language.
- **[C reference](https://en.cppreference.com/w/c)** on cppreference.com. Reference for the C language and standard library.
- **[Xorshift RNGs](https://doi.org/10.18637/jss.v008.i14)** by George Marsaglia ([CC BY](https://creativecommons.org/licenses/by/3.0/)). The random number generator used by CXNN.
- **[Warning options](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html)**, **[instrumentation options](https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html)**, and **[preprocessor options](https://gcc.gnu.org/onlinedocs/gcc/Preprocessor-Options.html)** from the GCC manual. The compiler flags used in the Makefile.
- **[AddressSanitizer](https://github.com/google/sanitizers/wiki/AddressSanitizer)** from the Google sanitizers wiki. The memory error detector used in debug builds.
- **[GNU Make manual](https://www.gnu.org/software/make/manual/html_node/index.html)**, in particular **[automatic variables](https://www.gnu.org/software/make/manual/html_node/Automatic-Variables.html)** and **[prerequisite types](https://www.gnu.org/software/make/manual/html_node/Prerequisite-Types.html)**. The build system.
- **[clangd](https://clangd.llvm.org/installation.html)**. Editor support configured through `compile_flags.txt`.

## WebAssembly

- **[WebAssembly concepts](https://developer.mozilla.org/en-US/docs/WebAssembly/Guides/Concepts)** on MDN. Modules, memory, and instances.
- **[Compiling a new C module to WebAssembly](https://developer.mozilla.org/en-US/docs/WebAssembly/Guides/C_to_Wasm)** on MDN. Compiling C to WebAssembly with Emscripten.
- **[Download and install](https://emscripten.org/docs/getting_started/downloads.html)** from the Emscripten docs. Installing Emscripten.
- **[Interacting with code](https://emscripten.org/docs/porting/connecting_cpp_and_javascript/Interacting-with-code.html)** from the Emscripten docs. Calling between C and JavaScript.
- **[Emscripten runtime environment](https://emscripten.org/docs/porting/emscripten-runtime-environment.html)** from the Emscripten docs. How programs run in the browser, including the main loop.

## Credits

Everyone whose work appears on the page or shaped it.

### Assets

- **[Inconsolata](https://github.com/googlefonts/Inconsolata)** by Raph Levien and the Inconsolata Project Authors ([SIL OFL 1.1](https://openfontlicense.org)). The page's font.
- **[Noto Sans Symbols 2](https://github.com/notofonts/symbols)** by the Noto Project Authors ([SIL OFL 1.1](https://openfontlicense.org)). The pause, step, and speaker symbols on the buttons.
- **[ST 1-Bit Endgame](https://lospec.com/palette-list/st-1-bit-endgame)** by [Skiller Thomson](https://lospec.com/thest1076). The default palette.
- **[Obra Dinn - IBM 8503](https://lospec.com/palette-list/obra-dinn-ibm-8503)**, submitted by [PureAsbestos](https://lospec.com/pureasbestos). The palette of _Return of the Obra Dinn_ by Lucas Pope, with its IBM 8503 monitor setting.
- **[1bit Monitor Glow](https://lospec.com/palette-list/1bit-monitor-glow)**, **[Pixel Ink](https://lospec.com/palette-list/pixel-ink)**, and **[Mac Paint](https://lospec.com/palette-list/mac-paint)** by [Polyducks](https://lospec.com/polyducks). Three of the palettes.
- **Games** by their authors, from the [Chip8 Community Archive](https://github.com/JohnEarnest/chip8Archive). Each game's authors are named on the page.
- **The 8 from the CHIP-8 font**, the sprite listed in section 2.4 of [Cowgod's Chip-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM#2.4). The icon, also on the share image and the GitHub preview.

### Inspiration

- **[C-Octo](https://github.com/JohnEarnest/c-octo)** by John Earnest ([MIT](https://github.com/JohnEarnest/c-octo/blob/master/LICENSE.txt)). Its `color.sound` setting changes the display's border while sound plays, which inspired the frame that lights up with the buzzer.

### Fixes

- **[User activation](https://developer.mozilla.org/en-US/docs/Web/Security/User_activation)** on MDN and **[activation-triggering input events](https://html.spec.whatwg.org/multipage/interaction.html#activation-triggering-input-event)** in the HTML Standard. The events that may start sound, which fixed the missing sound.
- **[Autoplay guide](https://developer.mozilla.org/en-US/docs/Web/Media/Guides/Autoplay)** on MDN. Why browsers suspend an audio context until the page is used.
- **[OscillatorNode](https://developer.mozilla.org/en-US/docs/Web/API/OscillatorNode)** and **[setTargetAtTime](https://developer.mozilla.org/en-US/docs/Web/API/AudioParam/setTargetAtTime)** on MDN. The tone, and the short fade that stops it from clicking.
- **[Response.ok](https://developer.mozilla.org/en-US/docs/Web/API/Response/ok)** on MDN. Detecting a missing file, which fetch does not treat as an error.
- **[Aspect ratios](https://developer.mozilla.org/en-US/docs/Web/CSS/Guides/Box_sizing/Aspect_ratios)** on MDN. Why the square keys overflowed the keypad without `min-width: 0`.
- **[aria-keyshortcuts](https://developer.mozilla.org/en-US/docs/Web/Accessibility/ARIA/Reference/Attributes/aria-keyshortcuts)** and **[aria-pressed](https://developer.mozilla.org/en-US/docs/Web/Accessibility/ARIA/Reference/Attributes/aria-pressed)** on MDN. The keyboard keys and the mute toggle for screen readers.
- **[Contrast (Minimum)](https://www.w3.org/WAI/WCAG22/Understanding/contrast-minimum.html)** and **[Non-text Contrast](https://www.w3.org/WAI/WCAG22/Understanding/non-text-contrast.html)** from WCAG 2.2. The contrast every palette keeps for text and control borders.
- **[ABORTING_MALLOC](https://emscripten.org/docs/tools_reference/settings_reference.html#aborting-malloc)** from the Emscripten docs, and **[Blob.slice()](https://developer.mozilla.org/en-US/docs/Web/API/Blob/slice)** on MDN. Why a large file stopped the module, and reading only the start of a file.
- **[Window: blur event](https://developer.mozilla.org/en-US/docs/Web/API/Window/blur_event)** on MDN. Letting go of every key when the page loses focus.
- **[forced-colors](https://developer.mozilla.org/en-US/docs/Web/CSS/@media/forced-colors)** on MDN. The current instruction, the pressed keys, and the beep in contrast themes.
- **[script-src](https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Headers/Content-Security-Policy/script-src)** on MDN. The `'wasm-unsafe-eval'` source, which lets the content security policy allow WebAssembly.
- **[Headers](https://developers.cloudflare.com/workers/static-assets/headers/)**, **[JavaScript Detections](https://developers.cloudflare.com/cloudflare-challenges/challenge-types/javascript-detections/)**, and **[Content compression](https://developers.cloudflare.com/speed/optimization/content/compression/)** from the Cloudflare docs. The `_headers` file, and why `no-transform` keeps Cloudflare's bot detection script off the pages but stays off the files that compress.
- **[Custom 404 pages](https://developers.cloudflare.com/workers/static-assets/routing/static-site-generation/#custom-404-pages)** from the Cloudflare docs. The 404 page.

### Tools

- **[Emscripten](https://emscripten.org)**. Compiles the emulator to WebAssembly.
- **[GCC](https://gcc.gnu.org)** and **[GNU Make](https://www.gnu.org/software/make/)**. Build the terminal version.
- **[Prettier](https://prettier.io)**. Formats the pages, stylesheet, and scripts.
- **[Zed](https://zed.dev)**. The editor.
- **[Firefox](https://www.firefox.com)** and **[Playwright](https://playwright.dev)**. Testing the page, and screenshotting the share images.
- **[The Open Graph protocol](https://ogp.me/)**, **[Cards markup](https://developer.x.com/cards/markup)** from X, and **[Customizing your repository's social media preview](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/customizing-your-repositorys-social-media-preview)** from GitHub. The share image tags, and the size of the GitHub preview.
- **[How to Favicon in 2026](https://evilmartians.com/chronicles/how-to-favicon-in-2021-six-files-that-fit-most-needs)** by Andrey Sitnik at Evil Martians. The three icon files and their link tags.
- **[Icons](<https://learn.microsoft.com/en-us/previous-versions/ms997538(v=msdn.10)>)** by John Hornick at Microsoft, and **[Decoding Windows Vista Icons with WIC](https://learn.microsoft.com/en-us/archive/msdn-magazine/2008/june/windows-with-c-decoding-windows-vista-icons-with-wic)** by Kenny Kerr. The layout of the ICO file, and the PNG inside it.
