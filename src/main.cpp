#include <iostream>
#include <thread>
#include <raylib.h>
#include "chip8.h"

const int WINDOW_WIDTH = 640;
const int WINDOW_HEIGHT = 320; 
const int SCALE_FACTOR = 10;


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