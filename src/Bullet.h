// Bullet.h — a projectile fired by the player.
//
// Bullet is a "struct" rather than a "class". In C++ the only difference is
// the default: struct members are public, class members are private. We use
// struct for simple bundles of data with little behavior of their own.
#pragma once

#include <raylib.h>
#include <raymath.h>

struct Bullet {
    Vector2 position{};
    Vector2 velocity{};       // pixels per second, already pointing the right way
    float lifetime = 1.5f;    // seconds until it disappears on its own
    bool alive = true;        // set to false when it hits something; removed later

    static constexpr float kRadius = 5.0f;
    static constexpr float kSpeed = 700.0f;
    static constexpr int kDamage = 1;

    void update(float dt)
    {
        position = Vector2Add(position, Vector2Scale(velocity, dt));
        lifetime -= dt;
        if (lifetime <= 0.0f) {
            alive = false;
        }
    }

    void draw() const
    {
        DrawCircleV(position, kRadius, YELLOW);
    }
};
