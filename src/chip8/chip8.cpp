#include <cstdint>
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

    for (int i = 0; i < 16; i++){
        keys[i] = 0;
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

                case 0x00EE: // 00EE: Return from subroutine
                    if(sp > 0){
                        sp--;
                        pc = stack[sp];
                        pc += 2;
                    } else {
                        std::cerr << "Stack underflow!" << std::endl;
                        pc += 2;
                    }
                    break;
            }
            break;

        case 0x1000: { // 1NNN: Jump to address NNN
            pc = opcode & 0x0FFF;
            break;
        }

        case 0x2000: { // 2NNN: Call subroutine at NNN
            if(sp < 16){
                stack[sp] = pc;
                sp++;
                pc = opcode & 0x0FFF;
            } else {
                std::cerr << "Stack overflow!" << std::endl;
                pc += 2;
            }
            break;
        }

        case 0x3000: { // 3XNN: Skip next instruction if VX = NN
            uint8_t reg = (opcode & 0x0F00) >> 8;

            if(V[reg] == (opcode & 0x00FF)){
                pc += 4;
            }else {
                pc+= 2;
            }
            break;
        }

        case 0x4000: { // 4XNN: Skip next instruction if VX != NN
            uint8_t reg = (opcode & 0x0F00) >> 8;

            if(V[reg] != (opcode & 0x00FF)){
                pc += 4;
            }else {
                pc += 2;
            }
            break;
        }

        case 0x5000: { // 5XY0: Skip next instruction if VX = VY
            uint8_t reg_x = (opcode & 0x0F00) >> 8;
            uint8_t reg_y = (opcode & 0x00F0) >> 4;

            if(V[reg_x] == V[reg_y]){
                pc += 4;
            }else {
                pc += 2;
            }
            break;
        }

        case 0x6000: { // 6XNN: Set VX = NN
            uint8_t reg = (opcode & 0x0F00) >> 8;
            uint8_t value = opcode & 0x00FF;
            V[reg] = value;
            pc += 2;
            break;
        }

        case 0x7000: { // 7XNN: Set VX = VX + NN
            uint8_t reg = (opcode & 0x0F00) >> 8;
            uint8_t value = opcode & 0x00FF;
            V[reg] += value;
            pc += 2;
            break;
        }

        case 0x8000: {
            // Extract X and Y once for all 0x8000 instructions
            uint8_t reg_x = (opcode & 0x0F00) >> 8;
            uint8_t reg_y = (opcode & 0x00F0) >> 4;

            switch (opcode & 0x000F){
                case 0x0000: // 8XY0: Set VX = VY
                    V[reg_x] = V[reg_y];
                    pc += 2;
                    break;

                case 0x0001: // 8XY1: Set VX = VX OR VY
                    V[reg_x] = V[reg_x] | V[reg_y];
                    pc += 2;
                    break;

                case 0x0002: // 8XY2: Set VX = VX AND VY
                    V[reg_x] = V[reg_x] & V[reg_y];
                    pc += 2;
                    break;

                case 0x0003: // 8XY3: Set VX = VX XOR VY
                    V[reg_x] = V[reg_x] ^ V[reg_y];
                    pc += 2;
                    break;

                case 0x0004: { // 8XY4: Set VX = VX + VY, set VF = carry
                    uint8_t vx = V[reg_x];
                    uint8_t vy = V[reg_y];
                    uint16_t sum = vx + vy;
                    V[reg_x] = sum & 0xFF;
                    V[0xF] = (sum > 255) ? 1 : 0;
                    pc += 2;
                    break;
                }
                
                case 0x0005: { // 8XY5: Set VX = VX - VY, set VF = NOT borrow
                    uint8_t vx = V[reg_x];
                    uint8_t vy = V[reg_y];
                    uint8_t result = vx - vy;
                    V[reg_x] = result;
                    V[0xF] = (vx >= vy) ? 1 : 0;
                    pc += 2;
                    break;
                }

                case 0x0006: { // 8XY6: Set VX = VX SHR 1
                    uint8_t vx = V[reg_x];
                    V[reg_x] = vx >> 1;
                    V[0xF] = vx & 0x1;
                    pc += 2;
                    break;
                }

                case 0x0007: { // 8XY7: Set VX = VY - VX, set VF = NOT borrow
                    uint8_t vx = V[reg_x];
                    uint8_t vy = V[reg_y];
                    uint8_t result = vy - vx;
                    V[reg_x] = result;
                    V[0xF] = (vy >= vx) ? 1 : 0;
                    pc += 2;
                    break;
                }

                case 0x000E: { // 8XYE: Set VX = VX SHL 1
                    uint8_t vx = V[reg_x];
                    V[reg_x] = vx << 1;
                    V[0xF] = (vx & 0x80) >> 7;
                    pc += 2;
                    break;
                }
            }
            break;
        }

        case 0x9000: { // 9XY0: Skip next instruction if VX != VY
            uint8_t reg_x = (opcode & 0x0F00) >> 8;
            uint8_t reg_y = (opcode & 0x00F0) >> 4;

            if(V[reg_x] != V[reg_y]){
                pc += 4;
            }else {
                pc += 2;
            }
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

        case 0xE000: {
            uint8_t reg = (opcode & 0x0F00) >> 8;

            switch (opcode & 0x00FF){
                case 0x009E: { // EX9E: Skip next instruction if key with the value of VX is pressed 
                    if (keys[V[reg]] != 0){
                        pc += 4;
                    } else {
                        pc += 2;
                    }
                    break;

                }

                case 0x00A1: { // EXA1: Skip next instruction if key with the value of VX is not pressed
                    if (keys[V[reg]] == 0){
                        pc += 4;
                    } else {
                        pc += 2;
                    }
                    break;
                }
            }
            break;
        }

        case 0xF000: {
            uint8_t reg = (opcode & 0x0F00) >> 8;
            switch(opcode & 0x00FF){
                case 0x000A: { // FX0A: Wait for key press, store the value of the key in VX
                    bool key_pressed = false;
                    for (int i = 0; i < 16; ++i) {
                        if (keys[i] != 0) {
                            V[reg] = i;
                            key_pressed = true;
                            break;
                        }
                    }
                    // If no key is pressed, return without advancing the pc
                    if (!key_pressed) {
                        return;
                    }
                    pc += 2;
                    break;
                }

                case 0x001E: { // Set I = I + VX
                    I += V[reg];
                    pc += 2;
                    break;
                }

                case 0x0033: { // FX33: Store BCD representation of VX in memory location I, I+1, I+2
                    uint8_t value = V[reg];
                    memory[I]     = value / 100;              // Hundreds place
                    memory[I + 1] = (value / 10) % 10;        // Tens place
                    memory[I + 2] = value % 10;               // Units place
                    pc += 2;
                    break;
                }

                case 0x0055: { // FX55: Store registers V0 through VX in memory starting at location I
                    for (int i = 0; i <= reg; ++i) {
                        memory[I + i] = V[i];
                    }
                    pc += 2;
                    break;
                }

                case 0x0065: { // FX65: Read registers V0 through VX from memory starting at location I
                    for (int i = 0; i <= reg; ++i) {
                        V[i] = memory[I + i];
                    }
                    pc += 2;
                    break;
                }
            }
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
