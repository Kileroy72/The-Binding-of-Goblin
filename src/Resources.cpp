#include "Resources.h"
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace
{
    constexpr unsigned int CellSize = 64;
    const std::filesystem::path LocalAssets = "assets/local";

    sf::Texture toTexture(const sf::Image& image)
    {
        sf::Texture texture;
        if (!texture.loadFromImage(image))
            throw std::runtime_error("Cannot create a texture");
        return texture;
    }
}

sf::Texture Resources::loadSpriteSheet(const std::string& name, int rows, int columns, sf::Color placeholder)
{
    const auto path = LocalAssets / "sprites" / name;
    sf::Texture texture;
    if (std::filesystem::exists(path) && texture.loadFromFile(path))
        return texture;

    // Placeholder: one disc per cell.
    sf::Image image({ CellSize * static_cast<unsigned int>(columns), CellSize * static_cast<unsigned int>(rows) },
                    sf::Color::Transparent);
    const float center = CellSize / 2.f;
    const float radius = CellSize * 0.28f;
    for (unsigned int y = 0; y < image.getSize().y; ++y)
    {
        for (unsigned int x = 0; x < image.getSize().x; ++x)
        {
            const sf::Vector2f offset(static_cast<float>(x % CellSize) - center,
                                      static_cast<float>(y % CellSize) - center);
            if (offset.length() <= radius)
                image.setPixel({ x, y }, placeholder);
        }
    }
    return toTexture(image);
}

sf::Texture Resources::loadBackground(const std::string& name, const sf::Image& mask)
{
    const auto path = LocalAssets / "levels" / name;
    sf::Texture texture;
    if (std::filesystem::exists(path) && texture.loadFromFile(path))
        return texture;

    const sf::Color floor(70, 74, 92);
    const sf::Color wall(32, 34, 46);
    const sf::Color exit(230, 200, 90);

    sf::Image image(mask.getSize(), wall);
    for (unsigned int y = 0; y < mask.getSize().y; ++y)
    {
        for (unsigned int x = 0; x < mask.getSize().x; ++x)
        {
            const sf::Color pixel = mask.getPixel({ x, y });
            if (pixel == sf::Color::Black)
                image.setPixel({ x, y }, floor);
            else if (pixel == sf::Color::Yellow)
                image.setPixel({ x, y }, exit);
        }
    }
    return toTexture(image);
}

sf::Image Resources::loadMask(const std::string& name)
{
    const auto path = std::filesystem::path("assets/masks") / name;
    sf::Image mask;
    if (!mask.loadFromFile(path))
        throw std::runtime_error("Missing collision mask: " + path.string());
    return mask;
}

sf::SoundBuffer Resources::loadSound(const std::string& name)
{
    const auto path = LocalAssets / "audio" / name;
    sf::SoundBuffer buffer;
    if (!std::filesystem::exists(path) || !buffer.loadFromFile(path))
        std::cerr << "Sound not found, the game stays silent: " << path.string() << '\n';
    return buffer;
}

bool Resources::openMusic(sf::Music& music, const std::string& name)
{
    const auto path = LocalAssets / "audio" / name;
    if (std::filesystem::exists(path) && music.openFromFile(path))
        return true;
    std::cerr << "Music not found, the game stays silent: " << path.string() << '\n';
    return false;
}
