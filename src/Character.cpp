#include "Character.h"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace
{
    constexpr float FrameDuration = 0.2f;
    constexpr float HitEffectDuration = 0.15f;
    constexpr float HitEffectGrowth = 0.3f;
    const sf::Color HitColor(255, 215, 165);

    std::uint8_t mix(std::uint8_t from, std::uint8_t to, float amount)
    {
        return static_cast<std::uint8_t>(from + (to - from) * amount);
    }
}

Character::Character(const sf::Texture& texture, int rows, int columns, sf::Vector2f position,
                     float maxHp, float invincibility)
    : cellSize(static_cast<int>(texture.getSize().x) / columns, static_cast<int>(texture.getSize().y) / rows),
      columns(columns),
      sprite(texture, sf::IntRect({ 0, 0 }, cellSize)),
      maxHp(maxHp),
      hp(maxHp),
      invincibility(invincibility),
      timeSinceHit(invincibility),
      hitEffectTimer(HitEffectDuration)
{
    sprite.setOrigin(sf::Vector2f(cellSize) / 2.f);
    sprite.setPosition(position);
}

bool Character::takeDamage(float damage)
{
    if (isDead() || timeSinceHit < invincibility)
        return false;

    hp = std::max(0.f, hp - damage);
    timeSinceHit = 0.f;
    hitEffectTimer = 0.f;
    return true;
}

void Character::resetHealth()
{
    hp = maxHp;
    timeSinceHit = invincibility;
}

void Character::move(sf::Vector2f offset, const Level& level)
{
    if (level.tileAt(getPosition() + offset) != Tile::Wall)
        sprite.move(offset);
}

void Character::animate(Facing facing, bool walking, float dt)
{
    frameTimer += dt;
    if (frameTimer >= FrameDuration)
    {
        frameTimer = 0.f;
        frame = (frame + 1) % columns;
    }

    const int row = static_cast<int>(facing) + (walking ? 2 : 0);
    sprite.setTextureRect(sf::IntRect({ frame * cellSize.x, row * cellSize.y }, cellSize));
}

void Character::updateTimers(float dt)
{
    timeSinceHit += dt;
    updateHitEffect(dt);
}

// Short "bounce": the sprite grows then shrinks back, with a warm tint.
void Character::updateHitEffect(float dt)
{
    hitEffectTimer += dt;
    const float progress = std::min(hitEffectTimer / HitEffectDuration, 1.f);

    const float bounce = 1.f - std::abs(progress * 2.f - 1.f); // 0 -> 1 -> 0
    const float scale = 1.f + bounce * HitEffectGrowth;
    sprite.setScale({ scale, scale });

    const float tint = 1.f - progress;
    sprite.setColor(sf::Color(mix(255, HitColor.r, tint), mix(255, HitColor.g, tint), mix(255, HitColor.b, tint)));
}
