cmake_minimum_required(VERSION 3.10)

# Project name and version
project(Chip8Emulator VERSION 1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add compile options for better warnings
add_compile_options(-Wall -Wextra -Wpedantic)

# Find Raylib using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(RAYLIB REQUIRED raylib)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include/chip8)
include_directories(${RAYLIB_INCLUDE_DIRS})

# Source files
set(CHIP8_SOURCES
    src/chip8/chip8.cpp
)

# Create a library from the Chip8 source
add_library(chip8_lib ${CHIP8_SOURCES})

# Main executable
add_executable(chip8_emulator src/main.cpp)

# Link the library and raylib to the executable
target_link_libraries(chip8_emulator 
    chip8_lib 
    ${RAYLIB_LIBRARIES}
)

# Optional: Set output directory
set_target_properties(chip8_emulator PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/build
)
