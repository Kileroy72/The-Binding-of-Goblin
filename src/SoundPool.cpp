#include "SoundPool.h"
#include "Resources.h"

SoundPool::SoundPool(const std::string& name, int voices, float volume)
    : buffer(Resources::loadSound(name))
{
    sounds.reserve(voices);
    for (int i = 0; i < voices; ++i)
        sounds.emplace_back(buffer).setVolume(volume);
}

void SoundPool::play()
{
    if (buffer.getSampleCount() == 0)
        return;

    for (auto& sound : sounds)
    {
        if (sound.getStatus() != sf::Sound::Status::Playing)
        {
            sound.play();
            return;
        }
    }
}
