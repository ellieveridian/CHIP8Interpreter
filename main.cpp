#include <iostream>
#include <fstream>
#include <iterator>
#include <SDL3/SDL.h>
#include "Chip8.h"

void renderDisplay(Chip8& chip8, SDL_Renderer* renderer){
    Display& display = chip8.getDisplay();
    const uint8_t (*pixels)[64] = display.getPixels();

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0,255,0,255);

    for(int i=0; i<32; i++){
        for(int j=0; j<64; j++){
            if (pixels[i][j] == 1){
                SDL_FRect rectangle{
                    static_cast<float>(j*10), 
                    static_cast<float>(i*10),
                    10.0f, 
                    10.0f
                };
                SDL_RenderFillRect(renderer, &rectangle);

            }
        }
    }

    SDL_RenderPresent(renderer);
}

int main(){
     std::cout << "CHIP-8 Emulator starting..." << std::endl;

    Chip8 chip8;
    chip8.init();

    std::ifstream romFile("roms/bin/6-keypad.ch8", std::ios::binary);

    if(!romFile.is_open()){
        std::cout << "Error opening file" << std::endl;
        return 1;
    }

    std::vector<uint8_t> rom((std::istreambuf_iterator<char>(romFile)), std::istreambuf_iterator<char>());

    bool loaded = chip8.load(rom);

    if(!loaded){
        std::cout << "Error: file size too large." << std::endl;
        return 1;
    }

    bool sdl= SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);

    if(!sdl){
        std::cout << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Chip8 Emulator", 640, 320, 0);

    if(window == nullptr){
        std::cout << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    if(renderer == nullptr){
        std::cout << SDL_GetError() << std::endl;
        return 1;
    }

    uint64_t lastCounter = SDL_GetPerformanceCounter();
    double accumulator = 0.00;
    double timerAccumulator = 0.0;
    uint64_t frequency = SDL_GetPerformanceFrequency();
    const double cpuInterval = 1.0/500.0;
    const double timerInterval = 1.0/60.0;


    bool running = true;

    while(running){
        SDL_Event event;

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                running = false;
            }
            else if(event.type == SDL_EVENT_KEY_DOWN){
                if(!event.key.repeat){
                    switch(event.key.key){
                        case SDLK_1:{
                            chip8.keyDown(1);
                            break;
                        }
                        case SDLK_2:{
                            chip8.keyDown(2);
                            break;
                        }
                        case SDLK_3:{
                            chip8.keyDown(3);
                            break;
                        }
                        case SDLK_4:{
                            chip8.keyDown(12);
                            break;
                        }
                        case SDLK_Q:{
                            chip8.keyDown(4);
                            break;
                        }
                        case SDLK_W:{
                            chip8.keyDown(5);
                            break;
                        }
                        case SDLK_E:{
                            chip8.keyDown(6);
                            break;
                        }
                        case SDLK_R:{
                            chip8.keyDown(13);
                            break;
                        }
                        case SDLK_A:{
                            chip8.keyDown(7);
                            break;
                        }
                        case SDLK_S:{
                            chip8.keyDown(8);
                            break;
                        }
                        case SDLK_D:{
                            chip8.keyDown(9);
                            break;
                        }
                        case SDLK_F:{
                            chip8.keyDown(14);
                            break;
                        }
                        case SDLK_Z:{
                            chip8.keyDown(10);
                            break;
                        }
                        case SDLK_X:{
                            chip8.keyDown(0);
                            break;
                        }
                        case SDLK_C:{
                            chip8.keyDown(11);
                            break;
                        }
                        case SDLK_V:{
                            chip8.keyDown(15);
                            break;
                        }
                        default:{
                            break;
                        }
                    }
                }
            }
            else if(event.type == SDL_EVENT_KEY_UP){
                switch(event.key.key){
                    case SDLK_1:{
                        chip8.keyUp(1);
                        break;
                    }
                    case SDLK_2:{
                        chip8.keyUp(2);
                        break;
                    }
                    case SDLK_3:{
                        chip8.keyUp(3);
                        break;
                    }
                    case SDLK_4:{
                        chip8.keyUp(12);
                        break;
                    }
                    case SDLK_Q:{
                        chip8.keyUp(4);
                        break;
                    }
                    case SDLK_W:{
                        chip8.keyUp(5);
                        break;
                    }
                    case SDLK_E:{
                        chip8.keyUp(6);
                        break;
                    }
                    case SDLK_R:{
                        chip8.keyUp(13);
                        break;
                    }
                    case SDLK_A:{
                        chip8.keyUp(7);
                        break;
                    }
                    case SDLK_S:{
                        chip8.keyUp(8);
                        break;
                    }
                    case SDLK_D:{
                        chip8.keyUp(9);
                        break;
                    }
                    case SDLK_F:{
                        chip8.keyUp(14);
                        break;
                    }
                    case SDLK_Z:{
                        chip8.keyUp(10);
                        break;
                    }
                    case SDLK_X:{
                        chip8.keyUp(0);
                        break;
                    }
                    case SDLK_C:{
                        chip8.keyUp(11);
                        break;
                    }
                    case SDLK_V:{
                        chip8.keyUp(15);
                        break;
                    }
                    default:{
                        break;
                    }
                }
            }
        }
        
        uint64_t currentCounter = SDL_GetPerformanceCounter();
        double elapsedTime = static_cast<double>((currentCounter - lastCounter))/frequency;
        accumulator += elapsedTime;
        timerAccumulator += elapsedTime;
        lastCounter = currentCounter;

        while(accumulator>=cpuInterval){
            chip8.cycle();
            accumulator -= cpuInterval;
        }

        while(timerAccumulator>=timerInterval){
            chip8.updateTimers();
            timerAccumulator -= timerInterval;

        }
        
        if(running){
            renderDisplay(chip8, renderer);
            
        }
        
    }

  
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    
    return 0;
}



