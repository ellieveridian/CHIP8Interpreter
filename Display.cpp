#include "Display.h"
#include <algorithm>
#include <iterator>

Display::Display(){
    clear();
}
void Display::clear(){
    for(uint8_t i = 0; i < 32; i++){
        for(uint8_t j = 0; j < 64; j++){
            pixels[i][j] = 0;
        }
    }
}

bool Display::drawSprite(uint8_t x, uint8_t y, uint8_t height, const uint8_t* memory, uint16_t i){

    bool collision = false;

    for(uint8_t row = 0; row < height; row++){
        for(uint8_t col = 0; col < 8; col++){
           if(memory[i + row] & (0x80 >> col)){
                if(pixels[(y+row) % 32][(x + col) % 64]){
                    collision = true;
                }
             pixels[(y+row) % 32][(x + col) % 64]  = pixels[(y+row) % 32][(x + col) % 64] ^ 1;
            }
        }
    }
    return collision;
}

const uint8_t (*Display::getPixels() const)[64]{
    return pixels;
}