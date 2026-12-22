#ifndef CHIP8_H
#define CHIP8_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CHIP8_MEMORY_SIZE 4096
#define CHIP8_SCREEN_WIDTH 64
#define CHIP8_SCREEN_HEIGHT 32
#define CHIP8_REGISTER_COUNT 16
#define CHIP8_STACK_SIZE 16
#define CHIP8_KEY_COUNT 16

#define CHIP8_FONT_START 0x050
#define CHIP8_FONT_SIZE (16 * 5)

// CHIP8_OK must stay 0, so that zeroing the struct clears any error.
enum chip8_error {
  CHIP8_OK = 0,
  CHIP8_ERROR_STACK_OVERFLOW,  // 2NNN with a full stack.
  CHIP8_ERROR_STACK_UNDERFLOW, // 00EE with an empty stack.
  CHIP8_ERROR_UNKNOWN_OPCODE,  // An opcode that matches no instruction.
  CHIP8_ERROR_ROM_TOO_LARGE,   // A ROM that does not fit from 0x200 to 0xFFF.
};

// Behaviours that differ between CHIP-8 interpreters. Each flag is true when
// the quirk is active.
struct chip8_quirks {
  bool vf_reset;         // 8XY1, 8XY2, and 8XY3 set VF to 0.
  bool memory_increment; // FX55 and FX65 add X + 1 to I.
  bool display_wait;     // DXYN waits for the next frame before drawing.
  bool clipping;         // DXYN clips sprites at the screen edge, not wraps.
  bool shift_vx;         // 8XY6 and 8XYE shift VX in place, ignoring VY.
  bool jump_vx;          // BNNN adds VX, where X is the first digit of NNN.
};

enum chip8_platform {
  CHIP8_PLATFORM_COSMAC_VIP,
  CHIP8_PLATFORM_SUPERCHIP_MODERN,
  CHIP8_PLATFORM_SUPERCHIP_LEGACY,
  CHIP8_PLATFORM_XOCHIP,
};

struct chip8 {
  uint8_t memory[CHIP8_MEMORY_SIZE];

  uint8_t registers[CHIP8_REGISTER_COUNT];
  uint16_t i;
  uint16_t pc;
  uint16_t stack[CHIP8_STACK_SIZE];
  uint8_t sp;

  uint8_t delay_timer;
  uint8_t sound_timer;

  bool display[CHIP8_SCREEN_WIDTH * CHIP8_SCREEN_HEIGHT];
  bool keys[CHIP8_KEY_COUNT];

  bool waiting_for_release;
  uint8_t waiting_key;

  bool frame_started;

  uint32_t random_state;

  struct chip8_quirks quirks;
  enum chip8_error error;
};

// Applies the COSMAC VIP preset. Set c->quirks afterwards to change it.
void chip8_init(struct chip8 *c);

// Copies a ROM to 0x200. Call it after chip8_init, which clears memory. A ROM
// larger than 3584 bytes is not loaded and halts the machine.
enum chip8_error chip8_load_rom(struct chip8 *c, const uint8_t *rom,
                                size_t size);

// Sets the seed for CXNN. Call it after chip8_init. A seed of 0 is replaced
// with the default, which chip8_init also uses.
void chip8_seed(struct chip8 *c, uint32_t seed);

// Keys outside 0x0 to 0xF are ignored.
void chip8_set_key(struct chip8 *c, uint8_t key, bool pressed);

// Counts the delay and sound timers down by one and marks the start of a
// new frame. Call it once per 60 Hz frame from the frontend.
void chip8_tick(struct chip8 *c);

// Runs one instruction. If it fails, pc is left on the failing instruction.
// Once an error is set, the machine halts and every call returns that error.
enum chip8_error chip8_step(struct chip8 *c);

// Returns the quirk settings of a platform.
struct chip8_quirks chip8_quirks_for(enum chip8_platform platform);

#endif
