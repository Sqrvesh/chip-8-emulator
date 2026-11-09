#include <iostream>
#include <random>
#include <fstream>
#include "chip8.h"

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> distr(0, 255);

void Chip8::initialize() {
    pc = 0x200; opcode = 0;      // Reset current opcode	
    I      = 0;      // Reset index register
    sp     = 0;      // Reset stack pointer

    // Clear display
    for (int i = 0; i < 64 * 32; i++) 
        gfx[i] = 0;
    
    // Clear stack
    for (int i = 0; i < 16; i++) 
        stack[i] = 0;
    sp = 0;

    // Clear registers V0-VF
    for (int i = 0; i < 16; i++) 
        V[i] = 0;

    // Clear memory
    for (int i = 0; i < 4096; i++) 
        memory[i] = 0;
 
    // Load fontset
    unsigned char chip8_fontset[80] =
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

    for(int i = 0; i < 80; ++i)
        memory[i] = chip8_fontset[i];	
 
    // Reset timers
    delay_timer = 0;
    sound_timer = 0;

    drawFlag = true;
}

void Chip8::loadGame(const char* filename) {
    std::ifstream rom(filename, std::ios::binary | std::ios::ate);

    if (!rom.is_open()) {
        std::cout << "Failed to open ROM\n";
        return;
    }

    std::streamsize size = rom.tellg();

    if (size > 4096 - 0x200) {
        std::cout << "ROM is too large\n";
        return;
    }

    rom.seekg(0, std::ios::beg);

    if (!rom.read(reinterpret_cast<char*>(&memory[0x200]), size)) {
        std::cout << "Failed to read ROM\n";
        return;
    }

    rom.close();
}

