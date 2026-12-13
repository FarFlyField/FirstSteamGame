// Game.cpp — the game loop, the state machine, collisions and the HUD.
#include "Game.h"

#include "Random.h"

#include <raylib.h>
#include <raymath.h>

#include <algorithm>  // std::max
#include <fstream>    // std::ifstream, std::ofstream (reading/writing files)
#include <string>     // std::to_string

namespace {
// Things in an unnamed namespace are private to this .cpp file.

constexpr const char* kHighScoreFile = "highscore.txt";

// Draw text centered horizontally on `centerX`.
void drawCenteredText(const char* text, float centerX, float y, int fontSize, Color color)
{
    const int width = MeasureText(text, fontSize);
    DrawText(text, static_cast<int>(centerX) - width / 2, static_cast<int>(y), fontSize, color);
}

}  // namespace

Game::Game()
    : m_window{kScreenWidth, kScreenHeight, "First Steam Game", kTargetFps}
    , m_player{Vector2{kScreenWidth / 2.0f, kScreenHeight / 2.0f}}  // start in the center
    , m_highScore{loadHighScore()}
    , m_mainMenu{{"Play", "Quit"}, kScreenWidth / 2.0f, 330.0f}
    , m_pauseMenu{{"Resume", "Main Menu", "Quit"}, kScreenWidth / 2.0f, 300.0f}
    , m_gameOverMenu{{"Play Again", "Main Menu", "Quit"}, kScreenWidth / 2.0f, 380.0f}
{
    // By default raylib closes the window when Esc is pressed. We want Esc
    // to pause instead, so we turn that off. KEY_NULL means "no exit key".
    SetExitKey(KEY_NULL);
}

void Game::run()
{
    // shouldClose() is true when the window's X button is clicked.
    while (!m_window.shouldClose() && !m_quitRequested) {
        // Seconds since last frame (~0.0167 at 60 FPS). Capped so that if the
        // game freezes for a moment (e.g. dragging the window), things don't
        // teleport through walls when it resumes.
        const float dt = std::min(GetFrameTime(), 0.05f);

        handleInput();
        update(dt);
        draw();
    }
}

// ---------------------------------------------------------------------------
// Input
// ---------------------------------------------------------------------------

void Game::handleInput()
{
    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreen();
    }

    // Esc (or P) toggles pause while in a game.
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P)) {
        if (m_state == GameState::Playing) {
            m_state = GameState::Paused;
            m_pauseMenu.resetSelection();
        } else if (m_state == GameState::Paused) {
            m_state = GameState::Playing;
        }
    }
}

// ---------------------------------------------------------------------------
// Update: what happens each frame depends on the current state.
// ---------------------------------------------------------------------------

void Game::update(float dt)
{
    switch (m_state) {
        case GameState::MainMenu:
            switch (m_mainMenu.update()) {
                case 0: startNewGame(); break;
                case 1: m_quitRequested = true; break;
                default: break;  // Menu::kNone: nothing chosen this frame
            }
            break;

        case GameState::Playing:
            updatePlaying(dt);
            break;

        case GameState::Paused:
            // Note: the world is NOT updated here, so everything stays frozen.
            switch (m_pauseMenu.update()) {
                case 0: m_state = GameState::Playing; break;
                case 1: m_state = GameState::MainMenu; m_mainMenu.resetSelection(); break;
                case 2: m_quitRequested = true; break;
                default: break;
            }
            break;

        case GameState::GameOver:
            switch (m_gameOverMenu.update()) {
                case 0: startNewGame(); break;
                case 1: m_state = GameState::MainMenu; m_mainMenu.resetSelection(); break;
                case 2: m_quitRequested = true; break;
                default: break;
            }
            break;
    }
}

void Game::startNewGame()
{
    // Reset everything a game changes. Assigning a fresh Player is the
    // simplest way to reset all of its members at once.
    m_player = Player{Vector2{kScreenWidth / 2.0f, kScreenHeight / 2.0f}};
    m_bullets.clear();
    m_enemies.clear();
    m_pickups.clear();
    m_waves.reset();
    m_score = 0;
    m_newHighScore = false;
    m_shakeTimer = 0.0f;
    m_state = GameState::Playing;
}

void Game::updatePlaying(float dt)
{
    m_shakeTimer = std::max(0.0f, m_shakeTimer - dt);

    // 1. Move everything.
    m_player.update(dt, arena(), m_bullets);
    m_waves.update(dt, m_enemies, arena());

    // A "range-based for loop": runs once for every element in the vector.
    // "auto&" means "a reference to each element, whatever its type is", so
    // changes we make affect the element inside the vector, not a copy.
    for (auto& bullet : m_bullets) {
        bullet.update(dt);
        // Bullets that leave the arena are no longer needed.
        if (!CheckCollisionPointRec(bullet.position, arena())) {
            bullet.alive = false;
        }
    }
    for (auto& enemy : m_enemies) {
        enemy.update(dt, m_player.position());
    }
    for (auto& pickup : m_pickups) {
        pickup.update(dt);
    }

    // 2. Find out what touched what.
    handleCollisions();

    // 3. Clean up anything that died this frame.
    removeDeadObjects();

    // 4. Did the player die?
    if (m_player.isDead()) {
        endGame();
    }
}

