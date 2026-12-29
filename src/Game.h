#pragma once
#include "Level.h"
#include "Player.h"
#include "Slime.h"
#include "SoundPool.h"
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>

// Owns the window and runs the main loop: events, update, draw.
class Game
{
public:
    Game();
    void run();

private:
    enum class State { Start, Playing, End };

    void handleEvents();
    void update(float dt);
    void draw();

    void updateSlimes(float dt);
    void loadLevel(std::size_t index);
    void nextLevel();
    void finish();
    void drawHearts();

    sf::RenderWindow window;
    State state = State::Start;

    // Textures come before the objects that use them.
    sf::Texture goblinTexture;
    sf::Texture slimeTexture;
    sf::Texture bulletTexture;
    sf::Texture heartFull;
    sf::Texture heartEmpty;
    sf::Texture startScreen;
    sf::Texture endScreen;

    std::size_t levelIndex = 0;
    std::optional<Level> level;
    Player player;
    std::vector<Slime> slimes;

    sf::Music music;
    sf::Music endMusic;
    bool hasMusic;
    bool hasEndMusic;
    SoundPool doorSound;
    SoundPool slimeDeathSound;
    SoundPool hurtSound;
};
