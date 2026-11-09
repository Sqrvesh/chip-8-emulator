#include <SDL.h>
#include <iostream>
#include "chip8.h"

Chip8 chip8;

SDL_Window* window;
SDL_Renderer* renderer;

bool running = true;
SDL_Event event;

void setupGraphics();
void drawGraphics();
void handleInput();

int main(int argc, char* argv[]) {
    setupGraphics();
    // setupInput();

    chip8.initialize();
    std::cout << argv[1] << std::endl;
    chip8.loadGame(argv[1]);

    // emulation loop
    
    while (running) {

        while (SDL_PollEvent(&event)) {
            handleInput();
        }

        chip8.emulateCycle();
        
        
        if (chip8.drawFlag) {
            drawGraphics();
        }

        // SDL_Delay(16);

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

void handleInput() {
    if (event.type == SDL_QUIT) {
        running = false;
        return;
    }

    if (event.type != SDL_KEYDOWN && event.type != SDL_KEYUP) {
        return;
    }

    bool pressed = (event.type == SDL_KEYDOWN) ? 1 : 0;

    
    
    switch (event.key.keysym.sym)
    {
        case SDLK_1: chip8.key[0x1] = pressed; break;
        case SDLK_2: chip8.key[0x2] = pressed; break;
        case SDLK_3: chip8.key[0x3] = pressed; break;
        case SDLK_4: chip8.key[0xC] = pressed; break;

        case SDLK_q: chip8.key[0x4] = pressed; break;
        case SDLK_w: chip8.key[0x5] = pressed; break;
        case SDLK_e: chip8.key[0x6] = pressed; break;
        case SDLK_r: chip8.key[0xD] = pressed; break;

        case SDLK_a: chip8.key[0x7] = pressed; break;
        case SDLK_s: chip8.key[0x8] = pressed; break;
        case SDLK_d: chip8.key[0x9] = pressed; break;
        case SDLK_f: chip8.key[0xE] = pressed; break;

        case SDLK_z: chip8.key[0xA] = pressed; break;
        case SDLK_x: chip8.key[0x0] = pressed; break;
        case SDLK_c: chip8.key[0xB] = pressed; break;
        case SDLK_v: chip8.key[0xF] = pressed; break;
    }

}