void Chip8::emulateCycle() {
    // fetch instruction at pc and pc + 1 (big endian)
    opcode = (memory[pc] << 8) | memory[pc + 1];
    // printf("Memory Addr: %04X, Opcode: %04X \n", pc, opcode);

    // decode opcode
    switch (opcode & 0xF000)
    {
        case 0x0000:
            switch (opcode & 0x00FF)
            {
                case 0x00E0:
                    for (int i = 0; i < 64 * 32; i++) {
                        gfx[i] = 0;
                    }
                    pc += 2;
                    drawFlag = true;
                break;

                case 0x00EE:
                    sp--;
                    pc = stack[sp];
                    pc += 2;
                break;
                
                default:
                    // 0NNN
                    pc += 2;    
                break;
            }
        break;

        case 0x1000:
            pc = opcode & 0x0FFF;
        break;
        
        case 0x2000:
            stack[sp] = pc;
            sp++;
            pc = opcode & 0x0FFF;
        break;

        case 0x3000:
            if (V[(opcode & 0x0F00) >> 8] == (opcode & 0x00FF))
                pc += 4;
            else
                pc += 2;
        break;

        case 0x4000:
            if (V[(opcode & 0x0F00) >> 8] != (opcode & 0x00FF))
                pc += 4;
            else
                pc += 2;
        break;

        case 0x5000:
            if (V[(opcode & 0x0F00) >> 8] == V[(opcode & 0x00F0) >> 4])
                pc += 4;
            else
                pc += 2;
        break;

        case 0x6000:
            V[(opcode & 0x0F00) >> 8] = opcode & 0x00FF;
            pc += 2;
        break;

        case 0x7000:
            V[(opcode & 0x0F00) >> 8] += (opcode & 0x00FF);
            pc += 2;
        break;

        case 0x8000:
            switch (opcode & 0x000F) 
            {
                case 0x0000:
                    V[(opcode & 0x0F00) >> 8] = V[(opcode & 0x00F0) >> 4];
                    pc += 2;
                break;

                case 0x0001:
                    V[(opcode & 0x0F00) >> 8] |= V[(opcode & 0x00F0) >> 4];
                    pc += 2;
                break;

                case 0x0002:
                    V[(opcode & 0x0F00) >> 8] &= V[(opcode & 0x00F0) >> 4];
                    pc += 2;
                break;

                case 0x0003:
                    V[(opcode & 0x0F00) >> 8] ^= V[(opcode & 0x00F0) >> 4];
                    pc += 2;
                break;

                case 0x0004:
                    if (V[(opcode & 0x00F0) >> 4] > (0xFF - V[(opcode & 0x0F00) >> 8]))
                        V[0xF] = 1; // carry
                    else
                        V[0xF] = 0;

                    V[(opcode & 0x0F00) >> 8] += V[(opcode & 0x00F0) >> 4];
                    pc += 2;
                break;

                case 0x0005:
                    if (V[(opcode & 0x0F00) >> 8] >= V[(opcode & 0x00F0) >> 4])
                        V[0xF] = 1;
                    else
                        V[0xF] = 0; // underflow

                    V[(opcode & 0x0F00) >> 8] -= V[(opcode & 0x00F0) >> 4];
                    pc += 2;
                break;

                case 0x0006:
                    V[0xF] = V[(opcode & 0x0F00) >> 8] & 0x01;
                    V[(opcode & 0x0F00) >> 8] >>= 1;
                    pc += 2;
                break;

                case 0x0007:
                    if (V[(opcode & 0x00F0) >> 4] >= V[(opcode & 0x0F00) >> 8])
                        V[0xF] = 1;
                    else
                        V[0xF] = 0; // underflow

                    V[(opcode & 0x0F00) >> 8] = V[(opcode & 0x00F0) >> 4] - V[(opcode & 0x0F00) >> 8];
                    pc += 2;
                break;

                case 0x000E:
                    V[0xF] = (V[(opcode & 0x0F00) >> 8] & 0x80) >> 7;
                    V[(opcode & 0x0F00) >> 8] <<= 1;
                    pc += 2;
                break;
            }
        break;

        case 0x9000:
            if (V[(opcode & 0x0F00) >> 8] != V[(opcode & 0x00F0) >> 4])
                pc += 4;
            else
                pc += 2;
        break;

        case 0xA000:
            I = opcode & 0x0FFF;
            pc += 2;
        break;

        case 0xB000:
            pc = V[0x0] + (opcode & 0x0FFF);
        break;

        case 0xC000:
            V[(opcode & 0x0F00) >> 8] = distr(gen) & (opcode & 0x00FF);
            pc += 2;
        break;

        case 0xD000:
        {
            unsigned short x = V[(opcode & 0x0F00) >> 8];
            unsigned short y = V[(opcode & 0x00F0) >> 4];
            unsigned short height = opcode & 0x000F;
            unsigned short row;

            V[0xF] = 0;

            for (int i = 0; i < height; i++) {
                row = memory[I + i];
                for (int j = 0; j < 8; j++) {
                    if ((row & (0x80 >> j)) != 0) {
                        if(gfx[(x + j + ((y + i) * 64))] == 1) {
                            V[0xF] = 1;
                        }
                        gfx[x + j + ((y + i) * 64)] ^= 1;
                    }
                }
            }

            drawFlag = true;
            pc += 2;
        }
        break;

        case 0xE000:
            switch (opcode & 0x00FF)
            {
                case 0x009E:
                    if (key[V[(opcode & 0x0F00) >> 8] & 0x0F] != 0)
                        pc += 4;
                    else
                        pc += 2;
                break;

                case 0x00A1:
                    if (key[V[(opcode & 0x0F00) >> 8] & 0x0F] == 0)
                        pc += 4;
                    else
                        pc += 2;
                break;
            }
        break;

        case 0xF000:
            switch (opcode & 0x00FF)
            {
                case 0x0007:
                    V[(opcode & 0x0F00) >> 8] = delay_timer;
                    pc += 2;
                break;

                case 0x000A:
                {
                    bool key_pressed = false;
                    for (int i = 0; i < 16; i++) {
                        if (key[i] == 1) {
                            V[(opcode & 0x0F00) >> 8] = i;
                            key_pressed = true;
                            break;
                        }
                    }

                    if (!key_pressed)
                        return;

                    pc += 2;
                }
                break;

                case 0x0015:
                    delay_timer = V[(opcode & 0x0F00) >> 8];
                    pc += 2;
                break;

                case 0x0018:
                    sound_timer = V[(opcode & 0x0F00) >> 8];
                    pc += 2;
                break;

                case 0x001E:
                    I += V[(opcode & 0x0F00) >> 8];
                    pc += 2;
                break;

                case 0x0029:
                    I = (V[(opcode & 0x0F00) >> 8] & 0x0F) * 5;
                    pc += 2;
                break;

                case 0x0033:
                    memory[I] = V[(opcode & 0x0F00) >> 8] / 100;
                    memory[I + 1] = (V[(opcode & 0x0F00) >> 8] / 10) % 10;
                    memory[I + 2] = (V[(opcode & 0x0F00) >> 8] % 100) % 10;
                    pc += 2;
                break;

                case 0x0055:
                    for (int i = 0; i <= (opcode & 0x0F00) >> 8; i++) {
                        memory[I + i] = V[i];
                    }
                    pc += 2;
                break;

                case 0x0065:
                    for (int i = 0; i <= (opcode & 0x0F00) >> 8; i++) {
                        V[i] = memory[I + i];
                    }
                    pc += 2;
                break;
            }
        break;
    
        default:
            printf("Unknown opcode: 0x%X\n", opcode);
        break;
    }

    // update timers
    if (delay_timer > 0) {
        delay_timer--;
    }
    if (sound_timer > 0) {
        if (sound_timer == 1) {
            printf("BEEP!\n");
        }
        sound_timer--;
    }
}