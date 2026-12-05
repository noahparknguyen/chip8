import createChip8 from "./chip8.js";

const WIDTH = 64;
const HEIGHT = 32;
const MEMORY_SIZE = 4096;
// About 700 instructions a second, spread over 60 frames. Games from
// the list set their own speed.
const DEFAULT_STEPS_PER_FRAME = 11;
const FRAME_MS = 1000 / 60;

// The beep. A few milliseconds of fade stops the speaker from clicking.
const TONE_TYPE = "square";
const TONE_HZ = 440;
const VOLUME = 0.1;
const FADE_SECONDS = 0.005;

// How many instructions step back can undo.
const HISTORY_LENGTH = 1024;
// When the instruction rows move to follow PC, this many stay above it.
const ROWS_BEFORE_PC = 6;
const BYTES_PER_MEMORY_ROW = 8;

// In the order of enum chip8_error.
const ERRORS = [
    "no error",
    "stack overflow",
    "stack underflow",
    "unknown opcode",
    "ROM too large",
];

// The CHIP-8 keypad on the left of a QWERTY keyboard. event.code names
// the physical key, so the layout is the same on every keyboard.
const KEYS = {
    Digit1: 0x1,
    Digit2: 0x2,
    Digit3: 0x3,
    Digit4: 0xc,
    KeyQ: 0x4,
    KeyW: 0x5,
    KeyE: 0x6,
    KeyR: 0xd,
    KeyA: 0x7,
    KeyS: 0x8,
    KeyD: 0x9,
    KeyF: 0xe,
    KeyZ: 0xa,
    KeyX: 0x0,
    KeyC: 0xb,
    KeyV: 0xf,
};

const status = document.getElementById("status");

// fetch only fails when the network does. A missing file still gets an
// answer, such as 404 Not Found, so that is checked too.
async function load(url) {
    const response = await fetch(url);
    if (!response.ok) {
        throw new Error(`${url}: ${response.status} ${response.statusText}`);
    }
    return response;
}

// The emulator and the games from the CHIP-8 Community Archive, with the
// speed and quirks each one was made for. If either fails to load, the
// page says so in place of "Loading…".
let m;
let games;
try {
    m = await createChip8();
    games = await (await load("games.json")).json();
} catch (error) {
    status.textContent = "could not load the emulator";
    throw error;
}

const machine = m._web_machine();
const machineSize = m._web_machine_size();

// Views into the machine. They read its memory in place, so they always
// show the current values.
function view(Type, address, length) {
    return new Type(m.HEAPU8.buffer, address, length);
}
const memory = view(Uint8Array, m._web_memory(), MEMORY_SIZE);
const registers = view(Uint8Array, m._web_registers(), 16);
const indexRegister = view(Uint16Array, m._web_i(), 1);
const pc = view(Uint16Array, m._web_pc(), 1);
const stack = view(Uint16Array, m._web_stack(), 16);
const sp = view(Uint8Array, m._web_sp(), 1);
const delayTimer = view(Uint8Array, m._web_delay_timer(), 1);
const soundTimer = view(Uint8Array, m._web_sound_timer(), 1);
const display = view(Uint8Array, m._web_display(), WIDTH * HEIGHT);
const keys = view(Uint8Array, m._web_keys(), 16);

// Space for the disassembler's text, reserved once.
const TEXT_SIZE = 32;
const text = m._malloc(TEXT_SIZE);
const decoder = new TextDecoder();

function disassemble(opcode) {
    m._chip8_disassemble(opcode, text, TEXT_SIZE);
    const end = m.HEAPU8.indexOf(0, text);
    return decoder.decode(m.HEAPU8.subarray(text, end));
}

function hex(value, digits) {
    return value.toString(16).toUpperCase().padStart(digits, "0");
}

