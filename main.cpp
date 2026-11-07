#include "chip8.h"

Chip8 chip8;

void setupGraphics();
void setupInput();
void drawGraphics();

int main() {
    setupGraphics();
    setupInput();

    chip8.initialize();
    chip8.loadGame("");

    // emulation loop
    for (;;) {
        
        chip8.emulateCycle();

        if (chip8.drawFlag) {
            drawGraphics();
        }

        chip8.setKeys();
    }

    return 0;
}