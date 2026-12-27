#ifndef GAME_HPP
#define GAME_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3_image/SDL_image.h>

#include <algorithm>  // IWYU pragma: keep
#include <cstdlib>    // IWYU pragma: keep
#include <memory>
#include <string>  // IWYU pragma: keep

// Constants
#include "constants.hpp"

// Structs and Enums
using window_ptr = std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)>;
using renderer_ptr = std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)>;
struct GraphicsContext {
    window_ptr window{nullptr, SDL_DestroyWindow};
    renderer_ptr renderer{nullptr, SDL_DestroyRenderer};
};

struct Textures {
    SDL_Texture* grass = nullptr;
    SDL_Texture* holeBack = nullptr;
    SDL_Texture* holeFront = nullptr;
    SDL_Texture* mole = nullptr;
    SDL_Texture* moleBonked = nullptr;
    SDL_Texture* mallet = nullptr;
    SDL_Texture* star = nullptr;
    SDL_Texture* title = nullptr;
    SDL_Texture* timesUp = nullptr;
};

enum class MoleState {
    Hidden,
    Rising,
    Up,
    Bonked,
    Sinking
};

struct Hole {
    float x;
    float y;
    MoleState state;
    float shown;      // number of pixels of the mole showing
    float timer;      // seconds left while up or bonked
    float starTimer;  // seconds left to show star
    bool facingLeft;
    bool isBomb;
};

struct Game {
    Hole holes[HOLE_COUNT];
    int score;
    float timeLeft;    // seconds left in the round
    float spawnTimer;  // seconds until the next mole comes up
    float swingTimer;  // mallet cooldown
    float shakeTimer;  // seconds left to shake the screen
    bool gameOver;
};

// graphics.cpp
bool initSDL(GraphicsContext& graphics);
void draw(SDL_Renderer* renderer, const Textures& textures, const Game& game);

// textures.cpp
SDL_Texture* loadTexture(SDL_Renderer* renderer, const char* path);
bool loadTextures(SDL_Renderer* renderer, Textures& t);
void destroyTexture(SDL_Texture*& texture);
void destroyTextures(Textures& t);

// game.cpp
void resetGame(Game& game);
bool updateGame(Game& game, const float dt);
SDL_FRect moleRect(const Hole& hole);
bool handleClick(Game& game, float x, float y);

#endif