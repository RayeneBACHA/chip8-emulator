#pragma once

#include <cstdint>
#include <string>

class Chip8 {

private:

    uint8_t memory[4096];
    uint16_t opcode;

    uint8_t V[16];
    uint16_t I;
    uint16_t pc;

    uint16_t stack[16];
    uint8_t sp;

    uint8_t frameBuffer[64 * 32];
    uint8_t delayTimer;
    uint8_t soundTimer;

    bool keypad[16];
    bool drawFlag;

public:
    Chip8();

    void initialize();

    bool loadGame(const std::string& path);
    void emulateCycle();

    uint8_t getRegister(int index) const {
        return V[index];
    }

    uint8_t getPixel(int x, int y) const {
        return frameBuffer[y * 64 + x];
    }

    uint16_t getPC() const {
        return pc;
    }

    void setKey(uint8_t key, bool pressed) {
        if (key < 16) {
            keypad[key] = pressed;
        }
    }

    void updateTimers() {
        if (delayTimer > 0) {
            delayTimer--;
        }

        if (soundTimer > 0) {
            soundTimer--;
        }
    }

    bool shouldDraw() const {
        return drawFlag;
    }

    void resetDrawFlag() {
        drawFlag = false;
    }

    bool shouldPlaySound() const {
        return soundTimer > 0;
    }

};



