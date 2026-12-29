#pragma once
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <string>

// Loading helpers. The original sprites and sounds are not in the public
// repository, so every loader has a fallback: a drawn placeholder for the
// images, silence for the sounds.
namespace Resources
{
    // Sprite sheet of rows x columns cells of 64 px.
    sf::Texture loadSpriteSheet(const std::string& name, int rows, int columns, sf::Color placeholder);

    // Level background. Without the file, it is drawn from the collision mask.
    sf::Texture loadBackground(const std::string& name, const sf::Image& mask);

    // Collision mask: black = floor, yellow = exit, anything else = wall.
    sf::Image loadMask(const std::string& name);

    sf::SoundBuffer loadSound(const std::string& name);
    bool openMusic(sf::Music& music, const std::string& name);
}
