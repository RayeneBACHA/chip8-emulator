#include "chip8.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <array>

constexpr int SCALE = 12;
constexpr int WIDTH = 64 * SCALE;
constexpr int HEIGHT = 32 * SCALE;

constexpr double CPU_INTERVAL = 1.0 / 700;
constexpr double TIMER_INTERVAL = 1.0 / 60;

constexpr int SAMPLE_RATE = 48000;
constexpr double TONE_FREQUENCY = 440.0;
constexpr double AMPLITUDE = 0.15;
constexpr double TWO_PI = 6.283185307179586;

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

constexpr SDL_Scancode keymap[16] = {
    SDL_SCANCODE_X, // 0
    SDL_SCANCODE_1, // 1
    SDL_SCANCODE_2, // 2
    SDL_SCANCODE_3, // 3
    SDL_SCANCODE_Q, // 4
    SDL_SCANCODE_W, // 5
    SDL_SCANCODE_E, // 6
    SDL_SCANCODE_A, // 7
    SDL_SCANCODE_S, // 8
    SDL_SCANCODE_D, // 9
    SDL_SCANCODE_Z, // A
    SDL_SCANCODE_C, // B
    SDL_SCANCODE_4, // C
    SDL_SCANCODE_R, // D
    SDL_SCANCODE_F, // E
    SDL_SCANCODE_V  // F
};

void updateAudio(
    SDL_AudioStream* stream,
    Chip8 const& chip8
) {
    static double phase = 0.0;

    constexpr int BUFFER_SIZE = 480;

    std::array<float, BUFFER_SIZE> samples{};

    int queued = SDL_GetAudioStreamQueued(stream);

    if (queued < 0 ||
        queued >= 1920 * sizeof(float)) {
            return;
    }

    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (chip8.shouldPlaySound()) {
            // Generate sine wave sample scaled by amplitude
            samples[i] = static_cast<float>(AMPLITUDE * std::sin(phase));
        } else {
            // Generate silence (0.0f = speaker resting at center)
            samples[i] = 0.0f;
        }

        // Advance phase by one sample's worth of angle
        phase += (TWO_PI * TONE_FREQUENCY) / SAMPLE_RATE;

        // Wrap phase at 2 * PI to prevent floating-point precision loss over time
        if (phase >= TWO_PI) {
            phase -= TWO_PI;
        }
    }

    SDL_PutAudioStreamData(
        stream,
        samples.data(),
        static_cast<int>(sizeof(samples))
    );
}

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cerr << "Usage: chip8.exe <ROM path>\n";
        return 1;
    }

    Chip8 chip8;

    if (!chip8.loadGame(argv[1])) {
        std::cerr << "Failed to load ROM\n";
        return 1;
    }

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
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

    // Create the SDL renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer) {
        std::cerr << SDL_GetError() << '\n';
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Create an audio stream
    SDL_AudioSpec audioSpec{};

    audioSpec.freq = SAMPLE_RATE;
    audioSpec.format = SDL_AUDIO_F32;
    audioSpec.channels = 1;

    SDL_AudioStream* audioStream = 
        SDL_OpenAudioDeviceStream(
            SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
            &audioSpec,
            nullptr,
            nullptr
        );

    if (!audioStream || !SDL_ResumeAudioStreamDevice(audioStream)) {
        std::cerr << SDL_GetError() << '\n';

        if (audioStream) {
            SDL_DestroyAudioStream(audioStream);
        }

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();

        return 1;
            
    }

    bool running = true;
    
    using clock = std::chrono::steady_clock;

    auto lastTime = clock::now();

    double cpuAccumulator = 0.0;
    double timerAccumulator = 0.0;
    
    while (running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }

            if (event.type == SDL_EVENT_KEY_DOWN ||
                event.type == SDL_EVENT_KEY_UP) {
                    bool pressed = event.type == SDL_EVENT_KEY_DOWN;

                    for (int key = 0; key < 16; key++) {
                        if (event.key.scancode == keymap[key]) {
                            chip8.setKey(static_cast<uint8_t>(key), pressed);
                            break;
                        }
                    }
                }

            if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
                for (uint8_t key = 0; key < 16; key++) {
                    chip8.setKey(key, false);
                }
            }

            if (event.type == SDL_EVENT_WINDOW_EXPOSED) {
                drawGraphics(renderer, chip8);
            }
                
        }

        // Measure elapsed time
        auto currentTime = clock::now();

        double deltaTime = std::chrono::duration<double>(
            currentTime - lastTime 
        ).count();

        lastTime = currentTime;

        deltaTime = std::min(deltaTime, 0.1);

        cpuAccumulator += deltaTime;
        timerAccumulator += deltaTime;

        // Update timers at 60 Hz
        while (timerAccumulator >= TIMER_INTERVAL) {
            chip8.updateTimers();
            timerAccumulator -= TIMER_INTERVAL;
        }

        // Execute instructions at 700 Hz
        while (cpuAccumulator >= CPU_INTERVAL) {
            chip8.emulateCycle();
            cpuAccumulator -= CPU_INTERVAL;
        }

        // Render when necessary
        if (chip8.shouldDraw()) {
            drawGraphics(renderer, chip8);
            chip8.resetDrawFlag();
        }
        
        updateAudio(audioStream, chip8);
        
        SDL_Delay(1);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_DestroyAudioStream(audioStream);
    SDL_Quit();
    
    return 0;
}