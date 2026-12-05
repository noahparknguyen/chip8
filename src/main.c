#include "chip8.h"

#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// About 700 instructions a second, spread over 60 frames.
#define STEPS_PER_FRAME 11
#define NANOSECONDS_PER_SECOND 1000000000L
#define NANOSECONDS_PER_FRAME (NANOSECONDS_PER_SECOND / 60)

// Terminal escape codes. Each starts with the escape character, \x1b.
#define CLEAR_SCREEN "\x1b[2J"
#define CURSOR_HOME "\x1b[H"
#define HIDE_CURSOR "\x1b[?25l"
#define SHOW_CURSOR "\x1b[?25h"

// Cleared by the Ctrl+C handler. A signal handler can interrupt the program at
// any point, so the only variable it may safely write is a volatile
// sig_atomic_t.
static volatile sig_atomic_t running = 1;

static void stop_running(int signal_number) {
  (void)signal_number;
  running = 0;
}

static const char *error_message(enum chip8_error error) {
  switch (error) {
  case CHIP8_OK:
    return "no error";
  case CHIP8_ERROR_STACK_OVERFLOW:
    return "stack overflow";
  case CHIP8_ERROR_STACK_UNDERFLOW:
    return "stack underflow";
  case CHIP8_ERROR_UNKNOWN_OPCODE:
    return "unknown opcode";
  case CHIP8_ERROR_ROM_TOO_LARGE:
    return "ROM too large";
  }
  return "unknown error";
}

// Each pixel is two characters wide, because terminal characters are about
// twice as tall as they are wide. The frame is built in one buffer and written
// at once, so the terminal never shows a half-drawn frame.
static void draw_display(const struct chip8 *c) {
  static char frame[CHIP8_SCREEN_HEIGHT * (CHIP8_SCREEN_WIDTH * 2 + 1)];
  size_t length = 0;
  for (int y = 0; y < CHIP8_SCREEN_HEIGHT; y++) {
    for (int x = 0; x < CHIP8_SCREEN_WIDTH; x++) {
      char pixel = c->display[y * CHIP8_SCREEN_WIDTH + x] ? '#' : ' ';
      frame[length++] = pixel;
      frame[length++] = pixel;
    }
    frame[length++] = '\n';
  }
  fputs(CURSOR_HOME, stdout);
  fwrite(frame, 1, length, stdout);
  fflush(stdout);
}

// Sleeps until an absolute time. Aiming at fixed points in time, rather than
// sleeping a fixed amount, stops small delays from adding up.
static void sleep_until_next_frame(struct timespec *next_frame) {
  next_frame->tv_nsec += NANOSECONDS_PER_FRAME;
  if (next_frame->tv_nsec >= NANOSECONDS_PER_SECOND) {
    next_frame->tv_nsec -= NANOSECONDS_PER_SECOND;
    next_frame->tv_sec++;
  }
  clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, next_frame, NULL);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s ROM\n", argv[0]);
    return EXIT_FAILURE;
  }
  const char *path = argv[1];

  FILE *file = fopen(path, "rb");
  if (file == NULL) {
    perror(path);
    return EXIT_FAILURE;
  }

  // Larger than any valid ROM, so an oversized ROM is rejected by the loader
  // instead of being cut off here.
  uint8_t rom[CHIP8_MEMORY_SIZE];
  size_t size = fread(rom, 1, sizeof rom, file);
  if (ferror(file)) {
    fprintf(stderr, "%s: could not read the file\n", path);
    fclose(file);
    return EXIT_FAILURE;
  }
  fclose(file);

  struct chip8 c;
  chip8_init(&c);
  chip8_seed(&c, (uint32_t)time(NULL));
  if (chip8_load_rom(&c, rom, size) != CHIP8_OK) {
    fprintf(stderr, "%s: %s\n", path, error_message(c.error));
    return EXIT_FAILURE;
  }

  signal(SIGINT, stop_running);
  fputs(CLEAR_SCREEN HIDE_CURSOR, stdout);

  struct timespec next_frame;
  clock_gettime(CLOCK_MONOTONIC, &next_frame);
  uint16_t error_address = 0;
  bool was_playing = false;

  while (running && c.error == CHIP8_OK) {
    for (int step = 0; step < STEPS_PER_FRAME; step++) {
      // Saved first, because a failing instruction may already have changed pc.
      error_address = c.pc;
      if (chip8_step(&c) != CHIP8_OK) {
        break;
      }
    }

    // The terminal bell is one short beep, so it rings once when a sound
    // starts. This runs before chip8_tick, which may end a short sound at once.
    bool playing = c.sound_timer > 0;
    if (playing && !was_playing) {
      putchar('\a');
    }
    was_playing = playing;

    chip8_tick(&c);
    draw_display(&c);
    sleep_until_next_frame(&next_frame);
  }

  fputs(SHOW_CURSOR, stdout);
  if (c.error != CHIP8_OK) {
    fprintf(stderr, "%s at 0x%03X\n", error_message(c.error), error_address);
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
