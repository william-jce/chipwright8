#include "chip8.h"
#include <stddef.h>
#include <string.h>

static inline uint8_t get_x(uint16_t instruction) {
  return (instruction >> 8) & 0xF;
}

static inline uint8_t get_y(uint16_t instruction) {
  return (instruction >> 4) & 0xF;
}

static inline uint8_t get_n(uint16_t instruction) { return instruction & 0xF; }

static inline uint8_t get_nn(uint16_t instruction) {
  return instruction & 0xFF;
}

static inline uint16_t get_nnn(uint16_t instruction) {
  return instruction & 0xFFF;
}

static bool draw(Chip8 *chip8, uint16_t instruction) {
  const size_t height = get_n(instruction);
  if (chip8->i > sizeof(chip8->memory) - height) {
    return false;
  }
  const uint8_t x_coord = chip8->registers[get_x(instruction)] & 63;
  const uint8_t y_coord = chip8->registers[get_y(instruction)] & 31;
  chip8->registers[0xF] = 0;

  for (size_t row = 0; row < height && y_coord + row < 32; row++) {
    const uint8_t sprite_byte = chip8->memory[chip8->i + row];
    for (size_t col = 0; col < 8 && x_coord + col < 64; col++) {
      const size_t display_idx = (row + y_coord) * 64 + (col + x_coord);
      if (sprite_byte & (0x80 >> col)) {
        if (chip8->display[display_idx] == 1) {
          chip8->registers[0xF] = 1;
        }
        chip8->display[display_idx] ^= 1;
      }
    }
  }

  return true;
}

void chip8_init(Chip8 *chip8) {
  memset(chip8, 0, sizeof(*chip8));
  chip8->pc = 0x200;

  static const uint8_t font[80] = {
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
  memcpy(&chip8->memory[0x50], font, sizeof(font));
}

static bool fetch(Chip8 *chip8, uint16_t *instruction) {
  if (chip8->pc > sizeof(chip8->memory) - 2) {
    return false;
  }
  *instruction =
      (chip8->memory[chip8->pc] << 8) | (chip8->memory[chip8->pc + 1]);
  chip8->pc += 2;

  return true;
}

static bool execute(Chip8 *chip8, uint16_t instruction) {
  switch (instruction >> 12) {
  case 0x0:
    switch (get_nnn(instruction)) {
    case 0x0E0:
      memset(chip8->display, 0, sizeof(chip8->display));
      break;
    default:
      return false;
    }
    break;
  case 0x1:
    chip8->pc = get_nnn(instruction);
    break;
  case 0x6:
    chip8->registers[get_x(instruction)] = get_nn(instruction);
    break;
  case 0x7:
    chip8->registers[get_x(instruction)] += get_nn(instruction);
    break;
  case 0xA:
    chip8->i = get_nnn(instruction);
    break;
  case 0xD:
    return draw(chip8, instruction);
  default:
    return false;
  }

  return true;
}
