// Enemy.cpp — enemy stats, movement and drawing.
#include "Enemy.h"

#include <raymath.h>

#include <algorithm>  // std::max

EnemyStats statsFor(EnemyType type)
{
    // A "switch" picks one branch based on a value. Because EnemyType is an
    // enum class, the compiler warns us if we forget to handle one of them.
    switch (type) {
        //                speed  radius  hp  score  color
        case EnemyType::Chaser: return {120.0f, 18.0f, 2, 10, RED};
        case EnemyType::Runner: return {220.0f, 12.0f, 1, 15, ORANGE};
        case EnemyType::Tank:   return {70.0f, 30.0f, 8, 50, PURPLE};
    }
    return {120.0f, 18.0f, 2, 10, RED};  // unreachable, but keeps every compiler happy
}

Enemy::Enemy(EnemyType type, Vector2 startPosition)
    : m_stats{statsFor(type)}
    , m_position{startPosition}
    , m_health{m_stats.health}  // safe: m_stats is declared (so initialized) before m_health
{
}

void Enemy::update(float dt, Vector2 target)
{
    m_hitFlashTimer = std::max(0.0f, m_hitFlashTimer - dt);

    // Same idea as player movement: direction (length 1) * speed * time.
    const Vector2 direction = Vector2Normalize(Vector2Subtract(target, m_position));
    m_position = Vector2Add(m_position, Vector2Scale(direction, m_stats.speed * dt));
}

void Enemy::takeDamage(int amount)
{
    m_health -= amount;
    m_hitFlashTimer = 0.08f;
}

void Enemy::nudge(Vector2 offset)
{
    m_position = Vector2Add(m_position, offset);
}

void Enemy::draw() const
{
    const Color color = m_hitFlashTimer > 0.0f ? WHITE : m_stats.color;  // "?:" = compact if/else
    DrawCircleV(m_position, m_stats.radius, color);
    DrawCircleLinesV(m_position, m_stats.radius, BLACK);
}
