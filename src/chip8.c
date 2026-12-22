#include "chip8.h"
#include "opcode.h"

#include <stdint.h>
#include <string.h>

#define PROGRAM_START 0x200

// Addresses are 12 bits wide, so they wrap around after 0xFFF. pc and i always
// hold a 12-bit address, so only arithmetic that can pass 0xFFF needs a mask.
#define ADDRESS_MASK 0xFFF

// The seed used until the frontend calls chip8_seed. Any value except 0 works:
// xorshift turns 0 into 0, so a state of 0 never changes.
#define DEFAULT_SEED 0x2545F491

static const uint8_t font[] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

static_assert(sizeof font == CHIP8_FONT_SIZE);

static void stack_push(struct chip8 *c) {
  if (c->sp >= CHIP8_STACK_SIZE) {
    c->error = CHIP8_ERROR_STACK_OVERFLOW;
    return;
  }
  c->stack[c->sp] = c->pc;
  c->sp++;
}

static uint16_t stack_pop(struct chip8 *c) {
  if (c->sp == 0) {
    c->error = CHIP8_ERROR_STACK_UNDERFLOW;
    return 0;
  }
  c->sp--;
  return c->stack[c->sp];
}

static void skip_next(struct chip8 *c) { c->pc = (c->pc + 2) & ADDRESS_MASK; }

static void repeat_instruction(struct chip8 *c) {
  c->pc = (c->pc - 2) & ADDRESS_MASK;
}

// xorshift32, from George Marsaglia's "Xorshift RNGs" (2003). The state lives
// in the struct, so a copy of the machine also copies its random sequence.
static uint8_t random_byte(struct chip8 *c) {
  uint32_t x = c->random_state;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  c->random_state = x;
  return x >> 24;
}

// --- Instructions ---

static void op_00e0(struct chip8 *c) {
  memset(c->display, 0, sizeof c->display);
}

static void op_00ee(struct chip8 *c) { c->pc = stack_pop(c); }

static void op_1nnn(struct chip8 *c, struct opcode o) { c->pc = o.nnn; }

static void op_2nnn(struct chip8 *c, struct opcode o) {
  stack_push(c);
  c->pc = o.nnn;
}

static void op_3xnn(struct chip8 *c, struct opcode o) {
  if (c->registers[o.x] == o.nn) {
    skip_next(c);
  }
}

static void op_4xnn(struct chip8 *c, struct opcode o) {
  if (c->registers[o.x] != o.nn) {
    skip_next(c);
  }
}

static void op_5xy0(struct chip8 *c, struct opcode o) {
  if (c->registers[o.x] == c->registers[o.y]) {
    skip_next(c);
  }
}

static void op_6xnn(struct chip8 *c, struct opcode o) {
  c->registers[o.x] = o.nn;
}

// Unlike 8XY4, 7XNN never sets the carry flag.
static void op_7xnn(struct chip8 *c, struct opcode o) {
  c->registers[o.x] += o.nn;
}

static void op_8xy0(struct chip8 *c, struct opcode o) {
  c->registers[o.x] = c->registers[o.y];
}

static void op_8xy1(struct chip8 *c, struct opcode o) {
  c->registers[o.x] |= c->registers[o.y];
  if (c->quirks.vf_reset) {
    c->registers[0xF] = 0;
  }
}

static void op_8xy2(struct chip8 *c, struct opcode o) {
  c->registers[o.x] &= c->registers[o.y];
  if (c->quirks.vf_reset) {
    c->registers[0xF] = 0;
  }
}

static void op_8xy3(struct chip8 *c, struct opcode o) {
  c->registers[o.x] ^= c->registers[o.y];
  if (c->quirks.vf_reset) {
    c->registers[0xF] = 0;
  }
}

// 8XY4 to 8XYE write VF last, so the flag wins when X is F. They also read
// VX and VY before writing, so the result is right when X equals Y.
static void op_8xy4(struct chip8 *c, struct opcode o) {
  uint16_t sum = c->registers[o.x] + c->registers[o.y];
  c->registers[o.x] = sum & 0xFF;
  c->registers[0xF] = sum > 0xFF;
}

static void op_8xy5(struct chip8 *c, struct opcode o) {
  uint8_t no_borrow = c->registers[o.x] >= c->registers[o.y];
  c->registers[o.x] -= c->registers[o.y];
  c->registers[0xF] = no_borrow;
}

