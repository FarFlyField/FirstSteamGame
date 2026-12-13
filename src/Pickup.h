// Pickup.h — a health pack that enemies sometimes drop when they die.
#pragma once

#include <raylib.h>

#include <cmath>  // std::sin

struct Pickup {
    Vector2 position{};
    float lifetime = 8.0f;  // seconds before it vanishes if not collected
    bool alive = true;

    static constexpr float kRadius = 10.0f;
    static constexpr int kHealAmount = 1;
    static constexpr float kDropChance = 0.08f;  // 8% of kills drop one

    void update(float dt)
    {
        lifetime -= dt;
        if (lifetime <= 0.0f) {
            alive = false;
        }
    }

    void draw() const
    {
        // Blink during the last 2 seconds as a warning that it's about to vanish.
        if (lifetime < 2.0f && std::sin(lifetime * 20.0f) < 0.0f) {
            return;
        }
        // A simple "+" shape: two overlapping rectangles.
        const float r = kRadius;
        DrawRectangleV({position.x - r, position.y - r / 3.0f}, {2.0f * r, 2.0f * r / 3.0f}, GREEN);
        DrawRectangleV({position.x - r / 3.0f, position.y - r}, {2.0f * r / 3.0f, 2.0f * r}, GREEN);
    }
};
