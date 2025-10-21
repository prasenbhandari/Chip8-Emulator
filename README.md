# Chip-8 Emulator

A complete Chip-8 emulator written in C++ using Raylib for graphics, audio, and input handling.

## Features

- ✅ Full implementation of all 35 Chip-8 instructions
- ✅ 64x32 monochrome display with configurable scaling
- ✅ 16-key hexadecimal keypad input
- ✅ Sound timer with audio playback support
- ✅ Delay timer at 60Hz
- ✅ Stack operations with boundary checking
- ✅ Passes all Timendus chip8-test-suite quirks tests

## Requirements

- C++17 or later
- CMake 3.10+
- Raylib 5.5
- A C++ compiler (g++, clang, etc.)

## Building

```bash
# From the project root
mkdir -p build
cd build
cmake ..
make
```

## Usage

```bash
# Run from build directory
./chip8_emulator <path_to_rom>
```

## Keyboard Mapping

The Chip-8 has a 16-key hexadecimal keypad (0-F). The keys are mapped to your keyboard as follows:

```
Chip-8 Keypad:          Keyboard Mapping:
+-+-+-+-+               +-+-+-+-+
|1|2|3|C|               |1|2|3|4|
+-+-+-+-+               +-+-+-+-+
|4|5|6|D|               |Q|W|E|R|
+-+-+-+-+      -->      +-+-+-+-+
|7|8|9|E|               |A|S|D|F|
+-+-+-+-+               +-+-+-+-+
|A|0|B|F|               |Z|X|C|V|
+-+-+-+-+               +-+-+-+-+
```

### Technical Specifications
- **Memory**: 4KB (4096 bytes)
- **Display**: 64×32 pixels, monochrome
- **Registers**: 16 8-bit registers (V0-VF)
- **Stack**: 16 levels
- **Timers**: 60Hz delay and sound timers
- **Program Counter**: 16-bit
- **Index Register**: 16-bit (I)

## Known Behavior

- **Flickering**: Some games may appear to flicker. This is authentic Chip-8 behavior caused by the XOR drawing logic used for sprite animation.
- **Speed**: The emulator runs at 8 cycles per frame at 60 FPS (approximately 480 Hz), which is typical for Chip-8.

## References

- [Cowgod's Chip-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [Timendus Chip-8 Test Suite](https://github.com/Timendus/chip8-test-suite)
- [Raylib](https://www.raylib.com/)

## License

This project is open source and available for educational purposes.

## Author

Built as a learning project to understand emulator development and low-level programming concepts.
