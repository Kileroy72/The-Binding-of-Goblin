#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

enum class Tile { Floor, Wall, Exit };

// Fixed description of a level.
struct LevelData
{
    std::string background;
    std::string mask;
    sf::Vector2f playerStart;
    std::vector<sf::Vector2f> slimes;
};

// A loaded level: its background and its collision mask.
class Level
{
public:
    explicit Level(const LevelData& data);

    Tile tileAt(sf::Vector2f position) const;
    void draw(sf::RenderTarget& target) const;

    static const std::vector<LevelData>& all();

private:
    sf::Image mask;
    sf::Texture background;
};
