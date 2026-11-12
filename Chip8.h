#pragma once
#include <cstdint>
#include <vector>
#include "Display.h"

class Chip8{
    private:
        uint8_t registers[16] {};
        uint8_t memory[4096] {};
        uint8_t soundTimer{};
        uint8_t delayTimer{};
        uint16_t pc = 0x200;
        uint16_t i = 0x000;
        uint16_t stack[16] {};
        uint16_t opcode{};
        int stackPointer = 0; 
        Display display;
        bool keyboard[16] {};
        bool waitForKey{};
        uint8_t waitingRegister{};
        
        void call(uint16_t opcode);
        void ret();

    public:
        Chip8();
        void init();
        bool load(const std::vector<uint8_t>& rom);
        uint16_t fetch();
        void decode(uint16_t opcode);
        void cycle();
        Display& getDisplay();
        void keyUp(uint8_t key);
        void keyDown(uint8_t key);
        void updateTimers();
       
};

