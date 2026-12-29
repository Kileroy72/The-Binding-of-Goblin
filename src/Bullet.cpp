#include "Bullet.h"

namespace
{
    constexpr float Speed = 480.f;    // px/s
    constexpr float Range = 300.f;    // px
    constexpr float HitRadius = 50.f; // px
}

Bullet::Bullet(const sf::Texture& texture, sf::Vector2f start, sf::Vector2f direction)
    : sprite(texture), start(start), velocity(direction.normalized() * Speed)
{
    sprite.setOrigin(sf::Vector2f(texture.getSize()) / 2.f);
    sprite.setPosition(start);
}

void Bullet::update(float dt)
{
    sprite.move(velocity * dt);
}

bool Bullet::touches(sf::Vector2f target) const
{
    return !consumed && (target - sprite.getPosition()).length() <= HitRadius;
}

bool Bullet::isFinished() const
{
    return consumed || (sprite.getPosition() - start).length() >= Range;
}
