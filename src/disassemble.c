#include "disassemble.h"
#include "opcode.h"

#include <stdio.h>

// Family 8 shares one layout, so only the name changes. Gaps are not
// instructions.
static const char *const family_8_names[16] = {
    [0x0] = "LD",  [0x1] = "OR",  [0x2] = "AND",  [0x3] = "XOR", [0x4] = "ADD",
    [0x5] = "SUB", [0x6] = "SHR", [0x7] = "SUBN", [0xE] = "SHL",
};

void chip8_disassemble(uint16_t opcode, char *text, size_t size) {
  struct opcode o = opcode_decode(opcode);

  switch (o.family) {
  case 0x0:
    if (opcode == 0x00E0) {
      snprintf(text, size, "CLS");
    } else if (opcode == 0x00EE) {
      snprintf(text, size, "RET");
    } else {
      snprintf(text, size, "SYS 0x%03X", o.nnn);
    }
    return;
  case 0x1:
    snprintf(text, size, "JP 0x%03X", o.nnn);
    return;
  case 0x2:
    snprintf(text, size, "CALL 0x%03X", o.nnn);
    return;
  case 0x3:
    snprintf(text, size, "SE V%X, 0x%02X", o.x, o.nn);
    return;
  case 0x4:
    snprintf(text, size, "SNE V%X, 0x%02X", o.x, o.nn);
    return;
  case 0x5:
    if (o.n == 0x0) {
      snprintf(text, size, "SE V%X, V%X", o.x, o.y);
      return;
    }
    break;
  case 0x6:
    snprintf(text, size, "LD V%X, 0x%02X", o.x, o.nn);
    return;
  case 0x7:
    snprintf(text, size, "ADD V%X, 0x%02X", o.x, o.nn);
    return;
  case 0x8:
    if (family_8_names[o.n] != NULL) {
      snprintf(text, size, "%s V%X, V%X", family_8_names[o.n], o.x, o.y);
      return;
    }
    break;
  case 0x9:
    if (o.n == 0x0) {
      snprintf(text, size, "SNE V%X, V%X", o.x, o.y);
      return;
    }
    break;
  case 0xA:
    snprintf(text, size, "LD I, 0x%03X", o.nnn);
    return;
  case 0xB:
    snprintf(text, size, "JP V0, 0x%03X", o.nnn);
    return;
  case 0xC:
    snprintf(text, size, "RND V%X, 0x%02X", o.x, o.nn);
    return;
  case 0xD:
    snprintf(text, size, "DRW V%X, V%X, %u", o.x, o.y, o.n);
    return;
  case 0xE:
    switch (o.nn) {
    case 0x9E:
      snprintf(text, size, "SKP V%X", o.x);
      return;
    case 0xA1:
      snprintf(text, size, "SKNP V%X", o.x);
      return;
    }
    break;
  case 0xF:
    switch (o.nn) {
    case 0x07:
      snprintf(text, size, "LD V%X, DT", o.x);
      return;
    case 0x0A:
      snprintf(text, size, "LD V%X, K", o.x);
      return;
    case 0x15:
      snprintf(text, size, "LD DT, V%X", o.x);
      return;
    case 0x18:
      snprintf(text, size, "LD ST, V%X", o.x);
      return;
    case 0x1E:
      snprintf(text, size, "ADD I, V%X", o.x);
      return;
    case 0x29:
      snprintf(text, size, "LD F, V%X", o.x);
      return;
    case 0x33:
      snprintf(text, size, "LD B, V%X", o.x);
      return;
    case 0x55:
      snprintf(text, size, "LD [I], V%X", o.x);
      return;
    case 0x65:
      snprintf(text, size, "LD V%X, [I]", o.x);
      return;
    }
    break;
  }

  snprintf(text, size, "DW 0x%04X", opcode);
}
