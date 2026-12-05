#include "chip8.h"

#include <stdint.h>

// The page reads display and keys as one byte per element.
static_assert(sizeof(bool) == 1);

// The machine the page runs. C reserves it, so JavaScript never needs to know
// the size of the struct.
static struct chip8 machine;

// Passed to the core functions, such as chip8_step(machine).
struct chip8 *web_machine(void) { return &machine; }

// chip8_quirks_for returns a struct, which JavaScript cannot receive directly.
void web_set_platform(enum chip8_platform platform) {
  machine.quirks = chip8_quirks_for(platform);
}

// Each function below returns the address of one field. The page wraps it in a
// typed array, which reads the field in place instead of copying it. C aligns
// each field to its type, as typed arrays require.

uint8_t *web_memory(void) { return machine.memory; }

uint8_t *web_registers(void) { return machine.registers; }

uint16_t *web_i(void) { return &machine.i; }

uint16_t *web_pc(void) { return &machine.pc; }

uint16_t *web_stack(void) { return machine.stack; }

uint8_t *web_sp(void) { return &machine.sp; }

uint8_t *web_delay_timer(void) { return &machine.delay_timer; }

uint8_t *web_sound_timer(void) { return &machine.sound_timer; }

bool *web_display(void) { return machine.display; }

bool *web_keys(void) { return machine.keys; }
