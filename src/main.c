#include "chip8.h"

#include <stddef.h>
#include <stdio.h>

static void print_memory(const struct chip8 *c, size_t start, size_t count) {
  for (size_t offset = 0; offset < count; offset++) {
    size_t address = start + offset;
    printf("0x%03zX: 0x%02X\n", address, c->memory[address]);
  }
}

int main(void) {
  struct chip8 c;
  chip8_init(&c);
  print_memory(&c, CHIP8_FONT_START, CHIP8_FONT_SIZE);
  return 0;
}
