#pragma once

#include <cstdint>

class Chip8 {
    private:
        uint8_t memory[4096];
        uint8_t V[16];
        uint8_t gfx[64 * 32]; // Graphics system
        uint8_t delay_timer;
        //uint8_t sound_timer;
        //uint8_t keys[16];
        uint8_t sp;
        uint16_t pc;
        uint16_t stack[16];
        uint16_t I;
        uint16_t opcode;

    public:
        bool draw_flag;
        Chip8();
        void load_rom(const char* filename);
        void emulate_cycle();
        void draw(const int SCALE_FACTOR);

};
