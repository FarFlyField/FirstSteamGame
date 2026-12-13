// WaveManager.cpp — wave sizes, difficulty curve, and spawn positions.
#include "WaveManager.h"

#include "Random.h"

#include <algorithm>  // std::max, std::min

void WaveManager::reset()
{
    // "*this = WaveManager{}" replaces every member with its default value
    // (the ones written in the header). One line, and it can't miss a member.
    *this = WaveManager{};
}

void WaveManager::update(float dt, std::vector<Enemy>& enemies, Rectangle arena)
{
    // Between waves: count down, then start the next one.
    if (m_breakTimer > 0.0f) {
        m_breakTimer -= dt;
        if (m_breakTimer <= 0.0f) {
            startNextWave();
        }
        return;
    }

    // During a wave: spawn one enemy every m_spawnInterval seconds.
    if (m_enemiesToSpawn > 0) {
        m_spawnTimer -= dt;
        if (m_spawnTimer <= 0.0f) {
            // emplace_back builds the Enemy directly inside the vector,
            // passing these arguments to Enemy's constructor.
            enemies.emplace_back(pickEnemyType(), randomSpawnPoint(arena));
            --m_enemiesToSpawn;
            m_spawnTimer = m_spawnInterval;
        }
        return;
    }

    // Everything spawned and everything dead: the wave is cleared.
    if (enemies.empty()) {
        m_breakTimer = kBreakDuration;
    }
}

void WaveManager::startNextWave()
{
    ++m_wave;
    // The difficulty curve. Tweak these to make the game easier or harder.
    m_enemiesToSpawn = 4 + 3 * m_wave;                                 // 7, 10, 13, ...
    m_spawnInterval = std::max(0.25f, 1.0f - 0.07f * static_cast<float>(m_wave));  // faster each wave
    m_spawnTimer = 0.0f;  // first enemy appears immediately
}

EnemyType WaveManager::pickEnemyType() const
{
    // New enemy types are introduced gradually, then become more common.
    const float wave = static_cast<float>(m_wave);
    const float tankChance = m_wave >= 3 ? std::min(0.30f, 0.05f + 0.03f * wave) : 0.0f;
    const float runnerChance = m_wave >= 2 ? std::min(0.40f, 0.15f + 0.04f * wave) : 0.0f;

    const float roll = rng::range(0.0f, 1.0f);
    if (roll < tankChance) return EnemyType::Tank;
    if (roll < tankChance + runnerChance) return EnemyType::Runner;
    return EnemyType::Chaser;
}

Vector2 WaveManager::randomSpawnPoint(Rectangle arena)
{
    // Pick one of the four edges, then a random spot along it, a little
    // OUTSIDE the arena so enemies walk in instead of popping up on screen.
    constexpr float margin = 40.0f;
    const float left = arena.x - margin;
    const float right = arena.x + arena.width + margin;
    const float top = arena.y - margin;
    const float bottom = arena.y + arena.height + margin;

    switch (rng::range(0, 3)) {
        case 0: return {rng::range(left, right), top};     // top edge
        case 1: return {rng::range(left, right), bottom};  // bottom edge
        case 2: return {left, rng::range(top, bottom)};    // left edge
        default: return {right, rng::range(top, bottom)};  // right edge
    }
}
