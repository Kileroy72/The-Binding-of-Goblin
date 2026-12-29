# The Binding of Goblin

A small top-down shooter written in C++17 with SFML 3. You play a goblin who has to cross three rooms full of slimes.

![Gameplay](docs/gameplay.png)

Final project of the C++ course, Master 1 MTI3D, Arts et Métiers Laval, 2025. Solo project: programming, game design and adaptation of the art.

## Controls

| Action | AZERTY | QWERTY |
| --- | --- | --- |
| Move | Z Q S D | W A S D |
| Shoot | Arrow keys | Arrow keys |
| Start | Any key | Any key |
| Quit | Esc | Esc |

Reach the door to enter the next room. The goblin has 6 hearts, a slime takes 2, and dying sends you back to the first room.

## Build

You need a C++17 compiler, CMake 3.28 or later, Git and an internet connection. SFML 3.0.2 is downloaded and built with the game.

**Visual Studio 2022:** *File > Open > Folder*, pick this folder, choose `BindingOfGoblin.exe` as the startup item and press F5.

**Command line:**

```
cmake -S . -B build
cmake --build build --config Release
```

Run the game from the folder that holds the executable: it reads `assets/` from there. On Linux, install SFML's dependencies first.

## How it works

| Files | Role |
| --- | --- |
| `Game` | Window, main loop, game states, moving from one level to the next |
| `Level` | Level list and collision mask |
| `Character` | Shared base: animation, movement, health, hit effect |
| `Player`, `Slime` | Player controls, enemy chase |
| `Bullet` | Movement, range and hit test |
| `SoundPool` | Lets a sound overlap with itself |
| `Resources` | Loading, with placeholders for missing files |

- **Collisions** use one image per level: black is floor, yellow is the exit, anything else is a wall. A new room only needs a background, a mask and one entry in `Level.cpp`.
- **Slimes** wait until the goblin comes within 350 px, then chase it and stop 40 px away.
- **Speeds** are in pixels per second, so the game plays the same at any frame rate.

## Assets

The sprites come from the *Super Gameboy Quest* packs by [Toadzilla](https://toadzilla.itch.io/dungeons-pack), edited for this game. Their licence allows use in a project but not redistribution, so the art and the sounds are **not** in this repository. Without them the game runs with simple coloured shapes and no sound.
