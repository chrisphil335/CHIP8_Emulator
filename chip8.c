#include "chip8.h" // For the Chip8 struct definition

#include <stdio.h> // For file operations
#include <stdlib.h> // For exit()
#include <string.h> // For memset and memcpy (or equivalent functions)

// Static Font Set (5 bytes per character, 16 characters total = 80 bytes)
static uint8_t chip8_fontset[80] =
{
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
    0xF0, 0x80, 0xF0, 0x80, 0x80, // F
};


void init_chip8(Chip8 *chip8)
{
    memset(chip8 -> memory, 0, MEMORY_SIZE);
    memset(chip8 -> V, 0, REGISTER_COUNT);
    memset(chip8 -> stack, 0, STACK_SIZE);
    memset(chip8 -> graphics, 0, SCREEN_WIDTH * SCREEN_HEIGHT);

    chip8 -> I = 0;
    chip8 -> sp = 0;
    chip8 -> delay_timer = 0;
    chip8 -> sound_timer = 0;

    chip8 -> pc = PROGRAM_START_ADDRESS;

    memcpy(chip8 -> memory, chip8_fontset, 80);
}


void load_rom(Chip8 *chip8, const char *path)
{
    FILE *file = fopen(path, "rb");
    if(file == NULL)
    {
        printf("Error: no file detected!\n");
        exit(EXIT_FAILURE);
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if(file_size > MEMORY_SIZE - PROGRAM_START_ADDRESS)
    {
        printf("Error: rom is too large!\n");
        exit(EXIT_FAILURE);
    }

    fread(chip8 -> memory + PROGRAM_START_ADDRESS, file_size, 1, file);

    fclose(file);
}


void emulate_cycle(Chip8 *chip8)
{
    chip8 -> opcode = chip8 -> memory[chip8 -> pc] << 8 | chip8 -> memory[chip8 -> pc + 1];

    // Helper variables
    uint16_t NNN = chip8 -> opcode & 0x0FFF; // 12-bit address
    uint16_t NN = chip8 -> opcode & 0x00FF; // 8-bit constant
    uint8_t X = (chip8 -> opcode & 0x0F00) >> 8; // 4-bit Vx register index
    uint8_t Y = (chip8 -> opcode & 0x00F0) >> 4; // 4-bit Vy register index

    switch(chip8 -> opcode & 0xF000) // Extract the first nibble (0xN000)
    {
        case 0x0000: // Opcode class 0x0...
            // Use the last byte (0x00XX) to determine the instruction
            switch(chip8 -> opcode & 0x00FF)
            {
                case 0xE0: // 0x00E0: CLS - Clear Screen
                    // ACTION: Zero out the entire graphics array (using memset)
                    memset(chip8 -> graphics, 0, SCREEN_WIDTH * SCREEN_HEIGHT);
                    chip8 -> draw_flag = true;
                    chip8 -> pc += 2;
                    break;

                case 0xEE: // 0x00EE: RET - Return from subroutine
                    // ACTION: Decrement SP, then set PC to the address stored on the stack
                    chip8 -> sp -= 1;
                    chip8 -> pc = chip8 -> stack[chip8 -> sp];
                    break;

                default:
                    printf("Unknown 0x0 opcode: 0x%X\n", chip8 -> opcode);
            }
            break;
        
        case 0x1000: // 0x1NNN: JP addr - Jump to address NNN
            chip8 -> pc = NNN;
            break;

        case 0x2000: // 0x2NNN: CALL addr - Call subroutine at NNN
            // ACTION 1: Push the current PC onto the stack.
            chip8 -> stack[chip8 -> sp] = chip8 -> pc;
            // ACTION 2: Increment the Stack Pointer.
            chip8 -> sp += 1;
            // ACTION 3: Set PC to the subroutine address.
            chip8 -> pc = NNN;
            break;
        
        
            // Add more cases

        default:
            printf("Unknown opcode 0x%X\n", chip8 -> opcode);
    }

}