static void op_8xy6(struct chip8 *c, struct opcode o) {
  uint8_t value = c->quirks.shift_vx ? c->registers[o.x] : c->registers[o.y];
  uint8_t shifted_out = value & 0x01;
  c->registers[o.x] = value >> 1;
  c->registers[0xF] = shifted_out;
}

static void op_8xy7(struct chip8 *c, struct opcode o) {
  uint8_t no_borrow = c->registers[o.y] >= c->registers[o.x];
  c->registers[o.x] = c->registers[o.y] - c->registers[o.x];
  c->registers[0xF] = no_borrow;
}

static void op_8xye(struct chip8 *c, struct opcode o) {
  uint8_t value = c->quirks.shift_vx ? c->registers[o.x] : c->registers[o.y];
  uint8_t shifted_out = (value & 0x80) >> 7;
  c->registers[o.x] = (uint8_t)(value << 1);
  c->registers[0xF] = shifted_out;
}

static void op_9xy0(struct chip8 *c, struct opcode o) {
  if (c->registers[o.x] != c->registers[o.y]) {
    skip_next(c);
  }
}

static void op_annn(struct chip8 *c, struct opcode o) { c->i = o.nnn; }

// BNNN: Jump to NNN plus V0. The jump_vx quirk adds VX instead, where X is the
// first digit of NNN.
static void op_bnnn(struct chip8 *c, struct opcode o) {
  uint8_t value = c->quirks.jump_vx ? c->registers[o.x] : c->registers[0x0];
  c->pc = (o.nnn + value) & ADDRESS_MASK;
}

static void op_cxnn(struct chip8 *c, struct opcode o) {
  c->registers[o.x] = random_byte(c) & o.nn;
}

// DXYN: Draw an N-byte sprite from memory at I to (VX, VY). VF is set to 1 if
// a lit pixel is turned off. The clipping quirk cuts sprites off at the screen
// edge; otherwise they wrap. The display_wait quirk waits for the next frame.
static void op_dxyn(struct chip8 *c, struct opcode o) {
  if (c->quirks.display_wait && !c->frame_started) {
    repeat_instruction(c);
    return;
  }
  uint8_t x = c->registers[o.x] % CHIP8_SCREEN_WIDTH;
  uint8_t y = c->registers[o.y] % CHIP8_SCREEN_HEIGHT;
  c->registers[0xF] = 0;
  for (uint8_t row = 0; row < o.n; row++) {
    uint8_t sprite = c->memory[(c->i + row) & ADDRESS_MASK];
    uint8_t py = y + row;
    if (py >= CHIP8_SCREEN_HEIGHT) {
      if (c->quirks.clipping) {
        break;
      }
      py %= CHIP8_SCREEN_HEIGHT;
    }
    for (uint8_t col = 0; col < 8; col++) {
      if ((sprite & (0x80 >> col)) == 0) {
        continue;
      }
      uint8_t px = x + col;
      if (px >= CHIP8_SCREEN_WIDTH) {
        if (c->quirks.clipping) {
          break;
        }
        px %= CHIP8_SCREEN_WIDTH;
      }
      bool *pixel = &c->display[py * CHIP8_SCREEN_WIDTH + px];
      if (*pixel) {
        c->registers[0xF] = 1;
      }
      *pixel = !*pixel;
    }
  }
  c->frame_started = false;
}

// EX9E and EXA1 use only the low 4 bits of VX, so a value above 0xF stays
// inside keys.
static void op_ex9e(struct chip8 *c, struct opcode o) {
  if (c->keys[c->registers[o.x] & 0xF]) {
    skip_next(c);
  }
}

static void op_exa1(struct chip8 *c, struct opcode o) {
  if (!c->keys[c->registers[o.x] & 0xF]) {
    skip_next(c);
  }
}

static void op_fx07(struct chip8 *c, struct opcode o) {
  c->registers[o.x] = c->delay_timer;
}

// FX0A: Wait for a key to be pressed and released, then store it in VX. Until
// then, pc is moved back so that the instruction runs again on the next step.
static void op_fx0a(struct chip8 *c, struct opcode o) {
  if (!c->waiting_for_release) {
    for (uint8_t k = 0; k < CHIP8_KEY_COUNT; k++) {
      if (c->keys[k]) {
        c->waiting_key = k;
        c->waiting_for_release = true;
        repeat_instruction(c);
        return;
      }
    }
    repeat_instruction(c);
    return;
  }

  if (c->keys[c->waiting_key]) {
    repeat_instruction(c);
    return;
  }

  c->registers[o.x] = c->waiting_key;
  c->waiting_for_release = false;
}