void Game::handleCollisions()
{
    // Every object here is treated as a circle, which makes collision easy:
    // two circles overlap when the distance between their centers is less
    // than the sum of their radii. raylib's CheckCollisionCircles does that.

    // Bullets vs enemies.
    for (auto& bullet : m_bullets) {
        for (auto& enemy : m_enemies) {
            if (!bullet.alive) break;            // this bullet already hit something
            if (enemy.isDead()) continue;        // don't shoot corpses
            if (CheckCollisionCircles(bullet.position, Bullet::kRadius, enemy.position(), enemy.radius())) {
                bullet.alive = false;
                enemy.takeDamage(Bullet::kDamage);
                if (enemy.isDead()) {
                    m_score += enemy.scoreValue();
                    if (rng::chance(Pickup::kDropChance)) {
                        m_pickups.push_back(Pickup{enemy.position()});
                    }
                }
            }
        }
    }

    // Enemies vs player.
    for (const auto& enemy : m_enemies) {
        if (!enemy.isDead() &&
            CheckCollisionCircles(enemy.position(), enemy.radius(), m_player.position(), m_player.radius())) {
            const int healthBefore = m_player.health();
            m_player.takeDamage(1);  // ignored if the player is still invincible
            if (m_player.health() < healthBefore) {
                m_shakeTimer = 0.25f;
            }
        }
    }

    // Enemies vs enemies: push overlapping enemies apart so they spread out
    // instead of merging into one blob. Each pair is checked once (j > i).
    for (std::size_t i = 0; i < m_enemies.size(); ++i) {
        for (std::size_t j = i + 1; j < m_enemies.size(); ++j) {
            Enemy& a = m_enemies[i];
            Enemy& b = m_enemies[j];
            const Vector2 delta = Vector2Subtract(b.position(), a.position());
            const float distance = Vector2Length(delta);
            const float minDistance = a.radius() + b.radius();
            if (distance > 0.0f && distance < minDistance) {
                // Move each one half of the overlap, in opposite directions.
                const Vector2 push = Vector2Scale(delta, (minDistance - distance) / distance * 0.5f);
                a.nudge(Vector2Negate(push));
                b.nudge(push);
            }
        }
    }

    // Player vs pickups.
    for (auto& pickup : m_pickups) {
        if (pickup.alive && m_player.health() < Player::kMaxHealth &&
            CheckCollisionCircles(pickup.position, Pickup::kRadius, m_player.position(), m_player.radius())) {
            m_player.heal(Pickup::kHealAmount);
            pickup.alive = false;
        }
    }
}

void Game::removeDeadObjects()
{
    // std::erase_if (C++20) removes every element for which the function
    // returns true. The [](...) { ... } part is a "lambda": a small unnamed
    // function written right where it's needed.
    std::erase_if(m_bullets, [](const Bullet& b) { return !b.alive; });
    std::erase_if(m_enemies, [](const Enemy& e) { return e.isDead(); });
    std::erase_if(m_pickups, [](const Pickup& p) { return !p.alive; });
}

void Game::endGame()
{
    if (m_score > m_highScore) {
        m_highScore = m_score;
        m_newHighScore = true;
        saveHighScore(m_highScore);
    }
    m_state = GameState::GameOver;
    m_gameOverMenu.resetSelection();
}

Rectangle Game::arena() const
{
    return Rectangle{0.0f, 0.0f, static_cast<float>(kScreenWidth), static_cast<float>(kScreenHeight)};
}

// ---------------------------------------------------------------------------
// High score file
// ---------------------------------------------------------------------------

int Game::loadHighScore()
{
    // std::ifstream opens a file for reading. If it doesn't exist (first
    // launch), the stream is in a "failed" state and the >> read does nothing.
    std::ifstream file{kHighScoreFile};
    int score = 0;
    file >> score;
    return score;
    // No need to close the file: ifstream's destructor does it. RAII again!
}

void Game::saveHighScore(int score)
{
    std::ofstream file{kHighScoreFile};  // opens (and empties) the file for writing
    file << score << '\n';
}

// ---------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------

void Game::draw() const
{
    BeginDrawing();
    ClearBackground(Color{20, 20, 30, 255});  // dark blue-gray arena floor

    switch (m_state) {
        case GameState::MainMenu:
            drawMainMenu();
            break;
        case GameState::Playing:
            drawWorld();
            drawHud();
            break;
        case GameState::Paused:
            drawWorld();  // keep showing the frozen game underneath
            drawHud();
            drawPauseScreen();
            break;
        case GameState::GameOver:
            drawWorld();
            drawGameOverScreen();
            break;
    }

    EndDrawing();
}

