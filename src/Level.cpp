#include "Level.h"
#include "Resources.h"

const std::vector<LevelData>& Level::all()
{
    static const std::vector<LevelData> levels = {
        { "tutorial.png", "level_tutorial.png", { 414.f, 414.f }, { { 874.f, 404.f } } },
        { "level_1.png", "level_1.png", { 314.f, 414.f }, { { 350.f, 217.f }, { 800.f, 340.f }, { 735.f, 530.f } } },
        { "level_2.png", "level_2.png", { 830.f, 645.f },
          { { 915.f, 206.f }, { 734.f, 215.f }, { 359.f, 215.f }, { 369.f, 572.f }, { 607.f, 450.f }, { 922.f, 400.f } } },
    };
    return levels;
}

Level::Level(const LevelData& data)
    : mask(Resources::loadMask(data.mask)),
      background(Resources::loadBackground(data.background, mask))
{
}

Tile Level::tileAt(sf::Vector2f position) const
{
    const sf::Vector2f size(mask.getSize());
    if (position.x < 0.f || position.y < 0.f || position.x >= size.x || position.y >= size.y)
        return Tile::Wall;

    const sf::Color pixel = mask.getPixel(sf::Vector2u(position));
    if (pixel == sf::Color::Black)
        return Tile::Floor;
    if (pixel == sf::Color::Yellow)
        return Tile::Exit;
    return Tile::Wall;
}

void Level::draw(sf::RenderTarget& target) const
{
    target.draw(sf::Sprite(background));
}
