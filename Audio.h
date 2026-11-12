#include <iostream>
#include <SDL3/SDL.h>
class Audio{
    private:
        bool beepEnabled{};
        SDL_AudioDeviceID device{};
        SDL_AudioStream* stream{};
        double phase{};
        double frequency{};
        SDL_AudioSpec spec{
             SDL_AUDIO_F32,
             1,
             48000
        };
    public:
    Audio();

};