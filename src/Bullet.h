#pragma once
#include <SFML/Graphics.hpp>

class Bullet
{
public:
    Bullet(const sf::Texture& texture, sf::Vector2f start, sf::Vector2f direction);

    void update(float dt);
    void draw(sf::RenderTarget& target) const { target.draw(sprite); }

    bool touches(sf::Vector2f target) const;
    void consume() { consumed = true; }
    bool isFinished() const;

private:
    sf::Sprite sprite;
    sf::Vector2f start;
    sf::Vector2f velocity;
    bool consumed = false;
};