const canvas = document.getElementById("screen");
const context = canvas.getContext("2d");
const image = context.createImageData(WIDTH, HEIGHT);
const gameList = document.getElementById("game");
const romInput = document.getElementById("rom");
const about = document.getElementById("about");
const gameControls = document.getElementById("game-controls");
const quirkList = document.getElementById("quirks");
const gameQuirks = quirkList.querySelector('[value="game"]');
const paletteList = document.getElementById("palette");
const runButton = document.getElementById("run");
const stepBackButton = document.getElementById("step-back");
const stepButton = document.getElementById("step");
const resetButton = document.getElementById("reset");
const muteButton = document.getElementById("mute");
const displayTile = canvas.closest(".display");

const registerCells = [...Array(16).keys()].map((n) =>
    document.getElementById(`reg-v${n.toString(16)}`),
);
const indexCell = document.getElementById("reg-i");
const pcCell = document.getElementById("reg-pc");
const spCell = document.getElementById("reg-sp");
const delayCell = document.getElementById("reg-dt");
const soundCell = document.getElementById("reg-st");

const keyButtons = [];
for (const button of document.querySelectorAll(".keypad button")) {
    keyButtons[parseInt(button.dataset.key, 16)] = button;
}

// The stack's 16 rows are made once. Each frame only changes their text.
const stackList = document.getElementById("stack");
const stackRows = [...Array(16)].map(() =>
    stackList.appendChild(document.createElement("li")),
);

// The instruction rows are made to fit their tile, by fitInstructionRows.
const instructionList = document.getElementById("instructions");
const instructionRows = [];

// One span per byte, so a frame only rewrites the bytes that changed.
const memoryBytes = [];
const memoryTile = document.getElementById("memory");
for (let row = 0; row < MEMORY_SIZE; row += BYTES_PER_MEMORY_ROW) {
    const line = memoryTile.appendChild(document.createElement("div"));
    const address = line.appendChild(document.createElement("span"));
    address.className = "address";
    address.textContent = `0x${hex(row, 3)}`;
    for (let n = 0; n < BYTES_PER_MEMORY_ROW; n++) {
        line.append(" ");
        memoryBytes.push(line.appendChild(document.createElement("span")));
    }
}
const shownBytes = new Int16Array(MEMORY_SIZE).fill(-1);

// Scrolls the memory tile so the row holding an address is at the top.
function scrollMemoryTo(address) {
    const scroller = memoryTile.parentElement;
    const row = memoryBytes[address].parentElement;
    scroller.scrollTop +=
        row.getBoundingClientRect().top - scroller.getBoundingClientRect().top;
}

// Programs start at 0x200, so the memory tile opens there instead of
// at the empty space before it.
function showProgramStart() {
    scrollMemoryTo(0x200);
}

// While running, the memory tile keeps the bytes at I in view: the data
// the program reads, writes and draws. The instruction tile already
// shows the bytes at PC. When paused, it stays where it is, so it can be
// scrolled.
function followIndex() {
    const scroller = memoryTile.parentElement.getBoundingClientRect();
    const row = memoryBytes[indexRegister[0]].parentElement;
    const { top, bottom } = row.getBoundingClientRect();
    if (top < scroller.top || bottom > scroller.bottom) {
        scrollMemoryTo(indexRegister[0]);
    }
}

games.forEach((game, index) => {
    gameList.add(new Option(game.title, index));
});

let currentRom = null;
let paused = true;
let looping = false;
let stepsPerFrame = DEFAULT_STEPS_PER_FRAME;
// Steps run since the last timer tick.
let stepInFrame = 0;
let lastTime = 0;
let lag = 0;

let audio = null;
let volume = null;
// Whether the tone can be heard. It stays silent while muted, even
// when the sound timer is running.
let beeping = false;
// Mute is saved for the next visit, like the palette. Reading fails
// when the browser blocks storage, and then sound starts on.
let muted = false;
try {
    muted = localStorage.getItem("muted") === "true";
} catch {}

// --- Step back ---

// A ring of snapshots, one taken before each instruction. All of the
// machine's state is in the struct, so a snapshot is a copy of its
// bytes. stepInFrame lives in JavaScript, so it is saved alongside.
const history = new Uint8Array(HISTORY_LENGTH * machineSize);
const historySteps = new Uint32Array(HISTORY_LENGTH);
let historyStart = 0;
let historyCount = 0;

