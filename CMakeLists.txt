cmake_minimum_required(VERSION 3.20)

project(Chip8Emulator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find SDL3
set(SDL3_DIR "${CMAKE_CURRENT_SOURCE_DIR}/SDL3/cmake")

find_package(SDL3 REQUIRED CONFIG)


# CHIP-8 CPU library
add_library(chip8_core STATIC
	src/chip8.cpp
	include/chip8.h
)

target_include_directories(chip8_core PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Emulator executable
add_executable(chip8 src/main.cpp)

target_link_libraries(chip8 PRIVATE
	chip8_core
	SDL3::SDL3
)

# CPU tests
add_executable(cpu_tests tests/cpu_tests.cpp)
target_link_libraries(cpu_tests PRIVATE chip8_core)

# Graphics tests
add_executable(graphics_tests tests/graphics_tests.cpp)
target_link_libraries(graphics_tests PRIVATE chip8_core)

# Compiler warnings
if(MSVC)
    foreach(target chip8_core chip8 cpu_tests graphics_tests)
        target_compile_options(${target} PRIVATE /W4)
    endforeach()
endif()

# Copy SDL3.dll next to the executable
if(WIN32)
    add_custom_command(TARGET chip8 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3-shared>
            $<TARGET_FILE_DIR:chip8>
    )
endif()

# Register automated tests
enable_testing()

add_test(NAME CPU_Tests COMMAND cpu_tests)
add_test(NAME Graphics_Tests COMMAND graphics_tests)

set_tests_properties(CPU_Tests Graphics_Tests
    PROPERTIES WORKING_DIRECTORY
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/roms"
)