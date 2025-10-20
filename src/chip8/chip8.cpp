#include <iostream>
#include <fstream>
#include <raylib.h>
#include "chip8.h"



Chip8::Chip8(){
    pc = 0x200; // Program counter starts at 0x200
    I = 0;      // Reset index register
    sp = 0;     // Reset stack pointer

    // Clear display
    for(int i = 0; i < 64 * 32; ++i)
        gfx[i] = 0;

    // Clear stack
    for(int i = 0; i < 16; ++i)
        stack[i] = 0;

    // Clear registers V0-VF
    for(int i = 0; i < 16; ++i)
        V[i] = 0;

    // Clear memory
    for(int i = 0; i < 4096; ++i)
        memory[i] = 0;

    // Reset timers
    delay_timer = 0;
    //sound_timer = 0;

    // Load fontset
    uint8_t chip8_fontset[80] =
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
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    for(int i = 0; i < 80; i++){
        memory[0x50 + i] = chip8_fontset[i];
    }

    draw_flag = false;
}


void Chip8::load_rom(const char* filename){
    std::cout << "Loading ROM: " << filename << std::endl;

    std::ifstream rom(filename, std::ios::binary);
    if (!rom.is_open()) {
        std::cerr << "Failed to open ROM" << std::endl;
        return;
    }

    char byte;
    int i = 0;

    while(rom.get(byte) && (0x200 + i) < 4096){
        memory[0x200 + i] = static_cast<uint8_t>(byte);
        i++;
    }

    rom.close();

    // std::cout << "ROM loaded, size: " << i << " bytes" << std::endl;
    //
    // for(int j = 0; j < i; j++){
    //     std::cout << static_cast<int>(memory[0x200 + j]) << " ";
    // }
}

void Chip8::emulate_cycle(){
    // Fetch Opcode
    opcode = memory[pc] << 8 | memory[pc + 1];

    switch(opcode & 0xF000){
        case 0x0000:
            switch(opcode & 0x00FF){
                case 0x00E0: // 00E0: Clears the screen
                    for(int i = 0; i < 64 * 32; ++i)
                        gfx[i] = 0;
                    draw_flag = true;
                    pc += 2;
                    break;
            }
            break;

        case 0x1000: { // 1NNN: Jump to address NNN
            pc = opcode & 0x0FFF;
            break;
        }

        case 0x6000: { // 6XNN: Set VX = NN
            uint8_t reg = (opcode & 0x0F00) >> 8;
            uint8_t value = opcode & 0x00FF;
            V[reg] = value;
            pc += 2;
            break;
        }

        case 0xA000: { // ANNN: Set I = NNN
            I = opcode & 0x0FFF;
            pc += 2;
            break;
        }

        case 0xD000: { // DXYN: Draw sprite at (VX, VY) with width 8 pixels and height N pixels}
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t y = (opcode & 0x00F0) >> 4;
            uint8_t n = (opcode & 0x000F);

            uint8_t x_cord = V[x];
            uint8_t y_cord = V[y];

            V[0xF] = 0;

            for(int row = 0; row < n; row++){
                uint8_t sprite_byte = memory[I + row];
                for(int col = 0; col < 8; col++){
                    if (sprite_byte & (0x80 >> col)) {
                        int pixel_x = (x_cord + col) % 64;
                        int pixel_y = (y_cord + row) % 32;
                        int screen_index = pixel_x + (pixel_y * 64);

                        if (gfx[screen_index] == 1) {
                            V[0xF] = 1;
                        }

                        gfx[screen_index] ^= 1;
                    }
                }
            }

            draw_flag = true;

            pc += 2;
            break;
        }
    }
}


void Chip8::draw(const int SCALE_FACTOR){   

    for(int y = 0; y < 32; y++){
        for(int x = 0; x < 64; x++){
            if(gfx[x + (y * 64)] == 1){
                DrawRectangle(x * SCALE_FACTOR, y * SCALE_FACTOR, SCALE_FACTOR, SCALE_FACTOR, WHITE);
            }
        }
    }
}