void Game::drawWorld() const
{
    // A Camera2D lets us shift everything we draw. We use it for screen shake:
    // while m_shakeTimer > 0, the camera jumps a few pixels at random each frame.
    Camera2D camera{};
    camera.zoom = 1.0f;
    if (m_shakeTimer > 0.0f) {
        const float strength = 8.0f * (m_shakeTimer / 0.25f);  // fades out as the timer runs down
        camera.offset = Vector2{rng::range(-strength, strength), rng::range(-strength, strength)};
    }

    BeginMode2D(camera);

    // A faint grid so movement is easier to see.
    for (int x = 0; x < kScreenWidth; x += 64) {
        DrawLine(x, 0, x, kScreenHeight, Color{35, 35, 50, 255});
    }
    for (int y = 0; y < kScreenHeight; y += 64) {
        DrawLine(0, y, kScreenWidth, y, Color{35, 35, 50, 255});
    }

    // Draw order matters: later things are drawn on top of earlier ones.
    for (const auto& pickup : m_pickups) pickup.draw();
    for (const auto& enemy : m_enemies) enemy.draw();
    for (const auto& bullet : m_bullets) bullet.draw();
    if (!m_player.isDead()) m_player.draw();

    EndMode2D();
}

void Game::drawHud() const
{
    // Health: one heart (circle) per point of health, outlines for lost ones.
    for (int i = 0; i < Player::kMaxHealth; ++i) {
        const Vector2 center{24.0f + static_cast<float>(i) * 30.0f, 26.0f};
        if (i < m_player.health()) {
            DrawCircleV(center, 11.0f, RED);
        } else {
            DrawCircleLinesV(center, 11.0f, MAROON);
        }
    }

    // std::to_string turns a number into text; "+" joins strings together.
    const std::string scoreText = "Score: " + std::to_string(m_score);
    const std::string waveText = "Wave " + std::to_string(m_waves.wave());
    const std::string bestText = "Best: " + std::to_string(m_highScore);
    DrawText(scoreText.c_str(), 180, 14, 24, RAYWHITE);
    drawCenteredText(waveText.c_str(), kScreenWidth / 2.0f, 14.0f, 24, RAYWHITE);
    DrawText(bestText.c_str(), kScreenWidth - 260, 14, 24, GRAY);
    DrawFPS(kScreenWidth - 90, kScreenHeight - 28);

    // Big banner while waiting for the next wave.
    if (m_waves.inBreak()) {
        const std::string banner = "Wave " + std::to_string(m_waves.wave() + 1);
        drawCenteredText(banner.c_str(), kScreenWidth / 2.0f, kScreenHeight / 2.0f - 120.0f, 60, GOLD);
        if (m_waves.wave() == 0) {
            drawCenteredText("WASD move  |  Mouse aim  |  Hold left click to shoot  |  Esc pause",
                             kScreenWidth / 2.0f, kScreenHeight / 2.0f + 80.0f, 22, LIGHTGRAY);
        } else {
            drawCenteredText("Wave cleared!", kScreenWidth / 2.0f, kScreenHeight / 2.0f - 50.0f, 28, LIGHTGRAY);
        }
    }
}

void Game::drawMainMenu() const
{
    drawCenteredText("ARENA SHOOTER", kScreenWidth / 2.0f, 140.0f, 72, SKYBLUE);
    drawCenteredText("Survive as many waves as you can", kScreenWidth / 2.0f, 230.0f, 24, LIGHTGRAY);

    m_mainMenu.draw();

    const std::string bestText = "Best score: " + std::to_string(m_highScore);
    drawCenteredText(bestText.c_str(), kScreenWidth / 2.0f, 520.0f, 24, GOLD);
    drawCenteredText("WASD move  |  Mouse aim  |  Left click shoot  |  Esc pause  |  F11 fullscreen",
                     kScreenWidth / 2.0f, kScreenHeight - 50.0f, 20, GRAY);
}

void Game::drawPauseScreen() const
{
    // Fade the game behind a translucent black rectangle (alpha 160 of 255).
    DrawRectangle(0, 0, kScreenWidth, kScreenHeight, Color{0, 0, 0, 160});
    drawCenteredText("PAUSED", kScreenWidth / 2.0f, 180.0f, 64, RAYWHITE);
    m_pauseMenu.draw();
}

void Game::drawGameOverScreen() const
{
    DrawRectangle(0, 0, kScreenWidth, kScreenHeight, Color{0, 0, 0, 180});
    drawCenteredText("GAME OVER", kScreenWidth / 2.0f, 140.0f, 72, RED);

    const std::string result =
        "Score: " + std::to_string(m_score) + "   (reached wave " + std::to_string(m_waves.wave()) + ")";
    drawCenteredText(result.c_str(), kScreenWidth / 2.0f, 240.0f, 30, RAYWHITE);

    if (m_newHighScore) {
        drawCenteredText("New high score!", kScreenWidth / 2.0f, 290.0f, 30, GOLD);
    } else {
        const std::string best = "Best: " + std::to_string(m_highScore);
        drawCenteredText(best.c_str(), kScreenWidth / 2.0f, 290.0f, 26, GRAY);
    }

    m_gameOverMenu.draw();
}
