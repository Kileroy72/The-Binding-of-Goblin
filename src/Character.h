#pragma once
#include "Level.h"
#include <SFML/Graphics.hpp>

// Base of the player and the enemies: sprite sheet animation, movement
// against the level, health and hit feedback.
//
// Sprite sheet rows: 0 idle right, 1 idle left, 2 walk right, 3 walk left.
class Character
{
public:
    Character(const sf::Texture& texture, int rows, int columns, sf::Vector2f position,
              float maxHp, float invincibility = 0.f);
    virtual ~Character() = default;

    sf::Vector2f getPosition() const { return sprite.getPosition(); }
    void setPosition(sf::Vector2f position) { sprite.setPosition(position); }

    float getHp() const { return hp; }
    float getMaxHp() const { return maxHp; }
    bool isDead() const { return hp <= 0.f; }

    // Returns false while the character is still invincible.
    bool takeDamage(float damage);

    virtual void draw(sf::RenderTarget& target) const { target.draw(sprite); }

protected:
    enum class Facing { Right = 0, Left = 1 };

    void move(sf::Vector2f offset, const Level& level);
    void animate(Facing facing, bool walking, float dt);
    void updateTimers(float dt);
    void resetHealth();

private:
    void updateHitEffect(float dt);

    sf::Vector2i cellSize;
    int columns;
    sf::Sprite sprite;

    int frame = 0;
    float frameTimer = 0.f;

    float maxHp;
    float hp;
    float invincibility;
    float timeSinceHit;
    float hitEffectTimer;
};
