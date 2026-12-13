# Last Stand

A 2D side-view **shooter game written in C++ with SFML**. You play a lone survivor in a post-apocalyptic city who has to hold off **five waves of demons**. Move, crouch, aim upward and shoot before they close in and drain your health.

![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![SFML](https://img.shields.io/badge/SFML-2.6.1-8CC445?logo=sfml&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-2022-5C2D91?logo=visualstudio&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?logo=windows&logoColor=white)

![Last Stand gameplay](demo/preview.webp)

---

## Gameplay

- Demons arrive **one at a time**, **5 in total**, with a 3-second break after each kill
- Each demon walks toward you, then switches to an **attack animation** when it's close
- A demon takes **10 hits** to kill. Each attack that lands takes **10 of your 50 HP**
- Kill all five and you see **VICTORY**. Lose all your health and it's **GAME OVER**, with a death animation
- The HUD shows your **health** and the **monster counter**, including a countdown to the next spawn

## Controls

| Key | Action |
|---|---|
| ← / → | Move left / right |
| ↑ | Aim up |
| ↓ | Crouch |
| Left Ctrl | Shoot (in the direction you're facing) |
| F11 | Toggle fullscreen |
| D | Toggle debug view (bullet spawn points and the monster hitbox) |

## Features

- **Sprite animation** for the player (idle, run, aim up, crouch, death) and the demon (walk, idle, attack, death)
- **Directional shooting**: bullets fly horizontally or straight up, using separate bullet sprites
- **Collision detection**: bullet → monster and monster → player, with an attack cooldown
- **Simple AI**: the demon chases the player and attacks when in range
- **Wave system**: a spawn timer between enemies and a win condition after the last kill
- **Resolution-independent view**: the game keeps a fixed 1400×1100 view, so fullscreen scales correctly

## Getting started

### Prerequisites

- Windows 10 or 11
- **Visual Studio 2022** with the *Desktop development with C++* workload
- **SFML 2.6.1**, the *Visual C++ 17 (2022) – 64-bit* build, from <https://www.sfml-dev.org/download/sfml/2.6.1/>

### Setup

1. Clone the repository:
   ```bash
   git clone https://github.com/Abdull-Moizz/Last-Stand-SFML.git
   cd Last-Stand-SFML
   ```
2. Extract the SFML zip and copy its **`include`** and **`lib`** folders into the project folder, next to `shooting_game_sfml.sln`. The project is already set up to look for them there.
3. Open **`shooting_game_sfml.sln`** in Visual Studio.
4. Select the **x64** platform and **Debug** or **Release**.
5. Build once (**Ctrl + Shift + B**). Then copy the SFML DLLs from SFML's `bin` folder into the output folder, `x64\Debug` or `x64\Release`:
   - Debug: `sfml-graphics-d-2.dll`, `sfml-window-d-2.dll`, `sfml-system-d-2.dll`, `sfml-audio-d-2.dll`, `openal32.dll`
   - Release: `sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`, `sfml-audio-2.dll`, `openal32.dll`
6. Run with **F5**.

> Assets are loaded from the relative path `Assets/`. Visual Studio runs the game from the project folder, so this works out of the box. If you start the `.exe` directly, copy the `Assets` folder next to it first.

## Project structure

```
Last-Stand-SFML/
├── Source.cpp                     # The whole game: setup, game loop, input, AI, collisions, rendering
├── Assets/                        # Sprites, background and font
├── shooting_game_sfml.sln         # Visual Studio solution
├── shooting_game_sfml.vcxproj     # Project (include/lib paths and SFML linking)
└── shooting_game_sfml.vcxproj.filters
```

## Possible improvements

- Split `Source.cpp` into classes (`Player`, `Monster`, `Bullet`, `Game`)
- Several enemies on screen at once, plus difficulty that ramps up per wave
- Sound effects and music (SFML Audio is already linked)
- Main menu, pause screen and restart button
- A CMake build so it also compiles on Linux and macOS

## Credits

Character, enemy and background sprites are from free 2D game asset packs and belong to their original artists.

## Author

**Abdul Moiz**: [GitHub](https://github.com/Abdull-Moizz) · [LinkedIn](https://www.linkedin.com/in/abdul-moiz-333027374/)
