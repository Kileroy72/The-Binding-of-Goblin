#include "Player.h"
#include <algorithm>

namespace
{
    constexpr float Speed = 150.f; // px/s
    constexpr float MaxHp = 6.f;
    constexpr float Invincibility = 1.5f; // s
    constexpr float ShootDelay = 0.3f;    // s

    // Direction given by four keys. Scancodes are physical positions, so the
    // same code gives WASD on a QWERTY keyboard and ZQSD on an AZERTY one.
    sf::Vector2f readDirection(sf::Keyboard::Scan up, sf::Keyboard::Scan down,
                               sf::Keyboard::Scan left, sf::Keyboard::Scan right)
    {
        sf::Vector2f direction;
        if (sf::Keyboard::isKeyPressed(up))    direction.y -= 1.f;
        if (sf::Keyboard::isKeyPressed(down))  direction.y += 1.f;
        if (sf::Keyboard::isKeyPressed(left))  direction.x -= 1.f;
        if (sf::Keyboard::isKeyPressed(right)) direction.x += 1.f;
        return direction;
    }
}

Player::Player(const sf::Texture& texture, const sf::Texture& bulletTexture)
    : Character(texture, 6, 4, {}, MaxHp, Invincibility),
      bulletTexture(bulletTexture),
      shootSound("shoot.wav", 5, 35.f)
{
}

void Player::enterLevel(sf::Vector2f start)
{
    setPosition(start);
    bullets.clear();
}

void Player::update(float dt, const Level& level)
{
    using Scan = sf::Keyboard::Scan;
    const sf::Vector2f movement = readDirection(Scan::W, Scan::S, Scan::A, Scan::D);
    const sf::Vector2f aim = readDirection(Scan::Up, Scan::Down, Scan::Left, Scan::Right);
    const bool walking = movement != sf::Vector2f();
    const bool shooting = aim != sf::Vector2f();

    if (walking)
        move(movement.normalized() * Speed * dt, level);

    timeSinceShot += dt;
    if (shooting && timeSinceShot >= ShootDelay)
        shoot(aim);

    // The goblin looks where it walks, or where it shoots while shooting.
    if (movement.x != 0.f)
        facing = movement.x > 0.f ? Facing::Right : Facing::Left;
    Facing look = facing;
    if (aim.x != 0.f)
        look = aim.x > 0.f ? Facing::Right : Facing::Left;
    animate(look, walking, dt);

    for (auto& bullet : bullets)
        bullet.update(dt);
    bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
                                 [](const Bullet& bullet) { return bullet.isFinished(); }),
                  bullets.end());

    updateTimers(dt);
}

void Player::shoot(sf::Vector2f direction)
{
    bullets.emplace_back(bulletTexture, getPosition(), direction);
    shootSound.play();
    timeSinceShot = 0.f;
}

bool Player::hits(sf::Vector2f target)
{
    for (auto& bullet : bullets)
    {
        if (bullet.touches(target))
        {
            bullet.consume();
            return true;
        }
    }
    return false;
}

void Player::draw(sf::RenderTarget& target) const
{
    for (const auto& bullet : bullets)
        bullet.draw(target);
    Character::draw(target);
}
