// Game.cpp — the game loop.
#include "Game.h"

#include <raylib.h>

Game::Game()
    : m_window{kScreenWidth, kScreenHeight, "First Steam Game", kTargetFps}
    , m_player{Vector2{kScreenWidth / 2.0f, kScreenHeight / 2.0f}}  // start in the center
{
}

void Game::run()
{
    while (!m_window.shouldClose()) {  // true when the user presses Esc or clicks X
        const float dt = GetFrameTime();  // seconds since last frame (~0.0167 at 60 FPS)

        handleInput();
        update(dt);
        draw();
    }
}

void Game::handleInput()
{
    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreen();
    }
}

void Game::update(float dt)
{
    const Rectangle arena{0.0f, 0.0f, static_cast<float>(kScreenWidth), static_cast<float>(kScreenHeight)};
    m_player.update(dt, arena);
}

void Game::draw() const
{
    BeginDrawing();
    ClearBackground(Color{20, 20, 30, 255});  // dark blue-gray arena floor

    m_player.draw();

    DrawText("WASD to move  |  F11 fullscreen  |  Esc to quit", 10, 10, 20, RAYWHITE);
    DrawFPS(kScreenWidth - 90, 10);

    EndDrawing();
}
