# CHIP-8 Emulator

![CI](https://github.com/RayeneBACHA/chip8-emulator/actions/workflows/ci.yml/badge.svg)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![SDL3](https://img.shields.io/badge/SDL-3-green)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey)

A CHIP-8 emulator written from scratch in C++17 to explore computer architecture, low-level programming, instruction decoding and hardware emulation.

The project implements the CHIP-8 virtual machine alongside an SDL3 frontend for graphics, keyboard input and audio.

## Gameplay

![Pong gameplay](assets/gameplay.gif)

## Features

- Implementation of 34 CHIP-8 instructions
- Fetch-decode-execute cycle
- 4 KB memory and 16 general-purpose registers
- Stack and subroutine management
- 64 × 32 monochrome display
- XOR sprite rendering and collision detection
- Hexadecimal keypad emulation
- CPU scheduling at 700 instructions per second
- Independent delay and sound timers at 60 Hz
- Procedural audio generation using a 440 Hz sine wave
- ROM loading through command-line arguments
- Automated dependency management with CMake FetchContent
- CPU and graphics tests through CTest
- Cross-platform continuous integration with GitHub Actions

## Architecture

The emulator separates the virtual machine from its host application.

```text
             CHIP-8 ROM
                 |
                 v
        Fetch / Decode / Execute
                 |
        +--------+--------+
        |    CHIP-8 CPU   |
        |                 |
        | Memory          |
        | Registers       |
        | Stack           |
        | Timers          |
        | Framebuffer     |
        | Keypad          |
        +--------+--------+
                 |
                 v
            SDL3 Frontend
         /       |       \
    Graphics   Input    Audio
```

The CPU core does not depend on SDL3. This allows instruction execution and framebuffer behavior to be tested independently of the frontend.

CPU execution and timer updates use separate time accumulators based on `std::chrono::steady_clock`.

## Project Structure

```text
chip8-emulator/
├── .github/
│   └── workflows/
│       └── ci.yml
├── include/
│   └── chip8.h
├── src/
│   ├── chip8.cpp
│   └── main.cpp
├── tests/
│   ├── cpu_tests.cpp
│   ├── graphics_tests.cpp
│   └── roms/
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Technologies

| Technology     | Purpose                            |
| -------------- | ---------------------------------- |
| C++17          | Emulator implementation            |
| SDL3           | Graphics, keyboard input and audio |
| CMake          | Build configuration                |
| Ninja          | Build execution                    |
| CTest          | Automated testing                  |
| GitHub Actions | Continuous integration             |
| MSVC / GCC     | Windows and Linux compilation      |

## Building from Source

### Requirements

- C++17 compatible compiler
- CMake 3.20 or newer
- Ninja
- Git
- Internet connection for the initial dependency download

CMake uses an existing SDL3 installation when available. Otherwise, it downloads and builds SDL3 automatically.

### Clone the Repository

```bash
git clone https://github.com/RayeneBACHA/chip8-emulator.git
cd chip8-emulator
```

### Windows

Run the following commands inside an x64 Native Tools Command Prompt for Visual Studio.

```cmd
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Run the emulator with a CHIP-8 ROM:

```cmd
.\build\chip8.exe path\to\game.ch8
```

### Linux

Install the build tools and SDL3 system dependencies:

```bash
sudo apt-get update
sudo apt-get install -y cmake ninja-build git build-essential \
  libasound2-dev libpulse-dev libx11-dev libxext-dev \
  libxrandr-dev libxcursor-dev libxi-dev libxfixes-dev \
  libxss-dev libxtst-dev libxkbcommon-dev \
  libgl1-mesa-dev libegl1-mesa-dev
```

Configure and build:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Run the emulator:

```bash
./build/chip8 path/to/game.ch8
```

## Keyboard Controls

The CHIP-8 hexadecimal keypad is mapped to the computer keyboard.

```text
 CHIP-8 Keypad       QWERTY Keyboard

  1  2  3  C           1  2  3  4
  4  5  6  D           Q  W  E  R
  7  8  9  E           A  S  D  F
  A  0  B  F           Z  X  C  V
```

The emulator uses SDL scancodes, so the mapping follows physical keyboard positions.

Game controls depend on the ROM being executed.

## Testing

The project includes CPU and graphics tests covering instruction execution, arithmetic, memory operations, keyboard instructions, sprite rendering and collision detection.

Configure a Debug build to keep assertions enabled:

```bash
cmake -S . -B build-test -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build-test
ctest --test-dir build-test --output-on-failure
```

Local test results:

```text
CPU_Tests       Passed
Graphics_Tests  Passed

100% tests passed
```

The emulator has also been tested using Pong and ROMs from the Timendus CHIP-8 test suite.

## Continuous Integration

GitHub Actions automatically builds and tests the project on every push and pull request.

The workflow verifies:

- SDL3 dependency resolution
- CMake configuration
- Windows and Linux compilation
- CPU and graphics test execution

| Platform | Compiler | Build and Tests |
| -------- | -------- | --------------- |
| Windows  | MSVC     | Passed          |
| Ubuntu   | GCC      | Passed          |

## Compatibility

This project targets the standard CHIP-8 instruction set.

SUPER-CHIP and XO-CHIP extensions are outside the current scope.

Some interpreter-specific behavior, including shift instructions, memory transfers, sprite wrapping and keyboard waiting behavior, may differ from historical implementations.

Full compatibility across all CHIP-8 ROMs is not guaranteed. Interactive graphics and audio playback are not covered by the CI workflow.

## Learning Objectives

This project provided practical experience with:

- Computer architecture and virtual machines
- Bitwise operations and instruction decoding
- Memory management and binary file processing
- Real-time execution and timing synchronization
- Digital audio and waveform generation
- Software testing and debugging
- Cross-platform build systems
- Continuous integration

## References

- [How to Write an Emulator – CHIP-8 Interpreter](https://multigesture.net/articles/how-to-write-an-emulator-chip-8-interpreter/) — Laurence Muller
- [Timendus CHIP-8 Test Suite](https://github.com/Timendus/chip8-test-suite)
- [SDL3 Documentation](https://wiki.libsdl.org/SDL3/)
- [CMake Documentation](https://cmake.org/documentation/)

## Author

Rayene Bacha

Computer Science student at TU Darmstadt.

[GitHub](https://github.com/RayeneBACHA)
