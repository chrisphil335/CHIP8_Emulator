#include "chip8.h"

#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[])
{
    if(argc != 2)
    {
        printf("Invalid user argument!\n");
        return 0;
    }

    Chip8 chip8;
    init_chip8(&chip8);

    load_rom(&chip8, argv[1]);
    printf("ROM loaded successfully!\n");

    return 0;
}