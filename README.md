# Unreal Action RPG

A third-person Action RPG portfolio project built with **Unreal Engine 5.8**, **C++**, and **Blueprints**. The project began as a course-based learning project and has been extended with additional gameplay features and independent modifications. It is a work in progress.

> **Playable Windows demo:** [Download v0.1.0](https://github.com/souravjaiswal10/Unreal-Action-RPG/releases/tag/v0.1.0)

## Overview

This project is focused on learning and demonstrating Unreal Engine gameplay programming through a small, playable Action RPG experience. The current Windows build starts in the `SlashWorld` level.

## Current playable features

- Third-person character movement.
- Sword-based melee combat.
- Sword-swing collision detection.
- Healing ability with visual effects.
- Magic ability with visual effects.
- Power-up ability with visual effects.
- Teleport ability with visual effects.

## Technology

- **Engine:** Unreal Engine 5.8
- **Programming:** C++ and Blueprints
- **Focus:** Character animation, melee combat, collision handling, gameplay abilities, and visual effects
- **Target build:** Windows 64-bit

## Download and play

1. Open the [v0.1.0 release page](https://github.com/souravjaiswal10/Unreal-Action-RPG/releases/tag/v0.1.0).
2. Download `SwordGame_Windows_v0.1.0.zip` from the release assets.
3. Extract the complete ZIP archive.
4. Run `SwordGame.exe` from the extracted folder.

The packaged Windows build has been tested outside the Unreal Editor.

## Repository structure

```text
Unreal-Action-RPG/
├── Assets/       # Supporting project assets
├── Config/       # Unreal project configuration
├── Content/      # Unreal assets, Blueprints, maps, materials, and animations
├── Source/       # C++ source code
├── .gitattributes
├── .gitignore
├── README.md
└── SwordGame.uproject
```

Large Unreal assets and other binary files are tracked with **Git LFS** where configured.

## Development status

The `v0.1.0` release is the first playable Windows demo. Development is ongoing; future updates may expand combat, abilities, gameplay encounters, and overall presentation.

## Project background and attribution

This is a personal portfolio project developed while undertaking an Unreal Engine Action RPG course. The project includes additional gameplay features and modifications implemented independently. Course-derived code and third-party assets remain subject to their original licences and terms; their inclusion here does not imply that they are independently authored or freely reusable.

---

**Feedback:** Issues and suggestions about the project are welcome through the repository's [Issues](https://github.com/souravjaiswal10/Unreal-Action-RPG/issues) page.

## Gameplay Screenshots

### Main Gameplay
![Main Gameplay](Documentation/Screenshots/01-MainGameplay.png)

### Sword Combat
![Sword Combat](Documentation/Screenshots/02-SwordCombat.png)

### Gameplay Abilities

| Healing Ability                                           | Magic Ability                                         |
|-----------------------------------------------------------|-------------------------------------------------------|
| ![Healing](Documentation/Screenshots/03-HealingAbility.png) | ![Magic](Documentation/Screenshots/04-MagicAbility.png) |

### Power-up Ability
![Power-up](Documentation/Screenshots/05-PowerUpAbility.png)

### Teleport Ability
![Teleport](Documentation/Screenshots/06-TeleportAbility.png)

## Documentation

- [Gameplay Systems](Documentation/GameplaySystems.md)
- [Technical Overview](Documentation/TechnicalOverview.md)
- [Build and Run Instructions](Documentation/BuildAndRun.md)

## Download

[Download Windows Demo - v0.1.0](https://github.com/souravjaiswal10/Unreal-Action-RPG/releases/tag/v0.1.0)
