#include "chip8.h"
#include <iostream>
#include <fstream>
#include <cassert>
#include <initializer_list>
#include <stdexcept>
#include <cstdio>

void loadProgram(
    Chip8& chip8,
    std::initializer_list<uint16_t> instructions
) {
    chip8.initialize();

    std::ofstream file(
        "cpu_generated_test.ch8",
        std::ios::binary
    );

    for (uint16_t instruction : instructions) {
        uint8_t bytes[] = {
            static_cast<uint8_t>(instruction >> 8),
            static_cast<uint8_t>(instruction & 0xFF)
        };

        file.write(
            reinterpret_cast<const char*>(bytes), 2
        );
    }

    file.close();

    if (!file || !chip8.loadGame("cpu_generated_test.ch8")) {
        throw std::runtime_error("Failed to load test program");
    }

    std::remove("cpu_generated_test.ch8");
}


void runCycles(Chip8& chip8, int cycles) {
    for (int i = 0; i < cycles; i++) {
        chip8.emulateCycle();
    }
}

void testMemory() {
    Chip8 chip8;

    loadProgram(chip8, {
        0x60ED, // V0 = 237
        0x610A, // V1 = 10
        0x620B, // V2 = 11
        0xA300, // I = 0x300
        0xF255, // Save V0 through V2
        0x6000, // Reset V0
        0x6100, // Reset V1
        0x6200, // Reset V2
        0xF265, // Restore registers
        0xF033, // Convert 237 into BCD
        0xF265  // Load decimal digits
    });

    runCycles(chip8, 9);

    assert(chip8.getRegister(0) == 237);
    assert(chip8.getRegister(1) == 10);
    assert(chip8.getRegister(2) == 11);

    std::cout << "[PASS] FX55 and FX65\n";

    runCycles(chip8, 2);

    assert(chip8.getRegister(0) == 2);
    assert(chip8.getRegister(1) == 3);
    assert(chip8.getRegister(2) == 7);

    std::cout << "[PASS] FX33 BCD conversion\n";
}

void testIndex() {
    Chip8 chip8;

    loadProgram(chip8, {
        0xA300,
        0x6303,
        0xF31E, // I = 0x303
        0x60AB,
        0xF055, // Store V0 at I
        0x6000,
        0xA303,
        0xF065  // Load V0 from 0x303
    });

    runCycles(chip8, 8);

    assert(chip8.getRegister(0) == 0xAB);

    std::cout << "[PASS] FX1E index addition\n";
}

void testFont() {
    Chip8 chip8;

    loadProgram(chip8, {
        0x6405, // V4 = digit 5
        0xF429, // Locate font
        0x6000, // X = 0
        0x6100, // Y = 0
        0xD015  // Draw five rows
    });

    runCycles(chip8, 5);

    assert(chip8.getPixel(0, 0) == 1);
    assert(chip8.getPixel(0, 1) == 1);
    assert(chip8.getPixel(3, 1) == 0);
    assert(chip8.getPixel(3, 3) == 1);
    assert(chip8.getPixel(0, 3) == 0);

    std::cout << "[PASS] FX29 font rendering\n";
}

void testTimers() {
    Chip8 chip8;

    loadProgram(chip8, {
        0x6003, // V0 = 3
        0xF015, // Delay timer = 3
        0xF018, // Sound timer = 3
        0xF107, // Read delay timer
        0xF107  // Read delay timer again
    });

    runCycles(chip8, 4);

    assert(chip8.getRegister(1) == 3);
    assert(chip8.shouldPlaySound());

    chip8.updateTimers();
    chip8.emulateCycle();

    assert(chip8.getRegister(1) == 2);

    chip8.updateTimers();
    chip8.updateTimers();

    assert(!chip8.shouldPlaySound());

    // Verify that timers do not underflow
    chip8.updateTimers();
    assert(!chip8.shouldPlaySound());

    std::cout << "[PASS] Timer instructions\n";
}

void testKeyboard() {
    Chip8 chip8;

    loadProgram(chip8, {
        0x60A5, // V0 = 0xA5
        0xE09E, // Skip if key 5 is pressed
        0x61FF, // Should be skipped
        0x6101,
        0xE0A1, // Skip if key 5 is not pressed
        0x6201, // Should be skipped
        0xF30A  // Wait for input
    });

    chip8.setKey(5, true);

    runCycles(chip8, 2);

    assert(chip8.getPC() == 0x206);

    chip8.emulateCycle();
    chip8.setKey(5, false);
    chip8.emulateCycle();

    assert(chip8.getPC() == 0x20C);
    assert(chip8.getRegister(2) == 0);

    std::cout << "[PASS] EX9E and EXA1\n";

    chip8.emulateCycle();

    assert(chip8.getPC() == 0x20C);

    chip8.setKey(7, true);
    chip8.emulateCycle();

    assert(chip8.getRegister(3) == 7);
    assert(chip8.getPC() == 0x20E);

    std::cout << "[PASS] FX0A key waiting\n";
}

int main() {
    testMemory();
    testIndex();
    testFont();
    testTimers();
    testKeyboard();

    std::cout << "\nAll CPU tests passed!\n";

    return 0;
}