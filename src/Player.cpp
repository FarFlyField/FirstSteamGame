// Player.cpp — the code behind the functions declared in Player.h.
#include "Player.h"

#include <raymath.h>  // vector helpers like Vector2Normalize

#include <algorithm>  // std::clamp

Player::Player(Vector2 startPosition)
    : m_position{startPosition}  // member initializer list: set members before the body runs
{
}

void Player::update(float dt, Rectangle arenaBounds)
{
    // 1. Read input into a direction vector.
    Vector2 direction{0.0f, 0.0f};
    if (IsKeyDown(KEY_W)) direction.y -= 1.0f;  // screen y grows DOWNWARD
    if (IsKeyDown(KEY_S)) direction.y += 1.0f;
    if (IsKeyDown(KEY_A)) direction.x -= 1.0f;
    if (IsKeyDown(KEY_D)) direction.x += 1.0f;

    // 2. Normalize so diagonal movement isn't faster (length 1.41 -> 1.0).
    //    Vector2Normalize safely returns (0,0) when no key is pressed.
    direction = Vector2Normalize(direction);

    // 3. Move: distance = speed * time. Multiplying by dt makes movement the
    //    same speed no matter how fast or slow the computer runs.
    m_position = Vector2Add(m_position, Vector2Scale(direction, kSpeed * dt));

    // 4. Keep the whole square inside the arena.
    //    m_position is the square's CENTER, so allow half a square of margin.
    const float half = kSize / 2.0f;
    m_position.x = std::clamp(m_position.x, arenaBounds.x + half, arenaBounds.x + arenaBounds.width - half);
    m_position.y = std::clamp(m_position.y, arenaBounds.y + half, arenaBounds.y + arenaBounds.height - half);
}

void Player::draw() const
{
    const float half = kSize / 2.0f;
    DrawRectangleV(Vector2{m_position.x - half, m_position.y - half}, Vector2{kSize, kSize}, kColor);
}