function saveSnapshot() {
    const slot = (historyStart + historyCount) % HISTORY_LENGTH;
    history.set(
        m.HEAPU8.subarray(machine, machine + machineSize),
        slot * machineSize,
    );
    historySteps[slot] = stepInFrame;
    if (historyCount < HISTORY_LENGTH) {
        historyCount++;
    } else {
        historyStart = (historyStart + 1) % HISTORY_LENGTH;
    }
}

// Keys held right now stay held, instead of taking the old state.
function restoreSnapshot() {
    if (historyCount === 0) {
        return;
    }
    const held = keys.slice();
    historyCount--;
    const slot = (historyStart + historyCount) % HISTORY_LENGTH;
    m.HEAPU8.set(
        history.subarray(slot * machineSize, (slot + 1) * machineSize),
        machine,
    );
    stepInFrame = historySteps[slot];
    keys.set(held);
}

// --- Sound ---

// Browsers only start sound during a click, tap or key press, so this
// runs on each one. The first creates the tone, and later ones wake it
// if the browser suspended it. The tone plays all the time, and the
// volume turns it on and off: an oscillator can only start once.
function startAudio() {
    if (audio) {
        if (audio.state === "suspended") {
            audio.resume();
        }
        return;
    }
    audio = new AudioContext();
    const tone = new OscillatorNode(audio, {
        type: TONE_TYPE,
        frequency: TONE_HZ,
    });
    volume = new GainNode(audio, { gain: 0 });
    tone.connect(volume).connect(audio.destination);
    tone.start();
}

// The display's frame lights up whenever the buzzer is on, so it can
// be seen as well as heard, even while muted.
function setBeep(on) {
    displayTile.classList.toggle("beeping", on);
    const audible = on && !muted;
    if (audible === beeping || !audio) {
        return;
    }
    beeping = audible;
    volume.gain.setTargetAtTime(
        audible ? VOLUME : 0,
        audio.currentTime,
        FADE_SECONDS,
    );
}

// --- Running ---

// "Game's quirks" applies the values listed for the game in games.json.
// The other choices are presets, numbered as in enum chip8_platform.
function applyQuirks() {
    const game = currentRom?.game;
    if (quirkList.value === "game" && game) {
        const q = game.quirks;
        m._web_set_quirks(
            q.vf_reset,
            q.memory_increment,
            q.display_wait,
            q.clipping,
            q.shift_vx,
            q.jump_vx,
        );
    } else {
        m._web_set_platform(Number(quirkList.value));
    }
}

// A game from the list brings its own speed and quirks. A ROM file
// runs at the default speed.
function loadRom(bytes, game = null) {
    currentRom = { bytes, game };
    m._chip8_init(machine);
    m._chip8_seed(machine, crypto.getRandomValues(new Uint32Array(1))[0]);
    applyQuirks();
    stepsPerFrame = game ? game.stepsPerFrame : DEFAULT_STEPS_PER_FRAME;
    stepInFrame = 0;
    historyCount = 0;

    // The ROM is copied into the module's memory, so that C can read it.
    const rom = m._malloc(bytes.length);
    m.HEAPU8.set(bytes, rom);
    const error = m._chip8_load_rom(machine, rom, bytes.length);
    m._free(rom);

    if (error !== 0) {
        halt(error);
        return;
    }
    status.textContent = "";
    showProgramStart();
    setPaused(false);
}

function setPaused(value) {
    paused = value;
    if (paused) {
        setBeep(false);
    } else if (!looping) {
        looping = true;
        lastTime = performance.now();
        lag = 0;
        requestAnimationFrame(frame);
    }
    updateButtons();
    render();
}

// Pausing on an error keeps the machine as it was, so the debug
// tiles show what went wrong and step back can undo it.
function halt(error) {
    status.textContent = `${ERRORS[error]} at 0x${hex(pc[0], 3)}`;
    setPaused(true);
}

