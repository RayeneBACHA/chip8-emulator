#include "chip8.h"
#include <iostream>

int main() {
    Chip8 chip8;

    if (!chip8.loadGame("test.ch8")) {
        std::cerr << "Failed to load ROM\n";
        return 1;
    }

    std::cout << "ROM loaded successfully\n";
    return 0;
}