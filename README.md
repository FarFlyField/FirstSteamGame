# FirstSteamGame

A small 2D arena survival shooter written in modern C++20 with [raylib](https://www.raylib.com/),
built with CMake. The long-term goal is to ship it on Steam.

Current state: a window, a game loop, and a player square you move with **WASD**.

## Building on Windows

### One-time setup

1. Install **Visual Studio 2022** (the free Community edition is fine).
   In the installer, tick the **"Desktop development with C++"** workload.
   That gives you the compiler (MSVC) and CMake.
2. Make sure **Git** is installed (`git --version` in a terminal). CMake uses it to
   download raylib the first time you build.

### Build and run (command line)

Open **"Developer PowerShell for VS 2022"** (from the Start menu), then:

```powershell
cd C:\path\to\FirstSteamGame

cmake --preset windows                 # 1. configure: generates build\FirstSteamGame.sln (first run downloads raylib)
cmake --build --preset windows-debug   # 2. compile
.\build\Debug\FirstSteamGame.exe       # 3. play
```

You only need step 1 again if you add new files to `CMakeLists.txt`. After editing code, just repeat steps 2 and 3.

### Build and run (Visual Studio IDE)

After running step 1 above once, open `build\FirstSteamGame.sln` in Visual Studio and press **F5**
(Run with debugger) or **Ctrl+F5** (Run without debugger). `FirstSteamGame` is already set as the startup project.

## Building on Linux / macOS

```bash
cmake --preset default
cmake --build --preset default
./build/FirstSteamGame
```

On Linux you need the X11/OpenGL dev packages first, e.g. on Ubuntu:
`sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev`.

## Controls

| Key | Action |
| --- | --- |
| W A S D | Move |
| F11 | Toggle fullscreen |
| Esc | Quit |

## Project layout

```
CMakeLists.txt      Build recipe: C++ standard, warnings, downloads raylib
CMakePresets.json   Named build configurations ("windows", "default")
src/main.cpp        Program entry point: creates the Game and runs it
src/Game.h/.cpp     Owns the window and the player; runs the game loop
src/Player.h/.cpp   The player square: input, movement, drawing
src/Window.h        RAII wrapper that opens/closes the raylib window
```
