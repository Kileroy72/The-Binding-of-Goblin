#pragma once
#include "Character.h"

// Enemy that waits, then chases the player once it is close enough.
class Slime : public Character
{
public:
    Slime(const sf::Texture& texture, sf::Vector2f position);

    void update(sf::Vector2f playerPosition, float dt, const Level& level);

    bool canHit(sf::Vector2f playerPosition) const;
    float getDamage() const { return 2.f; }

private:
    Facing facing = Facing::Right;
};
