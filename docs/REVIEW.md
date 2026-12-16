# Review

The checks to run before a deployment. Fix anything broken first; anything left for later is written down.

## The code

- [ ] **Compiler:** `make` and `make web` report no warnings.
- [ ] **Tests:** the [CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)'s display, opcode, and flags tests pass in the terminal build, `build/chip8 ROM`, with no sanitizer reports. The quirks test needs a key press, so it runs on the page: with the COSMAC VIP quirks, choose CHIP-8, and every quirk passes.
- [ ] **Docs:** the README and the comments in the `Makefile` match the code.
- [ ] **Credits:** every game, font, palette, and source is in `RESOURCES.md`.

## The page

Run `make serve`, which builds the page and serves it.

- [ ] **Games:** every game in the list loads and plays, and a ROM opens from a file.
- [ ] **Controls:** pause, step, step back, reset, the palettes, and mute all work, and the palette and mute setting survive a reload.
- [ ] **Keyboard:** everything can be reached and used, with a visible focus.
- [ ] **Phone:** the page works on a narrow screen, and the keypad is easy to tap.

## Deploy

- [ ] **Git:** everything is committed and pushed.
- [ ] **Live:** after `make deploy`, the live page loads. If it is broken, `pnpm exec wrangler rollback` restores the version before it.
- [ ] **Profiles:** if the change is worth mentioning, every place in the portfolio's [update list](https://github.com/noahparknguyen/portfolio/blob/main/docs/UPDATING.md) is updated.
