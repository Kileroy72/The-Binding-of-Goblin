#include "Slime.h"
#include <algorithm>
#include <cmath>

namespace
{
    constexpr float Speed = 120.f; // px/s
    constexpr float MaxHp = 5.f;
    constexpr float DetectionRange = 350.f; // px
    constexpr float StopDistance = 40.f;    // px
    constexpr float ContactRange = 45.f;    // px
}

Slime::Slime(const sf::Texture& texture, sf::Vector2f position)
    : Character(texture, 6, 3, position, MaxHp)
{
}

void Slime::update(sf::Vector2f playerPosition, float dt, const Level& level)
{
    const sf::Vector2f toPlayer = playerPosition - getPosition();
    const float distance = toPlayer.length();
    const bool chasing = distance <= DetectionRange && distance > StopDistance;

    if (chasing)
    {
        const sf::Vector2f direction = toPlayer / distance;
        move(direction * std::min(Speed * dt, distance - StopDistance), level);

        if (std::abs(direction.x) > std::abs(direction.y))
            facing = direction.x > 0.f ? Facing::Right : Facing::Left;
    }

    animate(facing, chasing, dt);
    updateTimers(dt);
}

bool Slime::canHit(sf::Vector2f playerPosition) const
{
    return (playerPosition - getPosition()).length() <= ContactRange;
}
