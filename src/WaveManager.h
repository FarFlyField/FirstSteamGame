// WaveManager.h — decides WHEN and WHERE enemies appear.
//
// The game is played in waves. Each wave spawns a set number of enemies,
// one at a time. When every enemy of the wave is dead, there's a short break,
// then the next (bigger, faster, nastier) wave starts.
#pragma once

#include "Enemy.h"

#include <raylib.h>

#include <vector>

class WaveManager {
public:
    // Go back to the very beginning (used when starting a new game).
    void reset();

    // Spawn enemies into `enemies` when it's time.
    void update(float dt, std::vector<Enemy>& enemies, Rectangle arena);

    [[nodiscard]] int wave() const { return m_wave; }
    [[nodiscard]] bool inBreak() const { return m_breakTimer > 0.0f; }

private:
    void startNextWave();
    [[nodiscard]] EnemyType pickEnemyType() const;
    [[nodiscard]] static Vector2 randomSpawnPoint(Rectangle arena);

    static constexpr float kBreakDuration = 2.5f;  // seconds between waves

    int m_wave = 0;               // 0 = not started yet; the first wave is 1
    int m_enemiesToSpawn = 0;     // how many of this wave are still waiting to appear
    float m_spawnInterval = 1.0f; // seconds between spawns in this wave
    float m_spawnTimer = 0.0f;
    float m_breakTimer = kBreakDuration;  // start with a break so "Wave 1" is shown first
};
