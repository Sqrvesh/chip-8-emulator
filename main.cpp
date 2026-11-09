#include <SDL.h>
#include <iostream>
#include "chip8.h"

Chip8 chip8;

SDL_Window* window;
SDL_Renderer* renderer;

void setupGraphics();
// void setupInput();
void drawGraphics();

int main(int argc, char* argv[]) {
    setupGraphics();
    // setupInput();

    chip8.initialize();
    std::cout << argv[1] << std::endl;
    chip8.loadGame(argv[1]);

    // emulation loop
    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        chip8.emulateCycle();
        
        
        if (chip8.drawFlag) {
            drawGraphics();
        }

        SDL_Delay(16);

        // chip8.setKeys();
    }
    
    // SDL_Delay(5000);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

void setupGraphics() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << SDL_GetError();
        return;
    }
    
    window = SDL_CreateWindow("CHIP-8 Emulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 320, SDL_WINDOW_SHOWN);
    
    if (!window) {
        std::cout << SDL_GetError();
        SDL_Quit();
        return;
    }

    renderer = SDL_CreateRenderer(window, -1,  SDL_RENDERER_ACCELERATED);

    // SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // black
    // SDL_RenderClear(renderer); // clear screen
    // SDL_RenderPresent(renderer);

}

void drawGraphics() {

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer); // clear frame

    for (int i = 0; i < 2048; i++) {
        if (chip8.gfx[i] == 1) {
            int x = (i % 64) * 10; // scaling factor 10
            int y = (i / 64) * 10;

            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // white
            SDL_Rect rect = {x, y, 10, 10};
            SDL_RenderFillRect(renderer, &rect);
        }
    }

    SDL_RenderPresent(renderer);
}