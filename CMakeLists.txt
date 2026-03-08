cmake_minimum_required(VERSION 3.10)
project(GlobalGuessAdventure C)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Set output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Find SDL2
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(SDL2_mixer REQUIRED)

# Find SQLite3 (optional - will use in-memory fallback if not found)
find_package(SQLite3 QUIET)

# Source files
set(SOURCES
    src/main.c
    src/levels.c
    src/input.c
    src/graphics.c
    src/audio.c
    src/utils.c
    src/db.c
)

# Header files
set(HEADERS
    src/levels.h
    src/input.h
    src/graphics.h
    src/audio.h
    src/utils.h
    src/db.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE 
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_TTF_INCLUDE_DIRS}
    ${SDL2_MIXER_INCLUDE_DIRS}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${SDL2_LIBRARIES}
    ${SDL2_TTF_LIBRARIES}
    ${SDL2_MIXER_LIBRARIES}
)

# Link SQLite3 if available
if(SQLite3_FOUND)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${SQLITE3_LIBRARIES})
    target_compile_definitions(${PROJECT_NAME} PRIVATE HAVE_SQLITE3)
    message(STATUS "SQLite3 support: ENABLED")
else()
    message(STATUS "SQLite3 support: DISABLED (using in-memory fallback)")

# Platform-specific settings
if(WIN32)
    # Windows-specific settings
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

if(UNIX AND NOT APPLE)
    # Linux-specific settings
    target_link_libraries(${PROJECT_NAME} PRIVATE m)
endif()

if(APPLE)
    # macOS-specific settings
    target_link_libraries(${PROJECT_NAME} PRIVATE
        "-framework CoreFoundation"
        "-framework CoreAudio"
    )
endif()

# Enable debugging symbols
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(${PROJECT_NAME} PRIVATE -g)
endif()

# Print configuration info
message(STATUS "========================================")
message(STATUS "Global Guess Adventure - Build Configuration")
message(STATUS "========================================")
message(STATUS "SDL2 Include: ${SDL2_INCLUDE_DIRS}")
message(STATUS "SDL2 Library: ${SDL2_LIBRARIES}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "========================================")

