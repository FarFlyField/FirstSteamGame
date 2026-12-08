// Player.h — the DECLARATION of the Player class: what it has and can do.
// The matching Player.cpp holds the DEFINITIONS (the actual code).
// Other files #include this header so they know Player exists.
#pragma once

#include <raylib.h>

class Player {
public:
    // "explicit" stops C++ from silently converting a Vector2 into a Player.
    explicit Player(Vector2 startPosition);

    // Move based on keyboard input. dt = seconds since last frame.
    // Clamp to the arena so the player can't walk off-screen.
    void update(float dt, Rectangle arenaBounds);

    // Drawing only READS the player, so it's marked const.
    void draw() const;

    [[nodiscard]] Vector2 position() const { return m_position; }

private:
    // "static constexpr" = one compile-time constant shared by every Player.
    // Named constants beat "magic numbers" scattered through the code.
    static constexpr float kSpeed = 300.0f;  // pixels per second
    static constexpr float kSize = 32.0f;    // width and height in pixels
    static constexpr Color kColor = SKYBLUE;

    // Data is private: only Player's own functions can change it.
    // The "m_" prefix marks member variables so they're easy to spot.
    Vector2 m_position;
};
