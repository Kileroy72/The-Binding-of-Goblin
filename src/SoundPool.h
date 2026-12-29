#pragma once
#include <SFML/Audio.hpp>
#include <string>
#include <vector>

// Several voices of one sound, so that it can overlap with itself.
class SoundPool
{
public:
    SoundPool(const std::string& name, int voices, float volume);
    SoundPool(const SoundPool&) = delete;            // the sounds point to the buffer
    SoundPool& operator=(const SoundPool&) = delete;

    void play();

private:
    sf::SoundBuffer buffer;
    std::vector<sf::Sound> sounds;
};
