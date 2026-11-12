#include "Audio.h"

Audio::Audio(){
    device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec);
    if(device == 0){
        std::cout<< SDL_GetError();
    }

    if(device !=0){
        SDL_ResumeAudioDevice(device);
    }

    SDL_CreateAudioStream(&spec, nullptr);
    
}