// Runs one instruction. The timers tick after every stepsPerFrame
// instructions, so stepping by hand keeps the same rhythm as running.
// Returns false if the instruction failed.
function stepOnce() {
    saveSnapshot();
    const error = m._chip8_step(machine);
    if (error !== 0) {
        halt(error);
        return false;
    }
    stepInFrame++;
    if (stepInFrame >= stepsPerFrame) {
        m._chip8_tick(machine);
        stepInFrame = 0;
    }
    return true;
}

// Runs instructions up to the next timer tick, which ends a frame.
function runFrame() {
    do {
        if (!stepOnce()) {
            return false;
        }
    } while (stepInFrame !== 0);
    return true;
}

// requestAnimationFrame follows the screen's refresh rate, which may be
// 60, 120 or 144 Hz. Counting the time that has passed keeps the machine
// at 60 frames a second on any screen.
function frame(time) {
    if (paused) {
        looping = false;
        return;
    }
    lag += time - lastTime;
    lastTime = time;
    // After a long pause, such as a hidden tab, carry on instead of
    // running every missed frame at once.
    if (lag > 250) {
        lag = FRAME_MS;
    }
    while (lag >= FRAME_MS) {
        lag -= FRAME_MS;
        if (!runFrame()) {
            break;
        }
    }
    if (paused) {
        looping = false;
        return;
    }
    render();
    followIndex();
    setBeep(soundTimer[0] > 0);
    requestAnimationFrame(frame);
}

// --- Drawing ---

function render() {
    drawDisplay();
    renderCpu();
    renderStack();
    renderInstructions();
    renderMemory();
    renderKeypad();
}

// The display draws in the palette's two colours, read from the CSS
// whenever the palette changes.
let litPixel;
let unlitPixel;

function readPalette() {
    const style = getComputedStyle(document.documentElement);
    litPixel = rgb(style.getPropertyValue("--light"));
    unlitPixel = rgb(style.getPropertyValue("--dark"));
}

// "#dcf29d" becomes [220, 242, 157].
function rgb(color) {
    const digits = color.trim();
    return [1, 3, 5].map((n) => parseInt(digits.slice(n, n + 2), 16));
}

function drawDisplay() {
    for (let n = 0; n < display.length; n++) {
        const [red, green, blue] = display[n] ? litPixel : unlitPixel;
        image.data[n * 4] = red;
        image.data[n * 4 + 1] = green;
        image.data[n * 4 + 2] = blue;
        image.data[n * 4 + 3] = 255;
    }
    context.putImageData(image, 0, 0);
}

function renderCpu() {
    registerCells.forEach((cell, n) => {
        cell.textContent = hex(registers[n], 2);
    });
    indexCell.textContent = hex(indexRegister[0], 3);
    pcCell.textContent = hex(pc[0], 3);
    spCell.textContent = hex(sp[0], 2);
    delayCell.textContent = hex(delayTimer[0], 2);
    soundCell.textContent = hex(soundTimer[0], 2);
}

// Slots below SP hold return addresses. The rest are unused.
function renderStack() {
    stackRows.forEach((row, n) => {
        const used = n < sp[0];
        row.textContent = `${hex(n, 1)} ${used ? hex(stack[n], 3) : "---"}`;
        row.classList.toggle("empty", !used);
    });
}

// The first address in the instruction tile. The rows stay still while
// PC moves within them, so a loop shows as the highlight jumping back.
// When PC leaves them, or lands between two of them on an odd address,
// they move so PC sits a few rows from the top.
let instructionStart = 0;

function renderInstructions() {
    const end = instructionStart + 2 * instructionRows.length;
    const between = (pc[0] - instructionStart) % 2 !== 0;
    if (pc[0] < instructionStart || pc[0] >= end || between) {
        const before = Math.min(ROWS_BEFORE_PC, instructionRows.length - 1);
        // Near address 0, the rows start at 0 or 1, whichever matches PC.
        instructionStart = Math.max(pc[0] % 2, pc[0] - 2 * before);
    }
    instructionRows.forEach((row, n) => {
        const address = instructionStart + 2 * n;
        if (address >= MEMORY_SIZE - 1) {
            row.textContent = "";
            return;
        }
        const high = memory[address];
        const low = memory[address + 1];
        row.textContent = `0x${hex(address, 3)} | ${hex(high, 2)} ${hex(low, 2)} | ${disassemble((high << 8) | low)}`;
        row.classList.toggle("current", address === pc[0]);
    });
}

