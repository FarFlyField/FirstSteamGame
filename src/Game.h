// Game.h — owns everything in the game and runs the main loop.
#pragma once

#include "Bullet.h"
#include "Enemy.h"
#include "Menu.h"
#include "Pickup.h"
#include "Player.h"
#include "WaveManager.h"
#include "Window.h"

#include <vector>

// The game is always in exactly one of these "states". Each state reacts to
// input and draws the screen differently. This pattern is called a
// "state machine", and almost every game is built around one.
enum class GameState {
    MainMenu,
    Playing,
    Paused,
    GameOver,
};

class Game {
public:
    Game();

    // Runs until the player quits or closes the window.
    void run();

private:
    // Every game loop does the same three things, every frame:
    void handleInput();        // global keys (fullscreen) and menu input
    void update(float dt);     // advance the world by dt seconds
    void draw() const;         // render the current state (changes nothing)

    // Gameplay helpers, called from update() while Playing.
    void startNewGame();
    void updatePlaying(float dt);
    void handleCollisions();
    void removeDeadObjects();
    void endGame();

    // Drawing helpers, called from draw().
    void drawWorld() const;
    void drawHud() const;
    void drawMainMenu() const;
    void drawPauseScreen() const;
    void drawGameOverScreen() const;

    // High score is saved to a small text file next to the game.
    static int loadHighScore();
    static void saveHighScore(int score);

    [[nodiscard]] Rectangle arena() const;

    static constexpr int kScreenWidth = 1280;
    static constexpr int kScreenHeight = 720;
    static constexpr int kTargetFps = 60;

    // Members are constructed in the order they are DECLARED here, and
    // destroyed in reverse. m_window must come first so the window exists
    // before anything else, and closes only after everything else is gone.
    Window m_window;

    GameState m_state = GameState::MainMenu;
    bool m_quitRequested = false;

    // The world. std::vector is C++'s resizable array: it grows as we
    // push_back() new items and shrinks as we erase dead ones.
    Player m_player;
    std::vector<Bullet> m_bullets;
    std::vector<Enemy> m_enemies;
    std::vector<Pickup> m_pickups;
    WaveManager m_waves;

    int m_score = 0;
    int m_highScore = 0;
    bool m_newHighScore = false;  // did the last game beat the old record?
    float m_shakeTimer = 0.0f;    // > 0 while the screen is shaking after a hit

    Menu m_mainMenu;
    Menu m_pauseMenu;
    Menu m_gameOverMenu;
};
