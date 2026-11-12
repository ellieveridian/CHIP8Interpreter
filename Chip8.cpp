#include <algorithm>
#include <iterator>
#include <random>
#include "Chip8.h"

const uint8_t font[]{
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

static std::mt19937 rng(std::random_device{}());

Chip8::Chip8(){
    this->init();
}

void Chip8::call(uint16_t opcode){

    stack[stackPointer] = pc;
    stackPointer++;
    pc = opcode & 0x0FFF;
}

void Chip8::ret(){
    stackPointer--;
    pc = stack[stackPointer];
}

Display& Chip8::getDisplay(){
    return display;
}

void Chip8::updateTimers(){
    if(delayTimer > 0){
        delayTimer -= 1;
    }
    if(soundTimer > 0){
        soundTimer -= 1;
    }
}

void Chip8::init(){
    //fills all registers to 0
    std::fill(std::begin(registers), std::end(registers), 0);
    //fills all memory to 0
    std::fill(std::begin(memory), std::end(memory), 0);
    //fills stack to 0
    std::fill(std::begin(stack), std::end(stack), 0);
    //all keys unpressed
    std::fill(std::begin(keyboard), std::end(keyboard), 0);
    pc = 0x200;
    i = 0x000;
    soundTimer = 0;
    delayTimer = 0;
    opcode = 0; 
    stackPointer = 0;
    display.clear();
    waitForKey = false;
    std::copy(std::begin(font), std::end(font), memory + 0x050);
}

void Chip8::keyUp(uint8_t key){
    keyboard[key] = 0;
}

void Chip8::keyDown(uint8_t key){
    keyboard[key] = 1;
    if(waitForKey){
        registers[waitingRegister] = key;
        waitForKey = false;
    }
}

bool Chip8::load(const std::vector<uint8_t>& rom){
    if(rom.size() > 0xE00 ){return false;}
    else{
        uint16_t memAddr = 0x200;
        for(std::size_t i = 0; i < rom.size(); i++){
            memory[memAddr] = rom[i];
            memAddr++;
        }
        pc = 0x200;
        return true;
    }
}

uint16_t Chip8::fetch(){
    opcode = (memory[pc] << 8) | memory[pc+1];
    pc += 2;
    return opcode;
}

void Chip8::decode(uint16_t num){
    uint16_t dOpcode = num & 0xF000;
    dOpcode = dOpcode >> 12;


    switch(dOpcode){
        case 0x0:{
            if(num == 0x00EE){
                ret();
            } 
            else if(num == 0x00E0){
                display.clear();
            } 
            break; 
        }
        case 0x1:{
            uint16_t nnn = num & 0x0FFF;
            pc = nnn;
            break;
        }
        case 0x2:{
            call(num);
            break;
        }
        case 0x3:{
            uint8_t x = (num & 0x0F00) >> 8;
            uint8_t nn = num & 0x00FF;

            if(registers[x] == nn){
                pc+=2;
            }
            break;
        }
        case 0x4:{
            uint8_t x = (num & 0x0F00) >> 8;
            uint8_t nn = num & 0x00FF;

            if(registers[x] != nn){
                pc+=2;
            }
            break;
        }
          case 0x5:{
            uint8_t x = (num & 0x0F00) >> 8;
            uint8_t y =(num & 0x00F0) >> 4;
            uint8_t type5 = num & 0x000F;

            if(type5 == 0){
                if(registers[x] == registers[y]){
                pc+=2;
                }
            }
            
            break;
        }
        case 0x6:{
            uint8_t x = (num & 0x0F00) >> 8;
            uint8_t nn = num & 0x00FF;
            registers[x] = nn;
            break;
        }
        case 0x7:{
            uint8_t x = (num & 0x0F00) >> 8;
            uint8_t nn = num & 0x00FF;
            registers[x] += nn;
            break;
        }
        case 0x8:{
            uint8_t x = (num & 0x0F00) >> 8;
            uint8_t y = (num & 0x00F0) >> 4;
            uint8_t type8 = num & 0x000F;
            uint16_t sum = registers[x] + registers[y];

            if(type8 == 0){
                registers[x] = registers[y];
            }
            else if(type8 == 1){
                registers[x] = registers[x] | registers[y];
            }
            else if(type8 == 2){
                registers[x] = registers[x] & registers[y];
            }
            else if(type8 == 3){
                registers[x] = registers[x] ^ registers[y];
            }
            else if(type8 == 4){
                uint8_t temp = 0x00;
                if(sum > 0xFF){
                    temp = 0x01;
                }
                registers[x] = sum;
                registers[15] = temp;
            }
            else if(type8 == 5){
                uint8_t temp = 0x00;

                if(registers[x] >= registers[y]){
                    temp = 0x01;
                }
                registers[x] = registers[x] - registers[y];
                registers[15] = temp;
            }
            else if(type8 == 6){
                uint8_t f = registers[x] & 0x01;
                registers[x] = registers[x] >> 1;
                registers[15] = f;
            }
            else if(type8 == 7){
                uint8_t temp = 0x00;

                if(registers[y] >= registers[x]){
                    temp = 0x01;
                }
                registers[x] = registers[y] - registers[x];
                registers[15] = temp;
            }
            else if(type8 == 0xE){
                uint8_t f = (registers[x] & 0x80) >> 7;
                registers[x] = registers[x] << 1;
                registers[15] = f;
            }
            break;
        }
        case 0x9:{
            uint8_t x = (num & 0x0F00) >> 8;
            uint8_t y = (num & 0x00F0) >> 4;
            uint8_t type9 = num & 0x000F;

            if(type9 == 0){
                if(registers[x] != registers[y]){
                pc+=2;
                }
            }
            
            break;
        }
        case 0xA:{
            uint16_t nnn = num & 0x0FFF;
            i = nnn;
            break;
        }
        case 0xB:{
            uint16_t nnn = num & 0x0FFF;
            pc = nnn + registers[0];
            break;
        }
        case 0xC:{
            uint8_t x = (num & 0x0F00) >> 8;
            uint8_t nn = num & 0x00FF;

            std::uniform_int_distribution<int> dist(0, 255);
            uint8_t randomByte = dist(rng);

            registers[x] = nn & randomByte;
            
            break;
        }
        case 0xD:{
            uint16_t x = (num & 0x0F00) >> 8;
            uint16_t y = (num & 0x00F0) >> 4;
            uint16_t n = (num & 0x000F);
            bool f = display.drawSprite(registers[x],registers[y],n,memory,i);
            registers[15] = f;
            break;
        }
        case 0xE:{
            uint16_t x = (num & 0x0F00) >> 8;
            uint16_t nn = num & 0x00FF;

            if(registers[x] <= 15){
                if(nn == 0x9E){
                    if(keyboard[registers[x]]){
                        pc+=2;
                    }
                }
                else if(nn == 0xA1){
                    if(!keyboard[registers[x]]){
                        pc+=2;
                    }
                }
            }
            
            break;
        }
        case 0xF:{
            uint16_t x = (num & 0x0F00) >> 8;
            uint16_t nn = num & 0x00FF;

            if(nn == 0x07){
                registers[x] = delayTimer;
            }
            else if(nn == 0x15){
                delayTimer = registers[x];
            }
            else if(nn == 0x18){
                soundTimer = registers[x];
            }
            else if(nn == 0x1E){
                i += registers[x];
            }
            else if(nn == 0x0A){
                waitForKey = true;
                waitingRegister = x;
            }
            else if(nn == 0x29){
                if(registers[x]<=15){
                    i = (registers[x]*5) + 0x050;
                }
            }
            else if(nn == 0x33){
                memory[i] = registers[x]/100;
                memory[i+1] = (registers[x]%100)/10;
                memory[i+2] = registers[x]%10;
            }
            else if(nn == 0x55){
                for(uint8_t index=0; index<=x; index++){
                    memory[i + index] = registers[index];
                }
            }
            else if(nn == 0x65){
                for(uint8_t index=0; index<=x; index++){
                    registers[index] = memory[i+index];
                }
            }
            break;
        }
    }
}

void Chip8::cycle(){
    if(waitForKey){return;}

    opcode = fetch();
    decode(opcode);
}
