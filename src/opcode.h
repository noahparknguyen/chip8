#ifndef OPCODE_H
#define OPCODE_H

// Internal to the core. The emulator and the disassembler both use it, so the
// fields of an opcode are worked out in one place.

#include <stdint.h>

struct opcode {
  uint16_t opcode;
  uint16_t nnn;
  uint8_t nn;
  uint8_t x;
  uint8_t y;
  uint8_t n;
  uint8_t family;
};

static inline struct opcode opcode_decode(uint16_t raw) {
  return (struct opcode){
      .opcode = raw,
      .nnn = raw & 0x0FFF,
      .nn = raw & 0x00FF,
      .x = (raw >> 8) & 0x0F,
      .y = (raw >> 4) & 0x0F,
      .n = raw & 0x000F,
      .family = (raw >> 12) & 0x0F,
  };
}

#endif
