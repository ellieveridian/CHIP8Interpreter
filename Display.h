#include <cstdint>

class Display{
    private:
        uint8_t pixels[32][64];

    public:
        Display();
        void clear();
        bool drawSprite(uint8_t x, uint8_t y, uint8_t height, const uint8_t* memory, uint16_t i);
        const uint8_t (*getPixels() const)[64];
};