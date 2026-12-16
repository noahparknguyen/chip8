# Review

The checks to run before a deployment.

A large deployment changes the emulator, a panel, or the page's layout, and needs all four stages. A small one, such as a new game or palette, needs stages 2 and 4.

List the findings before fixing any of them, in this order:

1. **Broken:** something does not work, is inaccessible, or is unsafe.
2. **Weak:** it works, but could fail or confuse someone.
3. **Polish:** everything else.

Fix every finding before deploying, polish included. One that cannot be fixed is written down with the reason.

## 1. Read the code and docs

- [ ] **Code:** no logic errors, no undefined behaviour, and no input left unhandled, in the C and the JavaScript.
- [ ] **Clean-up:** no unused code or files, no repeated code, and no unneeded comments. Formatting is each tool's default.
- [ ] **Consistency:** the same thing has the same name, markup, spacing, and colour in every panel and palette.
- [ ] **Docs:** the README, the comments in the `Makefile`, and every file in `docs/` match the code.
- [ ] **Writing:** Canadian spelling, and plain copy.
- [ ] **Credits:** every game, font, palette, and source is in `RESOURCES.md`.
- [ ] **Private information:** no secrets or personal details in the files, or in the commits to be pushed.

## 2. Run the automated checks

- [ ] **Compiler:** `make` and `make web` report no warnings.
- [ ] **Tests:** the [CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)'s display, opcode, and flags tests pass in the terminal build, `build/chip8 ROM`. The quirks test needs a key press, which the terminal build has no way to send, so it runs on the page: with the COSMAC VIP quirks, choose CHIP-8 in the test, and every quirk passes.
- [ ] **Sanitizers:** the terminal runs show no reports from AddressSanitizer or UndefinedBehaviorSanitizer.
- [ ] **Dependencies:** `pnpm audit` reports nothing.
- [ ] **HTML:** the built page passes the [Nu HTML Checker](https://validator.w3.org/nu/).
- [ ] **Links:** every link leads somewhere, including those in `RESOURCES.md`.

## 3. Use the site

- [ ] **Sizes:** the page works at 320, 375, 768, 1024, 1280, and 1920 pixels wide.
- [ ] **Layout shift:** nothing moves as the page loads, or as the panels update.
- [ ] **States:** every game in the list loads and plays, with its own speed and quirks. A ROM opened from a file. Pause, step, step back, and reset, in any order. Every palette, and the palette and mute setting after a reload. Storage blocked, which keeps the defaults.
- [ ] **Sound:** the beep plays, stops when the tab is hidden, and stays off when muted.
- [ ] **Bad input:** an empty file, a file larger than memory, a file of several megabytes, and a file that is not a ROM.
- [ ] **Keyboard:** everything can be reached and used, in a sensible order, with a visible focus. The keypad works from the keyboard, and no key stays held when the window loses focus.
- [ ] **Screen readers:** headings, landmarks, labels, and button names make sense on their own.
- [ ] **Vision:** contrast in every palette, 400% zoom, and forced colours.
- [ ] **Motion:** with reduced motion turned on, nothing outside the display moves on its own.
- [ ] **Touch:** the keypad and controls are [at least 24 by 24 pixels](https://www.w3.org/WAI/WCAG22/Understanding/target-size-minimum.html), or spaced apart.
- [ ] **Browsers:** Firefox, Edge, and a phone.

The W3C's [easy checks](https://www.w3.org/WAI/test-evaluate/easy-checks/) explain the accessibility checks.

## 4. Deploy

Test the built site, with `make serve`.

- [ ] **Page:** the page loads, with its fonts, games, and icons.
- [ ] **Console:** the browser console shows no errors.
- [ ] **Sharing:** the page has the right title, description, canonical link, and share image.
- [ ] **Git:** everything is committed and pushed.

Then run `make deploy`, and check the live site:

- [ ] **Page:** the same checks as above, on the live address.
- [ ] **Not found:** an unknown address returns the 404 page, with a 404 status.
- [ ] **Headers:** the [HTTP Observatory](https://developer.mozilla.org/en-US/observatory) grades the site A+.
- [ ] **Profiles:** if the change is worth mentioning, every place in the portfolio's [update list](https://github.com/noahparknguyen/portfolio/blob/main/docs/UPDATING.md) is updated.

If the live site is broken, `pnpm exec wrangler rollback` restores the version before it ([rollbacks](https://developers.cloudflare.com/workers/versions-and-deployments/rollbacks/)).
