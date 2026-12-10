#include "chip8.h"
#include <iostream>
#include <cassert>

int main() {
    Chip8 chip8;

    if (!chip8.loadGame("graphics_test.ch8")) {
        std::cerr << "Failed to load test ROM\n";
        return 1;
    }

    // Test BNNN
    chip8.emulateCycle();
    chip8.emulateCycle();

    assert(chip8.getPC() == 0x208);

    std::cout << "[PASS] Jump with offset\n";

    // Set coordinates and index register
    chip8.emulateCycle();
    chip8.emulateCycle();
    chip8.emulateCycle();

    // Test DXYN
    chip8.emulateCycle();

    assert(chip8.getPixel(62, 5) == 1);
    assert(chip8.getPixel(63, 5) == 1);
    assert(chip8.getPixel(0, 5) == 1);
    assert(chip8.getPixel(1, 5) == 1);
    assert(chip8.getRegister(0xF) == 0);

    std::cout << "[PASS] Sprite rendering\n";
    std::cout << "[PASS] Screen wrapping\n";

    // Draw the same sprite again
    chip8.emulateCycle();

    assert(chip8.getPixel(62, 5) == 0);
    assert(chip8.getPixel(63, 5) == 0);
    assert(chip8.getPixel(0, 5) == 0);
    assert(chip8.getPixel(1, 5) == 0);
    assert(chip8.getRegister(0xF) == 1);

    std::cout << "[PASS] XOR rendering\n";
    std::cout << "[PASS] Collision detection\n";

    // Test CXNN
    chip8.emulateCycle(); // V3 = 255
    chip8.emulateCycle(); // C300
    chip8.emulateCycle(); // C40F

    assert(chip8.getRegister(3) == 0);
    assert(chip8.getRegister(4) <= 15);

    std::cout << "[PASS] Random number masking\n";

    std::cout << "\nAll tests passed!\n";

    return 0;
}