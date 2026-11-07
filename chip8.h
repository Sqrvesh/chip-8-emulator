#include <string>

class Chip8 {
    private:
        unsigned short opcode; // current opcode 2 bytes
        unsigned char V[16]; // 8 bit (1 byte) registers - 16 of them
        
        unsigned char memory[4096]; // 4K memory * 1 byte each
        unsigned short I; // index register and program counter
        unsigned short pc; // stores mem address (0x000 - 0xFFF) technically only need 12 bits but we assign 16 (2 bytes)

        // MEMORY MAP
        // 0x000-0x1FF - Chip 8 interpreter (contains font set in emu)
        // 0x050-0x0A0 - Used for the built in 4x5 pixel font set (0-F)
        // 0x200-0xFFF - Program ROM and work RAM
        
        unsigned char delay_timer; // timers which count down at 60hz
        unsigned char sound_timer; // when sound_timer comes to 0 it beeps

        unsigned short stack[16]; // to store pc for jump instructions
        unsigned short sp;

        

    public:
        bool drawFlag;
        void emulateCycle();
        void initialize();
        void loadGame(std::string name);
        void setKeys();

        unsigned char gfx[64 * 32]; // 64 x 32 pixel screen (monochrome so each is either 1 or 0)
        unsigned char key[16]; // keypad with hex inputs

};