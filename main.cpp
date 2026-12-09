#include "chip8.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>


constexpr int SCALE = 12;
constexpr int WIDTH = 64 * SCALE;
constexpr int HEIGHT = 32 * SCALE;

void drawGraphics(
    SDL_Renderer* renderer,
    const Chip8& chip8
) {
    // Clear the screen with black
    SDL_SetRenderDrawColor(renderer,0, 0, 0, 255);
    SDL_RenderClear(renderer);
    // Set drawing color to white
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 64; x++) {
            if (chip8.getPixel(x, y)) {
                SDL_FRect recatangle = {
                    static_cast<float>(x * SCALE),
                    static_cast<float>(y * SCALE),
                    static_cast<float>(SCALE),
                    static_cast<float>(SCALE)
                };

                SDL_RenderFillRect(renderer, &recatangle);
            }
        }
    }
    SDL_RenderPresent(renderer);
    
}


int main(int argc, char* argv[]) {

    Chip8 chip8;

    if (!chip8.loadGame("display_test.ch8")) {
        std::cerr << "Failed to load ROM\n";
        return 1;
    }

    for (int i = 0; i < 4; i++) {
        chip8.emulateCycle();
    }

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Chip-8 Emulator",
        WIDTH,
        HEIGHT,
        0
    );

    if (!window) {
        std::cerr << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer) {
        std::cerr << SDL_GetError() << '\n';
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;

    while (running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        if (chip8.shouldDraw()) {
            drawGraphics(renderer, chip8);
            chip8.resetDrawFlag();
        }
        
        SDL_Delay(1);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}