static void op_fx15(struct chip8 *c, struct opcode o) {
  c->delay_timer = c->registers[o.x];
}

static void op_fx18(struct chip8 *c, struct opcode o) {
  c->sound_timer = c->registers[o.x];
}

static void op_fx1e(struct chip8 *c, struct opcode o) {
  c->i = (c->i + c->registers[o.x]) & ADDRESS_MASK;
}

// FX29: Set I to the font character for the digit in VX.
static void op_fx29(struct chip8 *c, struct opcode o) {
  uint8_t digit = c->registers[o.x] & 0xF;
  c->i = CHIP8_FONT_START + 5 * digit;
}

// FX33: Store the decimal digits of VX at I, I + 1, and I + 2.
static void op_fx33(struct chip8 *c, struct opcode o) {
  uint8_t v = c->registers[o.x];
  c->memory[(c->i + 0) & ADDRESS_MASK] = v / 100;       // hundreds
  c->memory[(c->i + 1) & ADDRESS_MASK] = (v / 10) % 10; // tens
  c->memory[(c->i + 2) & ADDRESS_MASK] = v % 10;        // ones
}

// FX55: Store V0 through VX in memory starting at I. The memory_increment quirk
// adds X + 1 to I afterwards.
static void op_fx55(struct chip8 *c, struct opcode o) {
  for (uint8_t r = 0; r <= o.x; r++) {
    c->memory[(c->i + r) & ADDRESS_MASK] = c->registers[r];
  }
  if (c->quirks.memory_increment) {
    c->i = (c->i + o.x + 1) & ADDRESS_MASK;
  }
}

// FX65: Load V0 through VX from memory starting at I. The memory_increment
// quirk adds X + 1 to I afterwards.
static void op_fx65(struct chip8 *c, struct opcode o) {
  for (uint8_t r = 0; r <= o.x; r++) {
    c->registers[r] = c->memory[(c->i + r) & ADDRESS_MASK];
  }
  if (c->quirks.memory_increment) {
    c->i = (c->i + o.x + 1) & ADDRESS_MASK;
  }
}

// --- Decoding ---

// Families 0, 8, E, and F hold several instructions each.

static void decode_0(struct chip8 *c, struct opcode o) {
  switch (o.opcode) {
  case 0x00E0:
    op_00e0(c);
    break;
  case 0x00EE:
    op_00ee(c);
    break;
  default:
    c->error = CHIP8_ERROR_UNKNOWN_OPCODE;
    break;
  }
}

static void decode_8(struct chip8 *c, struct opcode o) {
  switch (o.n) {
  case 0x0:
    op_8xy0(c, o);
    break;
  case 0x1:
    op_8xy1(c, o);
    break;
  case 0x2:
    op_8xy2(c, o);
    break;
  case 0x3:
    op_8xy3(c, o);
    break;
  case 0x4:
    op_8xy4(c, o);
    break;
  case 0x5:
    op_8xy5(c, o);
    break;
  case 0x6:
    op_8xy6(c, o);
    break;
  case 0x7:
    op_8xy7(c, o);
    break;
  case 0xE:
    op_8xye(c, o);
    break;
  default:
    c->error = CHIP8_ERROR_UNKNOWN_OPCODE;
    break;
  }
}

static void decode_e(struct chip8 *c, struct opcode o) {
  switch (o.nn) {
  case 0x9E:
    op_ex9e(c, o);
    break;
  case 0xA1:
    op_exa1(c, o);
    break;
  default:
    c->error = CHIP8_ERROR_UNKNOWN_OPCODE;
    break;
  }
}

static void decode_f(struct chip8 *c, struct opcode o) {
  switch (o.nn) {
  case 0x07:
    op_fx07(c, o);
    break;
  case 0x0A:
    op_fx0a(c, o);
    break;
  case 0x15:
    op_fx15(c, o);
    break;
  case 0x18:
    op_fx18(c, o);
    break;
  case 0x1E:
    op_fx1e(c, o);
    break;
  case 0x29:
    op_fx29(c, o);
    break;
  case 0x33:
    op_fx33(c, o);
    break;
  case 0x55:
    op_fx55(c, o);
    break;
  case 0x65:
    op_fx65(c, o);
    break;
  default:
    c->error = CHIP8_ERROR_UNKNOWN_OPCODE;
    break;
  }
}

