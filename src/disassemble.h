#ifndef DISASSEMBLE_H
#define DISASSEMBLE_H

#include <stddef.h>
#include <stdint.h>

// Writes an opcode as an instruction, such as "LD V3, 0x42", using the
// mnemonics from Cowgod's Chip-8 Technical Reference. An opcode that is not an
// instruction is written as data, such as "DW 0xFFFF". Text that does not fit
// in size bytes is cut short.
void chip8_disassemble(uint16_t opcode, char *text, size_t size);

#endif
