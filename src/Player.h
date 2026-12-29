#pragma once
#include "Bullet.h"
#include "Character.h"
#include "SoundPool.h"
#include <vector>

// The goblin: moves with WASD / ZQSD, shoots with the arrow keys.
class Player : public Character
{
public:
    Player(const sf::Texture& texture, const sf::Texture& bulletTexture);

    void update(float dt, const Level& level);
    void draw(sf::RenderTarget& target) const override;

    // Uses up a bullet that touches the target, if there is one.
    bool hits(sf::Vector2f target);
    float getDamage() const { return 1.f; }

    void enterLevel(sf::Vector2f start);
    void revive() { resetHealth(); }

private:
    void shoot(sf::Vector2f direction);

    const sf::Texture& bulletTexture;
    std::vector<Bullet> bullets;
    SoundPool shootSound;
    float timeSinceShot = 0.f;
    Facing facing = Facing::Right;
};