static void decode(struct chip8 *c, uint16_t raw) {
  struct opcode o = opcode_decode(raw);

  switch (o.family) {
  case 0x0:
    decode_0(c, o);
    break;
  case 0x1:
    op_1nnn(c, o);
    break;
  case 0x2:
    op_2nnn(c, o);
    break;
  case 0x3:
    op_3xnn(c, o);
    break;
  case 0x4:
    op_4xnn(c, o);
    break;
  case 0x5:
    if (o.n != 0x0) {
      c->error = CHIP8_ERROR_UNKNOWN_OPCODE;
      break;
    }
    op_5xy0(c, o);
    break;
  case 0x6:
    op_6xnn(c, o);
    break;
  case 0x7:
    op_7xnn(c, o);
    break;
  case 0x8:
    decode_8(c, o);
    break;
  case 0x9:
    if (o.n != 0x0) {
      c->error = CHIP8_ERROR_UNKNOWN_OPCODE;
      break;
    }
    op_9xy0(c, o);
    break;
  case 0xA:
    op_annn(c, o);
    break;
  case 0xB:
    op_bnnn(c, o);
    break;
  case 0xC:
    op_cxnn(c, o);
    break;
  case 0xD:
    op_dxyn(c, o);
    break;
  case 0xE:
    decode_e(c, o);
    break;
  case 0xF:
    decode_f(c, o);
    break;
  default:
    c->error = CHIP8_ERROR_UNKNOWN_OPCODE;
    break;
  }
}

// pc moves on before the instruction runs, so jumps and calls can overwrite
// it.
static uint16_t fetch(struct chip8 *c) {
  uint8_t high = c->memory[c->pc];
  uint8_t low = c->memory[(c->pc + 1) & ADDRESS_MASK];
  c->pc = (c->pc + 2) & ADDRESS_MASK;
  return (high << 8) | low;
}

// --- Public API ---

// Preset values come from the CHIP-8 database, Gulrak's opcode table, and
// the Timendus test suite. Flags a preset leaves out are false.
struct chip8_quirks chip8_quirks_for(enum chip8_platform platform) {
  switch (platform) {
  case CHIP8_PLATFORM_COSMAC_VIP:
    break;
  case CHIP8_PLATFORM_SUPERCHIP_MODERN:
    return (struct chip8_quirks){
        .clipping = true,
        .shift_vx = true,
        .jump_vx = true,
    };
  case CHIP8_PLATFORM_SUPERCHIP_LEGACY:
    return (struct chip8_quirks){
        .display_wait = true,
        .clipping = true,
        .shift_vx = true,
        .jump_vx = true,
    };
  case CHIP8_PLATFORM_XOCHIP:
    return (struct chip8_quirks){
        .memory_increment = true,
    };
  }

  // The COSMAC VIP, which is also the fallback for a value outside the
  // enum.
  return (struct chip8_quirks){
      .vf_reset = true,
      .memory_increment = true,
      .display_wait = true,
      .clipping = true,
  };
}

void chip8_init(struct chip8 *c) {
  memset(c, 0, sizeof *c);
  c->random_state = DEFAULT_SEED;
  c->pc = PROGRAM_START;
  memcpy(&c->memory[CHIP8_FONT_START], font, sizeof font);
  c->quirks = chip8_quirks_for(CHIP8_PLATFORM_COSMAC_VIP);
}

void chip8_seed(struct chip8 *c, uint32_t seed) {
  c->random_state = seed != 0 ? seed : DEFAULT_SEED;
}

enum chip8_error chip8_load_rom(struct chip8 *c, const uint8_t *rom,
                                size_t size) {
  if (size > CHIP8_MEMORY_SIZE - PROGRAM_START) {
    c->error = CHIP8_ERROR_ROM_TOO_LARGE;
    return c->error;
  }
  memcpy(&c->memory[PROGRAM_START], rom, size);
  return CHIP8_OK;
}

void chip8_set_key(struct chip8 *c, uint8_t key, bool pressed) {
  if (key >= CHIP8_KEY_COUNT) {
    return;
  }
  c->keys[key] = pressed;
}

void chip8_tick(struct chip8 *c) {
  if (c->delay_timer > 0) {
    c->delay_timer--;
  }
  if (c->sound_timer > 0) {
    c->sound_timer--;
  }
  c->frame_started = true;
}

enum chip8_error chip8_step(struct chip8 *c) {
  if (c->error != CHIP8_OK) {
    return c->error;
  }
  uint16_t start = c->pc;
  uint16_t raw = fetch(c);
  decode(c, raw);
  // A failing instruction changes nothing else, so restoring pc leaves the
  // machine as it was just before that instruction.
  if (c->error != CHIP8_OK) {
    c->pc = start;
  }
  return c->error;
}
