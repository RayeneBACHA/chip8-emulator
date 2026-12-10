cmake_minimum_required(VERSION 3.20)

project(Chip8Emulator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Dependency management
option(CHIP8_FORCE_FETCH_SDL "Download the SDL3 from source" OFF)

if(NOT CHIP8_FORCE_FETCH_SDL)

    if(WIN32 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/SDL3/cmake/SDL3Config.cmake")
      set(SDL3_DIR "${CMAKE_CURRENT_SOURCE_DIR}/SDL3/cmake")
    endif()

    find_package(SDL3 QUIET CONFIG COMPONENTS SDL3-shared)
endif()

if (NOT TARGET SDL3::SDL3-shared)
    message(STATUS "Downloading SDL3...")
    
    include(FetchContent)

    set(SDL_SHARED ON CACHE BOOL "" FORCE)
    set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        SDl3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.4.22
	GIT_SHALLOW TRUE
)
    
    FetchContent_MakeAvailable(SDL3)

endif()

# CHIP-8 CPU Library
add_library(chip8_core STATIC
	src/chip8.cpp
	include/chip8.h
)

target_include_directories(chip8_core PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Emulator
add_executable(chip8 src/main.cpp)

target_link_libraries(chip8 PRIVATE
	chip8_core
	SDL3::SDL3-shared
)

# CPU Tests
add_executable(cpu_tests tests/cpu_tests.cpp)

target_link_libraries(cpu_tests PRIVATE chip8_core)

# Graphics tests
add_executable(graphics_tests tests/graphics_tests.cpp)
target_link_libraries(graphics_tests PRIVATE chip8_core)

# Compiler warnings
foreach(target chip8_core chip8 cpu_tests graphics_tests)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wpedantic
        )
    endif()
endforeach()

# Copy SDL3 DLL on Windows
if(WIN32)
    add_custom_command(TARGET chip8 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3-shared>
            $<TARGET_FILE_DIR:chip8>
    )
endif()

# Automated testing
enable_testing()

add_test(NAME CPU_Tests COMMAND cpu_tests)
add_test(NAME Graphics_Tests COMMAND graphics_tests)

set_tests_properties(CPU_Tests Graphics_Tests
    PROPERTIES WORKING_DIRECTORY
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/roms"
)