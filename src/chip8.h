#pragma once
#include <stdint.h>

typedef struct Chip8 {
  uint8_t memory[4096];
  uint16_t stack[16];
  uint8_t sp;
  uint8_t display[64 * 32];
  uint16_t pc;
  uint16_t i;
  uint8_t delay_timer;
  uint8_t sound_timer;
  uint8_t registers[16];
  uint8_t keypad[16];
} Chip8;

void chip8_init(Chip8 *chip8);