// Makes as many instruction rows as the tile has room for, so it never
// needs a scroll bar. The board scales as one piece, so there the count
// stays the same. It changes in the one-column layout, where the tile's
// height follows the window.
function fitInstructionRows() {
    // One row with text in it, to measure the height of a row.
    if (instructionRows.length === 0) {
        instructionRows.push(
            instructionList.appendChild(document.createElement("li")),
        );
        renderInstructions();
    }
    const body = instructionList.parentElement;
    const style = getComputedStyle(body);
    const space =
        body.clientHeight -
        parseFloat(style.paddingTop) -
        parseFloat(style.paddingBottom);
    const rowHeight = instructionRows[0].getBoundingClientRect().height;
    const count = Math.max(1, Math.floor(space / rowHeight));
    while (instructionRows.length < count) {
        instructionRows.push(
            instructionList.appendChild(document.createElement("li")),
        );
    }
    while (instructionRows.length > count) {
        instructionRows.pop().remove();
    }
    renderInstructions();
}

// The bytes marked as PC and I, so the next frame can unmark them.
let markedBytes = [];

function renderMemory() {
    for (let n = 0; n < MEMORY_SIZE; n++) {
        if (memory[n] !== shownBytes[n]) {
            shownBytes[n] = memory[n];
            memoryBytes[n].textContent = hex(memory[n], 2);
        }
    }
    for (const span of markedBytes) {
        span.classList.remove("pc", "i");
    }
    const pcBytes = [pc[0], (pc[0] + 1) % MEMORY_SIZE].map(
        (n) => memoryBytes[n],
    );
    const iByte = memoryBytes[indexRegister[0]];
    pcBytes.forEach((span) => span.classList.add("pc"));
    iByte.classList.add("i");
    markedBytes = [...pcBytes, iByte];
}

function renderKeypad() {
    keyButtons.forEach((button, key) => {
        button.classList.toggle("pressed", keys[key] !== 0);
    });
}

// --- Controls ---

function updateButtons() {
    const loaded = currentRom !== null;
    runButton.disabled = !loaded;
    // U+FE0E asks for the text form of each symbol, not an emoji.
    runButton.textContent = paused ? "\u25B6\uFE0E" : "\u23F8\uFE0E";
    const label = paused ? "Run" : "Pause";
    runButton.setAttribute("aria-label", label);
    runButton.title = label;
    stepButton.disabled = !loaded || !paused;
    stepBackButton.disabled = !loaded || !paused || historyCount === 0;
    resetButton.disabled = !loaded;
    // The label stays "Mute", and aria-pressed says whether it is on.
    muteButton.textContent = muted ? "\u{1F507}\uFE0E" : "\u{1F50A}\uFE0E";
    muteButton.setAttribute("aria-pressed", muted);
}

runButton.addEventListener("click", () => {
    status.textContent = "";
    setPaused(!paused);
});

stepButton.addEventListener("click", () => {
    stepOnce();
    updateButtons();
    render();
});

stepBackButton.addEventListener("click", () => {
    restoreSnapshot();
    status.textContent = "";
    updateButtons();
    render();
});

resetButton.addEventListener("click", () => {
    loadRom(currentRom.bytes, currentRom.game);
});

// The next frame applies the change, since each frame sets the beep.
muteButton.addEventListener("click", () => {
    muted = !muted;
    try {
        localStorage.setItem("muted", muted);
    } catch {}
    updateButtons();
});

quirkList.addEventListener("change", () => {
    if (currentRom) {
        applyQuirks();
    }
});

// The choice is saved for the next visit. Saving fails when the browser
// blocks storage, and then the palette only lasts until the page closes.
paletteList.addEventListener("change", () => {
    document.documentElement.dataset.palette = paletteList.value;
    try {
        localStorage.setItem("palette", paletteList.value);
    } catch {}
    readPalette();
    drawDisplay();
});

