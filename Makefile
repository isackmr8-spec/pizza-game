# Makefile for Global Guess Adventure
# Simple build system for Windows, Linux, and macOS

# Project name
PROJECT_NAME = GlobalGuessAdventure

# Source files
SOURCES = src/main.c src/levels.c src/input.c src/graphics.c src/audio.c src/utils.c

# Object files
OBJECTS = $(SOURCES:.c=.o)

# Header files
HEADERS = src/levels.h src/input.h src/graphics.h src/audio.h src/utils.h

# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -std=c99 -I.
DEBUG_FLAGS = -g
RELEASE_FLAGS = -O2

# Platform-specific libraries
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Linux)
    LIBS = -lSDL2 -lSDL2_ttf -lSDL2_mixer -lm
endif

ifeq ($(UNAME_S),Darwin)
    LIBS = -lSDL2 -lSDL2_ttf -lSDL2_mixer -lm
endif

ifeq ($(findstring MINGW,$(UNAME_S)),MINGW)
    LIBS = -lSDL2 -lSDL2main -lSDL2_ttf -lSDL2_mixer
endif

ifeq ($(findstring MSYS,$(UNAME_S)),MSYS)
    LIBS = -lSDL2 -lSDL2main -lSDL2_ttf -lSDL2_mixer
endif

# Default target - build in release mode
all: release

# Debug build
debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(PROJECT_NAME)_debug

# Release build
release: CFLAGS += $(RELEASE_FLAGS)
release: $(PROJECT_NAME)

# Link the executable
$(PROJECT_NAME): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LIBS)
	@echo "Build complete: $@"

$(PROJECT_NAME)_debug: $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LIBS)
	@echo "Debug build complete: $@"

# Compile source files
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Run the game
run: release
	./$(PROJECT_NAME)

# Clean build files
clean:
	rm -f $(OBJECTS) $(PROJECT_NAME) $(PROJECT_NAME)_debug
	@echo "Clean complete"

# Install dependencies (Ubuntu/Debian)
install-deps-ubuntu:
	sudo apt-get update && sudo apt-get install -y libsdl2-dev libsdl2-ttf-dev libsdl2-mixer-dev

# Install dependencies (Fedora)
install-deps-fedora:
	sudo dnf install SDL2-devel SDL2_ttf-devel SDL2_mixer-devel

# Install dependencies (macOS with Homebrew)
install-deps-macos:
	brew install sdl2 sdl2_ttf sdl2_mixer

# Show help
help:
	@echo "Global Guess Adventure - Makefile Targets"
	@echo "==========================================="
	@echo "make all         - Build release version (default)"
	@echo "make debug       - Build debug version"
	@echo "make run         - Build and run the game"
	@echo "make clean       - Remove build files"
	@echo "make help        - Show this help message"
	@echo ""
	@echo "Dependency Installation:"
	@echo "make install-deps-ubuntu   - Ubuntu/Debian"
	@echo "make install-deps-fedora   - Fedora"
	@echo "make install-deps-macos    - macOS"

.PHONY: all debug release clean run help install-deps-ubuntu install-deps-fedora install-deps-macos

