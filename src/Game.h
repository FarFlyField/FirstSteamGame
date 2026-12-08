// Game.h — owns everything in the game and runs the main loop.
#pragma once

#include "Player.h"
#include "Window.h"

class Game {
public:
    Game();

    // Runs until the player closes the window.
    void run();

private:
    // Every game loop does the same three things, every frame:
    void handleInput();        // read the keyboard/mouse (global keys, e.g. fullscreen)
    void update(float dt);     // advance the world by dt seconds
    void draw() const;         // render the current state (changes nothing)

    static constexpr int kScreenWidth = 1280;
    static constexpr int kScreenHeight = 720;
    static constexpr int kTargetFps = 60;

    // Members are constructed in the order they are DECLARED here, and
    // destroyed in reverse. m_window must come first so the window exists
    // before anything else, and closes only after everything else is gone.
    Window m_window;
    Player m_player;
};
