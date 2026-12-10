#include "chip8.h"
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <random>

static constexpr uint8_t fontset[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

Chip8::Chip8() {
    initialize();
}

void Chip8::initialize() {
    pc = 0x200;
    opcode = 0;
    I = 0;
    sp = 0;

    delayTimer = 0;
    soundTimer = 0;
    drawFlag = true;

    std::fill_n(memory, 4096, uint8_t{0});
    std::fill_n(V, 16, uint8_t{0});
    std::fill_n(stack, 16, uint8_t{0});
    std::fill_n(frameBuffer, 64 * 32, uint8_t{0});
    std::fill_n(keypad, 16, false);

    std::copy_n(fontset, 80, memory + 0x050);
}

bool Chip8::loadGame(const std::string& path) {
    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        return false;
    }
    
    file.seekg(0, std::ios::end);
    std::streamoff size = file.tellg();

    if (size <= 0 || size > 4096 - 0x200) {
        return false;
    }

    file.seekg(0, std::ios::beg);

    file.read(
        reinterpret_cast<char*>(memory + 0x200),
        size
    );

    return static_cast<bool>(file);
}


void Chip8::emulateCycle() {
    // Fetch
    if (pc >= 4095) {
        throw std::runtime_error("Invalid program counter");
    }

    opcode = (memory[pc] << 8) | memory[pc + 1];
    pc += 2;

    // Decode operands
    const uint8_t x = (opcode & 0x0F00) >> 8;
    const uint8_t y = (opcode & 0x00F0) >> 4;
    const uint8_t n = opcode & 0x000F;
    const uint8_t nn = opcode & 0x00FF;
    const uint16_t nnn = opcode & 0x0FFF;

    // Decode and execute
    switch (opcode & 0xF000) {

        case 0x0000:
            switch (opcode) {
                case 0x00E0:
                    std::fill_n(frameBuffer, 64 * 32, uint8_t{0});
                    drawFlag = true;
                    break;

                case 0x00EE:
                    if (sp == 0) {
                        throw std::runtime_error("Stack underflow");
                    }
                    sp--;
                    pc = stack[sp];
                    break;
            }
            break;

        case 0x1000:
            pc = nnn;
            break;

        case 0x2000:
            if (sp >= 16) {
                throw std::runtime_error("Stack overflow");
            }

            stack[sp] = pc;
            sp++;
            pc = nnn;
            break;

        case 0x3000:
            if (V[x] == nn) {
                pc += 2;
            }
            break;

        case 0x4000:
            if (V[x] != nn) {
                pc += 2;
            }
            break;

        case 0x5000:
            if (n == 0 && V[x] == V[y]) {
                pc += 2;
            }
            break;

        case 0x6000:
            V[x] = nn;
            break;

        case 0x7000:
            V[x] += nn;
            break;

        case 0x8000:
            switch(n) {
                case 0x0:
                    V[x] = V[y];
                    break;
                
                case 0x1:
                    V[x] |= V[y];
                    break;

                case 0x2:
                    V[x] &= V[y];
                    break;

                case 0x3:
                    V[x] ^= V[y];
                    break;
                
                case 0x4: {
                    uint16_t sum = V[x] + V[y];

                    V[x] = sum & 0xFF;

                    V[0xF] = (sum > 255) ? 1 : 0;

                    break;
                }

                case 0x5: {
                    bool noBorrow = V[x] >= V[y];

                    V[x] = V[x] - V[y];
                    V[0xF] = noBorrow;
                    break;
                }

                case 0x7: {
                    bool noBorrow = V[y] >= V[x];

                    V[x] = V[y] - V[x];
                    V[0xF] = noBorrow;
                    break;
                }

                case 0x6: {
                    uint8_t flag = V[x] & 0x01;

                    V[x] >>= 1;
                    V[0xF] = flag;
                    break;
                }

                case 0xE: {
                    uint8_t flag = (V[x] & 0x80) >> 7;

                    V[x] <<= 1;
                    V[0xF] = flag;
                    break;
                }
            }
            break;

        case 0x9000:
            if (n == 0 && V[x] != V[y]) {
                pc += 2;
            }
            break;

        case 0xA000:
            I = nnn;
            break;

        case 0xB000:
            pc = V[0] + nnn;
            break;

        case 0xC000: {
            static std::mt19937 generator{std::random_device{}()};
            std::uniform_int_distribution<int> distribution(0, 255);

            V[x] = static_cast<uint8_t>(distribution(generator)) & nn;
            break;
        }

        case 0xD000: {
            const uint8_t startX = V[x];
            const uint8_t startY = V[y];
            
            if (I + n > 4096) {
                throw std::runtime_error("Invalid sprite address");
            }

            V[0xF] = 0;

            for (int row = 0; row < n; row++) {

                uint8_t spriteByte = memory[I + row];

                for (int col = 0; col < 8; col++) {
                    if (spriteByte & (0x80 >> col)) {
                        int screenX = (startX + col) % 64;
                        int screenY = (startY + row) % 32;

                        int index = screenY * 64 + screenX;

                        if (frameBuffer[index] == 1) {
                            V[0xF] = 1;
                        }

                        frameBuffer[index] ^= 1;
                    }
                }
            }

            drawFlag = 1;
            break;
        }

        case 0xE000: {
            const uint8_t key = V[x] & 0x0F;

            switch (nn) {
                case 0x9E:
                    if (keypad[key]) {
                        pc += 2;
                    }
                    break;

                case 0xA1:
                    if (!keypad[key]) {
                        pc += 2;
                    }
                    break;

            }
            break;
        }

        case 0xF000:
            switch (nn) {
                case 0x07:
                    V[x] = delayTimer;
                    break;
                
                case 0x0A: {
                    bool keyPressed = false;

                    for (int key = 0; key < 16; key++) {
                        if (keypad[key]) {
                            V[x] = static_cast<uint8_t>(key);
                            keyPressed = true;;
                            break;
                        }
                    }

                    if (!keyPressed) {
                        pc -= 2;
                    }

                    break;
                }

                case 0x15:
                    delayTimer = V[x];
                    break;

                case 0x18:
                    soundTimer = V[x];
                    break;

                case 0x1E:
                    I += V[x];
                    break;
            
                case 0x29:
                    I = 0x050 + (V[x] & 0x0F) * 5;
                    break;
                
                case 0x33: {
                    if (I + 2 >= 4096) {
                        throw std::runtime_error("Invalid BCD address");
                    }

                    memory[I]     = V[x] / 100;
                    memory[I + 1] = (V[x] / 10) % 10;
                    memory[I + 2] = V[x] % 10;

                    break;
                }
                
                case 0x55: {
                    if (I + x >= 4096) {
                        throw std::runtime_error("Invalid memory address");
                    }

                    for (int reg = 0; reg <= x; reg++) {
                        memory[I + reg] = V[reg];
                    }

                    break;
                }

                case 0x65:
                    if (I + x >= 4096) {
                        throw std::runtime_error("Invalid memory address");
                    }

                    for (int reg = 0; reg <= x; reg++) {
                        V[reg] = memory[reg + I];
                    }

                    break;
            }
    }
}