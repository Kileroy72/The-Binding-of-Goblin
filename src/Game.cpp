#include "Game.h"
#include "Resources.h"
#include <algorithm>
#include <string>

namespace
{
    constexpr sf::Vector2u WindowSize(1280, 720);
    constexpr unsigned int FrameRate = 120;
    constexpr float MaxTimeStep = 1.f / 30.f; // avoids jumps through walls after a freeze
}

Game::Game()
    : window(sf::VideoMode(WindowSize), "The Binding of Goblin - press a key",
             sf::Style::Titlebar | sf::Style::Close),
      goblinTexture(Resources::loadSpriteSheet("goblin.png", 6, 4, sf::Color(110, 190, 90))),
      slimeTexture(Resources::loadSpriteSheet("slime.png", 6, 3, sf::Color(90, 160, 220))),
      bulletTexture(Resources::loadSpriteSheet("bullet.png", 1, 1, sf::Color(250, 240, 200))),
      heartFull(Resources::loadSpriteSheet("heart_full.png", 1, 1, sf::Color(220, 60, 70))),
      heartEmpty(Resources::loadSpriteSheet("heart_empty.png", 1, 1, sf::Color(80, 50, 60))),
      startScreen(Resources::loadBackground("start.png", sf::Image(WindowSize))),
      endScreen(Resources::loadBackground("end.png", sf::Image(WindowSize))),
      player(goblinTexture, bulletTexture),
      hasMusic(Resources::openMusic(music, "music.wav")),
      hasEndMusic(Resources::openMusic(endMusic, "end.wav")),
      doorSound("door.wav", 1, 60.f),
      slimeDeathSound("slime_death.wav", 10, 40.f),
      hurtSound("hurt.wav", 1, 35.f)
{
    window.setFramerateLimit(FrameRate);
    music.setVolume(25.f);
    music.setLooping(true);
    endMusic.setVolume(35.f);
}

void Game::run()
{
    sf::Clock clock;
    while (window.isOpen())
    {
        const float dt = std::min(clock.restart().asSeconds(), MaxTimeStep);
        handleEvents();
        if (state == State::Playing)
            update(dt);
        draw();
    }
}

void Game::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->scancode == sf::Keyboard::Scan::Escape)
                window.close();
            else if (state == State::Start)
            {
                state = State::Playing;
                loadLevel(0);
                if (hasMusic)
                    music.play();
            }
        }
    }
}

void Game::update(float dt)
{
    player.update(dt, *level);
    updateSlimes(dt);

    if (player.isDead())
    {
        player.revive();
        loadLevel(0);
    }
    else if (level->tileAt(player.getPosition()) == Tile::Exit)
    {
        nextLevel();
    }
}

void Game::updateSlimes(float dt)
{
    for (auto& slime : slimes)
    {
        slime.update(player.getPosition(), dt, *level);

        if (slime.canHit(player.getPosition()) && player.takeDamage(slime.getDamage()))
            hurtSound.play();

        if (player.hits(slime.getPosition()))
        {
            slime.takeDamage(player.getDamage());
            if (slime.isDead())
                slimeDeathSound.play();
        }
    }

    slimes.erase(std::remove_if(slimes.begin(), slimes.end(),
                                [](const Slime& slime) { return slime.isDead(); }),
                 slimes.end());
}

void Game::loadLevel(std::size_t index)
{
    const LevelData& data = Level::all().at(index);
    levelIndex = index;
    level.emplace(data);
    player.enterLevel(data.playerStart);

    slimes.clear();
    for (const sf::Vector2f position : data.slimes)
        slimes.emplace_back(slimeTexture, position);

    window.setTitle("The Binding of Goblin - Level " + std::to_string(index + 1));
}

void Game::nextLevel()
{
    if (levelIndex + 1 < Level::all().size())
    {
        loadLevel(levelIndex + 1);
        doorSound.play();
    }
    else
    {
        finish();
    }
}

void Game::finish()
{
    state = State::End;
    music.stop();
    if (hasEndMusic)
        endMusic.play();
    window.setTitle("The Binding of Goblin - The end");
}

void Game::draw()
{
    window.clear();
    switch (state)
    {
    case State::Start:
        window.draw(sf::Sprite(startScreen));
        break;
    case State::Playing:
        level->draw(window);
        for (const auto& slime : slimes)
            slime.draw(window);
        player.draw(window);
        drawHearts();
        break;
    case State::End:
        window.draw(sf::Sprite(endScreen));
        break;
    }
    window.display();
}

void Game::drawHearts()
{
    for (int i = 0; i < static_cast<int>(player.getMaxHp()); ++i)
    {
        sf::Sprite heart(i < static_cast<int>(player.getHp()) ? heartFull : heartEmpty);
        heart.setPosition({ 255.f + i * 128.f, 0.f });
        heart.setScale({ 2.f, 2.f });
        window.draw(heart);
    }
}