gameList.addEventListener("change", async () => {
    romInput.value = "";
    if (gameList.value === "") {
        return;
    }
    const game = games[gameList.value];
    let bytes;
    try {
        const response = await load(`roms/${game.file}`);
        bytes = new Uint8Array(await response.arrayBuffer());
    } catch (error) {
        status.textContent = "could not load the game";
        console.error(error);
        // The list goes back to whatever is still running.
        gameList.value = currentRom?.game ? games.indexOf(currentRom.game) : "";
        return;
    }
    // Another game may have been chosen while this one loaded.
    if (games[gameList.value] !== game) {
        return;
    }
    about.textContent = `By ${game.authors.join(", ")}. ${game.description}`;
    gameControls.textContent = game.controls ?? "";
    // A long description may have been scrolled, so start at its top.
    about.parentElement.scrollTop = 0;
    gameQuirks.hidden = false;
    quirkList.value = "game";
    loadRom(bytes, game);
});

romInput.addEventListener("change", async () => {
    const file = romInput.files[0];
    if (file) {
        gameList.value = "";
        about.textContent = "";
        gameControls.textContent = "";
        gameQuirks.hidden = true;
        if (quirkList.value === "game") {
            quirkList.value = "0";
        }
        loadRom(new Uint8Array(await file.arrayBuffer()));
    }
});

// The events browsers count as a click, tap or key press. Choosing from
// a list is not one of them. A mouse counts on pointerdown, and a finger
// or pen on pointerup.
// https://developer.mozilla.org/en-US/docs/Web/Security/User_activation
for (const type of ["keydown", "pointerdown", "pointerup"]) {
    document.addEventListener(type, startAudio);
}

// A hidden tab stops requestAnimationFrame, which would leave a beep
// playing. The next frame turns it back on if it is still due.
document.addEventListener("visibilitychange", () => {
    if (document.hidden) {
        setBeep(false);
    }
});

// --- Keys ---

function setKey(key, pressed) {
    m._chip8_set_key(machine, key, pressed);
    renderKeypad();
}

// A focused list would take a game key as typing: S would jump to the
// next game starting with S. So a game key moves focus off the list
// and goes to the game instead. Arrow keys still move through the list.
document.addEventListener("keydown", (event) => {
    if (!(event.code in KEYS)) {
        return;
    }
    if (event.target instanceof HTMLSelectElement) {
        event.preventDefault();
        event.target.blur();
    }
    setKey(KEYS[event.code], true);
});

document.addEventListener("keyup", (event) => {
    if (event.code in KEYS) {
        setKey(KEYS[event.code], false);
    }
});

// Space and Enter work a focused key from the keyboard.
function isPressKey(event) {
    return event.key === " " || event.key === "Enter";
}

// Each on-screen key is held for as long as the finger, mouse, Space or
// Enter is. Pointer capture keeps a press on its key even if it slides
// off the button, and a key lets go if focus moves away while held.
keyButtons.forEach((button, key) => {
    button.addEventListener("pointerdown", (event) => {
        setKey(key, true);
        button.setPointerCapture(event.pointerId);
    });
    for (const type of ["pointerup", "pointercancel", "blur"]) {
        button.addEventListener(type, () => setKey(key, false));
    }
    button.addEventListener("keydown", (event) => {
        if (isPressKey(event) && !event.repeat) {
            setKey(key, true);
        }
    });
    button.addEventListener("keyup", (event) => {
        if (isPressKey(event)) {
            setKey(key, false);
        }
    });
});

// The font is in memory from the start, so the tiles have something
// to show before a ROM is chosen.
m._chip8_init(machine);
// The list shows the palette the page opened with. A saved name that no
// longer exists selects nothing, so the list falls back to the first.
paletteList.value = document.documentElement.dataset.palette ?? "endgame";
if (paletteList.selectedIndex === -1) {
    paletteList.selectedIndex = 0;
}
readPalette();
updateButtons();
fitInstructionRows();
render();
showProgramStart();
// Refits the instruction rows whenever their tile changes size.
new ResizeObserver(fitInstructionRows).observe(instructionList.parentElement);
// Everything has loaded, so the loading message goes.
status.textContent = "";
