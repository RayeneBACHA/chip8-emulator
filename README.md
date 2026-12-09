\# CHIP-8 Emulator



A CHIP-8 emulator written from scratch in C++17 as a personal project to explore computer architecture, instruction decoding and low-level programming.



\## Features



\- Fetch-decode-execute cycle

\- 34 CHIP-8 instructions

\- Memory and register management

\- Stack and subroutine handling

\- XOR sprite rendering and collision detection

\- Keyboard instructions

\- Delay and sound timer logic

\- Automated CPU tests



\## Technologies



\- C++17

\- MSVC

\- Git

\- SDL3 (planned)



\## Build and test



```cmd

cl /std:c++17 /EHsc /W4 cpu\_tests.cpp chip8.cpp /Fe:cpu\_tests.exe

.\\cpu\_tests.exe

```



\## Roadmap



\- \[x] CPU architecture

\- \[x] Instruction set

\- \[x] Sprite rendering

\- \[x] CPU tests

\- \[ ] SDL3 integration

\- \[ ] Keyboard input

\- \[ ] Real-time execution

\- \[ ] Audio output

\- \[ ] Game compatibility testing



\## References



\[How to write an emulator — CHIP-8 interpreter](https://multigesture.net/articles/how-to-write-an-emulator-chip-8-interpreter/) by Laurence Muller.



