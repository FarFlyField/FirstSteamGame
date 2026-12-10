// Enemy.h — the things that chase the player.
#pragma once

#include <raylib.h>

// "enum class" is a list of named options. Unlike an old-style C enum, the
// names are scoped (you must write EnemyType::Tank, not just Tank), and it
// won't silently convert to an int. Safer and clearer.
enum class EnemyType {
    Chaser,  // the basic enemy: medium speed, medium toughness
    Runner,  // small and fast, dies in one hit
    Tank,    // big and slow, takes many hits
};

// Everything that differs between enemy types, bundled together.
// Changing game balance means editing the numbers in statsFor() in Enemy.cpp.
struct EnemyStats {
    float speed;   // pixels per second
    float radius;  // collision and drawing size
    int health;    // hits to kill
    int score;     // points awarded on kill
    Color color;
};

[[nodiscard]] EnemyStats statsFor(EnemyType type);

class Enemy {
public:
    Enemy(EnemyType type, Vector2 startPosition);

    // Walk straight toward the target (the player).
    void update(float dt, Vector2 target);
    void draw() const;

    void takeDamage(int amount);

    // Shove the enemy by `offset`. Used to keep enemies from stacking up.
    void nudge(Vector2 offset);

    [[nodiscard]] Vector2 position() const { return m_position; }
    [[nodiscard]] float radius() const { return m_stats.radius; }
    [[nodiscard]] int scoreValue() const { return m_stats.score; }
    [[nodiscard]] bool isDead() const { return m_health <= 0; }

private:
    EnemyStats m_stats;
    Vector2 m_position;
    int m_health;
    float m_hitFlashTimer = 0.0f;  // > 0 right after being shot: draw white briefly
};
