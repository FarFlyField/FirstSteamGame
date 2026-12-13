// Player.cpp — the code behind the functions declared in Player.h.
#include "Player.h"

#include <raymath.h>  // vector helpers like Vector2Normalize

#include <algorithm>  // std::clamp, std::min, std::max
#include <cmath>      // std::fmod

Player::Player(Vector2 startPosition)
    : m_position{startPosition}  // member initializer list: set members before the body runs
{
}

void Player::update(float dt, Rectangle arenaBounds, std::vector<Bullet>& bullets)
{
    // Timers count DOWN by the frame time. std::max keeps them from going negative.
    m_invincibleTimer = std::max(0.0f, m_invincibleTimer - dt);

    move(dt, arenaBounds);

    // Aim: the direction from the player to the mouse cursor, scaled to length 1.
    const Vector2 toMouse = Vector2Subtract(GetMousePosition(), m_position);
    if (Vector2Length(toMouse) > 1.0f) {  // ignore when the mouse is right on top of us
        m_aimDirection = Vector2Normalize(toMouse);
    }

    shoot(dt, bullets);
}

void Player::move(float dt, Rectangle arenaBounds)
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

void Player::shoot(float dt, std::vector<Bullet>& bullets)
{
    m_fireCooldown -= dt;

    // Hold the button for automatic fire. The cooldown limits the fire rate.
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && m_fireCooldown <= 0.0f) {
        Bullet bullet;
        // Start the bullet at the tip of the gun, not the player's center.
        bullet.position = Vector2Add(m_position, Vector2Scale(m_aimDirection, kSize * 0.75f));
        bullet.velocity = Vector2Scale(m_aimDirection, Bullet::kSpeed);
        bullets.push_back(bullet);  // add a copy of `bullet` to the end of the vector

        m_fireCooldown = kFireInterval;
    }
}

void Player::takeDamage(int amount)
{
    if (m_invincibleTimer > 0.0f) {
        return;  // still flashing from the last hit: ignore this one
    }
    m_health = std::max(0, m_health - amount);
    m_invincibleTimer = kInvincibleTime;
}

void Player::heal(int amount)
{
    m_health = std::min(kMaxHealth, m_health + amount);
}

void Player::draw() const
{
    // While invincible, blink: skip drawing on alternate tenths of a second.
    // std::fmod is the floating-point version of the % (remainder) operator.
    if (m_invincibleTimer > 0.0f && std::fmod(m_invincibleTimer, 0.2f) < 0.1f) {
        return;
    }

    const float half = kSize / 2.0f;
    DrawRectangleV(Vector2{m_position.x - half, m_position.y - half}, Vector2{kSize, kSize}, kColor);

    // The "gun": a thick line from the center toward where we're aiming.
    const Vector2 gunTip = Vector2Add(m_position, Vector2Scale(m_aimDirection, kSize * 0.75f));
    DrawLineEx(m_position, gunTip, 6.0f, DARKBLUE);
}
