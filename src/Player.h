// Player.h — the DECLARATION of the Player class: what it has and can do.
// The matching Player.cpp holds the DEFINITIONS (the actual code).
// Other files #include this header so they know Player exists.
#pragma once

#include "Bullet.h"

#include <raylib.h>

#include <vector>

class Player {
public:
    // "explicit" stops C++ from silently converting a Vector2 into a Player.
    explicit Player(Vector2 startPosition);

    // Move with WASD, aim at the mouse, and shoot with the left mouse button.
    // New bullets are appended to `bullets`. The "&" means we get a REFERENCE
    // to the Game's vector, not a copy, so what we add is really added there.
    void update(float dt, Rectangle arenaBounds, std::vector<Bullet>& bullets);

    // Drawing only READS the player, so it's marked const.
    void draw() const;

    // Lose health, unless we were hit very recently (see m_invincibleTimer).
    void takeDamage(int amount);
    void heal(int amount);

    [[nodiscard]] Vector2 position() const { return m_position; }
    [[nodiscard]] float radius() const { return kSize / 2.0f; }
    [[nodiscard]] int health() const { return m_health; }
    [[nodiscard]] bool isDead() const { return m_health <= 0; }

    static constexpr int kMaxHealth = 5;

private:
    void move(float dt, Rectangle arenaBounds);
    void shoot(float dt, std::vector<Bullet>& bullets);

    // "static constexpr" = one compile-time constant shared by every Player.
    // Named constants beat "magic numbers" scattered through the code.
    static constexpr float kSpeed = 300.0f;            // pixels per second
    static constexpr float kSize = 32.0f;              // width and height in pixels
    static constexpr float kFireInterval = 0.12f;      // seconds between shots (~8 per second)
    static constexpr float kInvincibleTime = 1.0f;     // seconds of safety after being hit
    static constexpr Color kColor = SKYBLUE;

    // Data is private: only Player's own functions can change it.
    // The "m_" prefix marks member variables so they're easy to spot.
    Vector2 m_position;
    Vector2 m_aimDirection{1.0f, 0.0f};  // unit vector from the player toward the mouse
    int m_health = kMaxHealth;
    float m_fireCooldown = 0.0f;         // counts down; we can shoot when it reaches 0
    float m_invincibleTimer = 0.0f;      // counts down; while > 0, hits are ignored
};
