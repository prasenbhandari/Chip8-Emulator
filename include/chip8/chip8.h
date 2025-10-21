#pragma once

#include <cstdint>

class Chip8 {
    private:
        uint8_t memory[4096];
        uint8_t V[16];
        uint8_t gfx[64 * 32]; // Graphics system
        uint8_t delay_timer;
        uint8_t sound_timer;
        uint8_t sp;
        uint16_t pc;
        uint16_t stack[16];
        uint16_t I;
        uint16_t opcode;
        int8_t key_wait_reg;   // -1 = not waiting, 0-15 = waiting for release on this key
        uint8_t key_wait_value; // The key value we're waiting to release

    public:
        uint8_t keys[16];
        Chip8();
        void load_rom(const char* filename);
        void emulate_cycle();
        void draw(const int SCALE_FACTOR);
        void update_timers();
        bool is_sound_playing() const; // Check if sound timer is active

};
