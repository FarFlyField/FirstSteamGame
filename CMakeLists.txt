# CMakeLists.txt — the "recipe" that tells CMake how to build the game.
# CMake reads this file and generates a real build system for your machine
# (a Visual Studio solution on Windows, Makefiles/Ninja on Linux, etc.).

cmake_minimum_required(VERSION 3.25)

project(FirstSteamGame
    VERSION 0.1.0
    LANGUAGES CXX C   # raylib itself is written in C, our game is C++
)

# ---------------------------------------------------------------------------
# Language standard: modern C++20, no compiler-specific extensions.
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# Dependencies: download raylib automatically the first time you configure.
# FetchContent grabs a pinned version from GitHub, so everyone building the
# project gets exactly the same library. No manual installs needed.
# ---------------------------------------------------------------------------
include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)  # we don't need raylib's examples
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        6.2          # pin an exact release; bump deliberately
    GIT_SHALLOW    TRUE
    SYSTEM                      # treat raylib headers as third-party: hide their warnings, keep ours
)
FetchContent_MakeAvailable(raylib)

# ---------------------------------------------------------------------------
# Our game executable.
# ---------------------------------------------------------------------------
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Game.cpp
    src/Game.h
    src/Player.cpp
    src/Player.h
    src/Enemy.cpp
    src/Enemy.h
    src/WaveManager.cpp
    src/WaveManager.h
    src/Menu.cpp
    src/Menu.h
    src/Bullet.h
    src/Pickup.h
    src/Random.h
    src/Window.h
)

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Turn on lots of compiler warnings. Warnings are free bug reports:
# treat them as things to fix, not noise to ignore.
if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /permissive-)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

# Make "FirstSteamGame" the default project when Visual Studio opens the solution.
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
