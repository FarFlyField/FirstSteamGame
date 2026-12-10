# FirstSteamGame

A small 2D arena survival shooter written in modern C++20 with [raylib](https://www.raylib.com/),
built with CMake. The long-term goal is to ship it on Steam.

Current state: a complete, small, playable game. Survive endless waves of enemies that get bigger and faster.
Shoot them for points, grab the green health packs they sometimes drop, and try to beat your best score.

What's in it:
- A main menu, pause menu and game-over screen (keyboard or mouse)
- Twin-stick style controls: WASD to move, mouse to aim, hold left click to fire
- Three enemy types: **Chasers** (red), fast **Runners** (orange, from wave 2) and tough **Tanks** (purple, from wave 3)
- Waves with a short break between them; each wave has more enemies that spawn faster
- 5 hit points with a moment of invincibility after each hit, screen shake, hit flashes
- Score, plus a high score saved to `highscore.txt` next to the game

## Building on Windows

### Prerequisites (one-time setup)

You need three things. CMake does **not** come with Git, so having Git Bash is not enough.

1. **Visual Studio 2022 or newer** (e.g. Visual Studio 2026; the free Community edition is fine): <https://visualstudio.microsoft.com/vs/community/>.
   In the installer, tick the **"Desktop development with C++"** workload and click Install.
   This one workload gives you everything the build needs:
   - **MSVC**, the C++ compiler
   - **CMake**, the build tool (it's bundled; you don't install it separately)
   - **Developer PowerShell for VS**, a terminal where `cmake` and the compiler are already on the PATH

   Already have Visual Studio? Open the **Visual Studio Installer**, click **Modify**, and make sure that workload is ticked.
2. **Git** (`git --version` should print a version). CMake uses it to download raylib on the first build.
   You already have this if you cloned the repo.
3. An internet connection for the first configure (to download raylib). After that it's cached in `build/`.

**Check it worked:** search the Start menu for **"Developer PowerShell"**, open it, and run `cmake --version`.
It should print `cmake version 3.25` or newer.

> **Don't use Git Bash (MINGW64) for building.** Git Bash doesn't know where Visual Studio put CMake,
> so you'll get `cmake: command not found`. It also treats `\` as an escape character, so
> `.\build\Debug\FirstSteamGame.exe` turns into nonsense. Keep using Git Bash for `git` commands if you like,
> but build in **Developer PowerShell for VS**.

### Build and run (command line)

In **Developer PowerShell for VS**:

```powershell
cd C:\path\to\FirstSteamGame

cmake --preset windows                 # 1. configure: makes a 64-bit Visual Studio solution in build\ (first run downloads raylib)
cmake --build --preset windows-debug   # 2. compile
.\build\Debug\FirstSteamGame.exe       # 3. play
```

You only need step 1 again if you add new files to `CMakeLists.txt`. After editing code, just repeat steps 2 and 3.

The `windows` preset uses **Visual Studio 2026** and always builds **64-bit (x64)**, whatever your terminal defaults to.
On **Visual Studio 2022**, use `cmake --preset windows-vs2022` and `cmake --build --preset windows-vs2022-debug` instead.

**If a build gets into a weird state** (for example after switching presets or Visual Studio versions, or link errors
like `LNK4272 ... machine type 'x86' conflicts with ... 'x64'`), delete the build folder and start again from step 1:

```powershell
Remove-Item -Recurse -Force build
```

### Build and run (Visual Studio IDE)

1. In Visual Studio, choose **File → Open → Folder...** and pick the `FirstSteamGame` folder (the one with `CMakeLists.txt`).
2. In the toolbar's **configuration dropdown**, pick **"Visual Studio IDE: x64 Debug"** (preset `ide-debug`).
   It's first in the list, so it's usually already selected. Wait for the Output window to say *CMake generation finished*.
   (Don't pick the `windows` presets here: those are for the command line and Visual Studio can't launch them from Open Folder.)
3. In the **startup item dropdown** (the green ▶ button), pick **FirstSteamGame.exe**.
4. Press **F5** to build and run with the debugger, or **Ctrl+F5** to run without it.

The IDE builds into `out\build\ide-debug\`, separately from the command-line `build\` folder, so the two never get in each other's way.
If Visual Studio gets confused, use **Project → Delete Cache and Reconfigure**.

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
| Mouse | Aim |
| Left mouse button (hold) | Shoot |
| Esc or P | Pause / resume |
| W/S or arrows + Enter, or mouse click | Pick a menu option |
| F11 | Toggle fullscreen |

## Project layout

```
CMakeLists.txt        Build recipe: C++ standard, warnings, downloads raylib
CMakePresets.json     Named build configurations ("ide-debug", "windows", "default", ...)
src/main.cpp          Program entry point: creates the Game and runs it
src/Game.h/.cpp       The game loop, the state machine (menu/playing/paused/game over), collisions, HUD
src/Player.h/.cpp     The player: movement, aiming, shooting, health
src/Enemy.h/.cpp      Enemy types and their stats, chasing the player
src/WaveManager.h/.cpp  When and where enemies spawn; the difficulty curve
src/Menu.h/.cpp       A reusable list of buttons used by all three menus
src/Bullet.h          A projectile (small struct, all in the header)
src/Pickup.h          The health pack enemies drop
src/Random.h          Random-number helpers built on <random>
src/Window.h          RAII wrapper that opens/closes the raylib window
```

## Reading the code (a suggested order)

If you're learning C++ with this project, read the files in this order. Each one builds on ideas from the one before,
and the comments explain new C++ features the first time they appear.

1. **`main.cpp`** and **`Window.h`**: where the program starts, and RAII (cleanup that happens automatically).
2. **`Bullet.h`**: a `struct`, default member values, `static constexpr` constants.
3. **`Player.h` / `Player.cpp`**: classes, header vs. source files, `const` functions, passing by reference (`&`).
4. **`Enemy.h` / `Enemy.cpp`**: `enum class`, `switch`, a stats struct to keep balance numbers in one place.
5. **`Random.h`** and **`WaveManager.cpp`**: `<random>`, `namespace`, `emplace_back`, a difficulty curve.
6. **`Menu.cpp`**: `std::vector<std::string>`, `std::move`, handling keyboard and mouse.
7. **`Game.cpp`**: it all comes together. Look at `update()` (the state machine), `handleCollisions()`
   (circle-vs-circle collision) and `removeDeadObjects()` (lambdas and `std::erase_if`).

**Want to tweak the game?** The most fun numbers to change are in `statsFor()` in `Enemy.cpp` (enemy speed, size,
health, points), `startNextWave()` in `WaveManager.cpp` (how hard waves get), and the constants at the top of `Player.h`
(speed, fire rate, health).
