#include <iostream>
#include <thread>
#include <raylib.h>
#include "chip8.h"

const int WINDOW_WIDTH = 640;
const int WINDOW_HEIGHT = 320; 
const int SCALE_FACTOR = 10;

const int keymap[16] = {
    KEY_X,    // 0
    KEY_ONE,    // 1
    KEY_TWO,    // 2
    KEY_THREE,    // 3
    KEY_Q,    // 4
    KEY_W,    // 5
    KEY_E,    // 6
    KEY_A,    // 7
    KEY_S,    // 8
    KEY_D,    // 9
    KEY_Z,    // A
    KEY_C,    // B
    KEY_FOUR,    // C
    KEY_R,    // D
    KEY_F,    // E
    KEY_V     // F
};

int main(int argc, char* argv[]){
    
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <ROM file>" << std::endl;
        return 1;
    }

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "CHIP-8 Emulator");
    SetTargetFPS(60);

    Chip8 chip8;
    chip8.load_rom(argv[1]);


    while(!WindowShouldClose()){

        // Handle key inputs
        for(int i = 0; i < 16; i++){
            if(IsKeyDown(keymap[i])){
                chip8.keys[i] = 1;
            } else {
                chip8.keys[i] = 0;
            }
        }

        for (int i = 0; i < 8; i++)
        {
            chip8.emulate_cycle();
        }

        if (chip8.draw_flag){
            BeginDrawing();
            ClearBackground(BLACK);

            chip8.draw(SCALE_FACTOR);

            EndDrawing();
            chip8.draw_flag = false;
        }
        
    }

    CloseWindow();
    return 0;

} 