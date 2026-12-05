# 1A2B CLI

A command-line version of the 1A2B number guessing game (similar to Mastermind) written in C++20.

## Overview

1A2B is a classic number guessing game. The system randomly generates a 4-digit password (without duplicate digits, first digit is not zero), and players need to guess the password in as few rounds as possible.

The game provides feedback in the form of "xAyB":
- **A**: Correct digit and correct position
- **B**: Correct digit but wrong position

### Game Features

- 🎨 Colorful terminal output (green for A, yellow for B)
- 📖 Built-in help system (type `/help` to view rules)
- 🖥️ Cross-platform support (Windows / Linux / macOS)
- ⚡ Using C++20 standard
- 🔧 CMake build system
- 📦 Automatic configuration file copying

## Implementation Details

### Core Features

- **Random Number Generation**: Uses `std::mt19937` and `std::sample` to generate 4 non-repeating digits
- **Answer Space**: Generates 4-digit numbers from 1000-9999 without duplicate digits and non-zero first digit (total 4536 possibilities)
- **Input Validation**: Checks if input is a 4-digit number with non-zero first digit
- **Feedback Calculation**: Precisely calculates the count of A and B
  - Iterates through each position, same position and same digit counts as A
  - Uses count arrays to track each digit's occurrences and calculates B

### Technology Stack

- **Language**: C++20
- **Build System**: CMake 3.16+
- **Platform Features**:
  - Windows: Uses `conio.h` and `chcp 65001` for Chinese support
  - Unix/Linux/macOS: Uses `termios` for terminal control
- **Dependencies**: Only standard library (`<iostream>`, `<random>`, `<algorithm>`, `<fstream>`, etc.)

### File Structure

```
1A2B/
├── CMakeLists.txt          # CMake build configuration
├── main.cpp                # Main program source code
├── Config/
│   └── rules.txt           # Game rules documentation
└── README.md               # Project documentation
```

## Building

### Prerequisites

- CMake 3.16 or higher
- C++20 supported compiler (GCC 10+, Clang 10+, MSVC 2019+)
- Windows users recommended to install Visual Studio 2019 or later

### Build Steps

#### 1. Using CMake (Recommended)

```bash
# Create build directory
mkdir build
cd build

# Generate build files (Windows)
cmake .. -G "Visual Studio 16 2019" -A x64

# Or use MinGW (Windows)
cmake .. -G "MinGW Makefiles"

# Or use Unix Makefiles (Linux/macOS)
cmake .. -G "Unix Makefiles"

# Build
cmake --build . --config Debug    # Debug mode
cmake --build . --config Release  # Release mode
```

#### 2. Using MSVC Direct Compile (Windows)

```cmd
cl /EHsc /std:c++20 /O2 main.cpp /Fe:1A2B.exe
```

#### 3. Using MinGW (Windows)

```bash
g++ -std=c++20 -O2 main.cpp -o 1A2B.exe
```

### Running the Game

After building, the executable is located at:
- Windows: `build/Debug/1A2B.exe` or `build/Release/1A2B.exe`
- Linux/macOS: `build/1A2B`

```bash
# Windows
.\1A2B.exe

# Linux/macOS
./1A2B
```

On first run, the program automatically copies the `Config` directory to the executable's location.

## Known Issues

1. **Windows Chinese Encoding**: In some terminal environments, Chinese characters may appear garbled. It is recommended to use Windows Terminal or a UTF-8 supported terminal.

2. **Input Buffer**: On Unix systems, after forcibly exiting with `Ctrl+C`, the input buffer may need to be manually cleared.

3. **Fullscreen Mode**: On Windows, pressing ESC to return to the main menu may not fully restore the terminal to its normal state (depends on the terminal emulator).

4. **Concurrent Access**: The Config/rules.txt file may have race conditions in a multi-threaded environment (current version is single-threaded, not affected).

## Contributing

Issues and Pull Requests are welcome!

### Development Workflow

1. Fork this repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### Code Style

- Use C++20 standard
- Follow Google C++ Style Guide
- Add necessary comments
- Update relevant documentation

### Suggested Improvements

- [ ] Add network multiplayer mode
- [ ] Support custom difficulty (duplicate digits, digit count, etc.)
- [ ] Add game history/record functionality
- [ ] Support more terminal themes
- [ ] Add unit tests
- [ ] Optimize mobile terminal compatibility

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- 1A2B game rules are inspired by the classic number guessing game
- CMake build system reference from CMake official documentation
- Terminal color codes reference from ANSI escape codes specification

## Contact

For questions or suggestions, please contact via:

- Submit an [Issue](https://github.com/yourusername/1A2B/issues)
- Send email to your.email@example.com

---

**Enjoy the game! 🎉**
