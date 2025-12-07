#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>
#include <stdbool.h>

// --- CHIP-8 Constants ---
#define MEMORY_SIZE 4096
#define REGISTER_COUNT 16
#define STACK_SIZE 16
#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 32
#define PROGRAM_START_ADDRESS 0x200 // Programs load and start at address 512 decimal

// --- CPU State Structure ---
typedef struct
{
    // 4KB (4096 bytes) of main memory
    uint8_t memory[MEMORY_SIZE];

    // 16 General Purpose 8-bit registers (V0 to VF)
    uint8_t V[REGISTER_COUNT];

    // Index Register (16-bit)
    uint16_t I;

    // Program Counter (16-bit)
    uint16_t pc;

    // The Call Stack (16 levels of 16-bit addresses)
    uint16_t stack[STACK_SIZE];
    uint8_t sp; // Stack Pointer (points to the top of the stack)

    // Timers (8-bit)
    uint8_t delay_timer;
    uint8_t sound_timer;

    // Graphics (64 x 32 pixels)
    uint8_t graphics[SCREEN_WIDTH * SCREEN_HEIGHT];
    bool draw_flag;

    // 16-Key Hex Keypad State
    uint8_t keypad[16];

    // The current 16-bit Opcode being processed
    uint16_t opcode;

} Chip8;

// --- Function Declarations ---
void init_chip8(Chip8 *chip8);
void load_rom(Chip8 *chip8, const char *path);
void emulate_cycle(Chip8 *chip8);

#endif