# Whack-a-Mole

Simple whack-a-mole game made with C++ and SDL3.

You have 60 seconds to whack as many moles as you can across a 3×3 grid. Watch out for the bomb moles!

I built this game to practice working with SDL3 since I made most of my previous games with raylib.

![Gameplay](.github/preview/gameplay.png)

## How to play

Move the mouse to aim the mallet and **left-click** to swing.

| Target | Score |
| --- | ---: |
| Regular mole | +1 |
| Bomb mole | −5 |
| Empty hole | 0 |

Moles appear more often and stay up for less time as the round goes on.

## Build and run

### Requirements

- Make
- SDL3
- SDL3_image

Run `make` from the root to build and launch the game.

## Assets

I used ChatGPT to generate the assets.

## Customization

Edit [source/constants.hpp](source/constants.hpp).
