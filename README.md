# 🌍 Global Guess Adventure

A cross-platform puzzle/strategy game built with C and SDL2, where players guess secret numbers, solve math puzzles, and progress through increasingly challenging levels.

## 📋 Table of Contents

- [Game Overview](#game-overview)
- [Features](#features)
- [Platform Support](#platform-support)
- [Building from Source](#building-from-source)
  - [Windows](#windows)
  - [Linux](#linux)
  - [macOS](#macos)
  - [WebAssembly (Browser)](#webassembly-browser)
- [Project Structure](#project-structure)
- [How to Play](#how-to-play)
- [Game Mechanics](#game-mechanics)
- [Customization](#customization)
- [License](#license)

---

## 🎮 Game Overview

**Global Guess Adventure** is a casual puzzle game where players must:
- Guess secret numbers within a given range
- Solve math equations (addition, subtraction, multiplication, division)
- Solve word/pattern puzzles
- Use hints wisely to maximize score
- Complete levels quickly for bonus points

### Target Audience
- All ages worldwide
- Puzzle and logic game enthusiasts
- Casual gamers looking for quick brain teasers

---

## ✨ Features

- **15+ Levels** with increasing difficulty
- **Multiple Puzzle Types**: Number guessing, math, word patterns
- **Hint System**: Limited hints per level with score penalty
- **Scoring System**: Points for correct answers, bonuses for speed
- **Timer Support**: Optional time limits for competitive play
- **Sound Effects**: Audio feedback for correct/wrong answers
- **Cross-Platform**: Windows, Linux, macOS, and Web Browser
- **Multi-language Ready**: UI strings easily translatable

---

## 💻 Platform Support

| Platform | Status | Compiler |
|----------|--------|----------|
| Windows 10/11 | ✅ Tested | GCC/MinGW |
| Linux | ✅ Tested | GCC |
| macOS | ✅ Compatible | Clang/GCC |
| Web Browser | ✅ via Emscripten | Emscripten |

---

## 🔨 Building from Source

### Prerequisites

You need the following installed:
- **C Compiler**: GCC, Clang, or MSVC
- **SDL2**: Simple DirectMedia Layer
- **SDL2_ttf**: TrueType font support
- **SDL2_mixer**: Audio playback

### Installing Dependencies

#### Windows (MSYS2/MinGW)
```bash
pacman -S mingw-w64-x86_64SDL2 mingw-w64-x86_64SDL2_ttf mingw-w64-x86_64SDL2_mixer mingw-w64-x86_64-gcc cmake
```

#### Linux (Ubuntu/Debian)
```bash
sudo apt-get install libsdl2-dev libsdl2-ttf-dev libsdl2-mixer-dev build-essential cmake
```

#### Linux (Fedora)
```bash
sudo dnf install SDL2-devel SDL2_ttf-devel SDL2_mixer-devel cmake gcc
```

#### macOS (Homebrew)
```bash
brew install sdl2 sdl2_ttf sdl2_mixer cmake
```

---

### Building Steps

#### Method 1: Using CMake (Recommended)

```bash
# Clone or navigate to the project directory
cd GlobalGuessAdventure

# Create build directory
mkdir build && cd build

# Configure
cmake ..

# Build
cmake --build . --config Release

# Run the game
./bin/GlobalGuessAdventure
```

#### Method 2: Direct Compilation

##### Windows (MinGW)
```bash
gcc main.c levels.c input.c graphics.c audio.c utils.c ^
    -o GlobalGuessAdventure ^
    -lSDL2 -lSDL2main -lSDL2_ttf -lSDL2_mixer ^
    -Iinclude -Llib
```

##### Linux/macOS
```bash
gcc main.c levels.c input.c graphics.c audio.c utils.c \
    -o GlobalGuessAdventure \
    -lSDL2 -lSDL2_ttf -lSDL2_mixer -lm
```

---

### WebAssembly (Browser) Build

To build for web browser playback:

```bash
# Install Emscripten if not already installed
# Follow instructions at https://emscripten.org/docs/getting_started/downloads.html

# Build for web
emcc main.c levels.c input.c graphics.c audio.c utils.c \
    -o index.html \
    -s USE_SDL=2 \
    -s USE_SDL_TTF=2 \
    -s USE_SDL_MIXER=2 \
    -s WASM=1 \
    --shell-file html_shell.html

# Serve with a local web server
python3 -m http.server 8000
# Open http://localhost:8000 in your browser
```

---

## 📁 Project Structure

```
GlobalGuessAdventure/
│
├── src/
│   ├── main.c          # Main game loop and entry point
│   ├── levels.c        # Level data and puzzle logic
│   ├── input.c        # Keyboard/mouse input handling
│   ├── graphics.c     # SDL2 graphics rendering
│   ├── audio.c        # Sound effects and music
│   └── utils.c        # Timer, scoring, and utilities
│
├── assets/            # Game assets (fonts, images, sounds)
│   ├── fonts/
│   ├── images/
│   └── sounds/
│
├── build/             # Compiled binaries (created during build)
│
├── CMakeLists.txt     # CMake build configuration
├── Makefile           # Alternative makefile
└── README.md          # This file
```

---

## 🎯 How to Play

1. **Start the Game**: Run `GlobalGuessAdventure`
2. **Title Screen**: Press ENTER to begin
3. **Gameplay**:
   - Read the puzzle description
   - Type your answer in the input box
   - Press ENTER to submit
   - Use H for hints (limited!)
4. **Scoring**:
   - Correct answer: +10 points + bonuses
   - Wrong answer: -1 point
   - Quick completion: Time bonus
   - Using hints: -5 points each
5. **Progress**: Complete all 15 levels to win!

### Controls

| Key | Action |
|-----|--------|
| ENTER | Submit answer / Next level |
| BACKSPACE | Delete character |
| H | Get hint |
| P | Pause game |
| ESC | Quit to title |

---

## 🧮 Game Mechanics

### Level Types

| Level Range | Type | Description |
|-------------|------|-------------|
| 1-5 | Number Guess | Guess number in range (1-50) |
| 6-10 | Math Puzzles | Solve equations |
| 11-15 | Word Puzzles | Guess the word from pattern |
| 16+ | Mixed | Random challenge type |

### Scoring Formula

```
Level Score = Base (10) + Attempt Bonus - Hint Penalty + Time Bonus

Where:
- Attempt Bonus = (Max Attempts - Attempts Used) × 2
- Hint Penalty = Hints Used × 5
- Time Bonus = (Time Left / Time Limit) × 10
```

---

## 🎨 Customization

### Adding More Levels

Edit `src/levels.c` and extend the `init_levels()` function:

```c
/* Example: Adding a new level */
Level* new_level = &g_levels[g_total_levels];
new_level->level_number = g_total_levels + 1;
new_level->type = LEVEL_TYPE_NUMBER_GUESS;
new_level->min_range = 1;
new_level->max_range = 100;
new_level->hints_available = 3;
new_level->max_attempts = 10;
// ... continue setup
g_total_levels++;
```

### Adding Sound Effects

Place `.wav`, `.mp3`, or `.ogg` files in `assets/sounds/` and update the loading code in `src/audio.c`.

### Changing Colors

Edit color definitions in `src/graphics.h`:

```c
#define COLOR_BG_BLUE       135, 206, 235, 255
#define COLOR_YELLOW        255, 255, 0, 255
```

---

## 📄 License

This project is provided as-is for educational and personal use.

---

## 🤝 Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Submit a pull request

---

## 📞 Support

For issues or questions:
- Check the source code comments
- Review SDL2 documentation at https://wiki.libsdl.org/
- Open an issue on GitHub

---

**Enjoy playing Global Guess Adventure! 🎉**

