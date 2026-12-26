#ifndef GAME_HPP
#define GAME_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>

#include <algorithm>
#include <cstdlib>
#include <memory>

// Constants, TODO: rename constants?
constexpr int WINDOW_W = 800;
constexpr int WINDOW_H = 600;
constexpr float MAX_DELTA = 0.1f;  // the longest frame allowed in seconds

constexpr int HOLE_COLS = 3;
constexpr int HOLE_ROWS = 3;
constexpr int HOLE_COUNT = HOLE_COLS * HOLE_ROWS;
constexpr float HOLE_W = 200.0f;
constexpr float HOLE_H = 100.0f;
constexpr float FIRST_HOLE_X = 70.0f;
constexpr float FIRST_HOLE_Y = 176.0f;
constexpr float HOLE_GAP_X = 230.0f;
constexpr float HOLE_GAP_Y = 160.0f;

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
};

struct Game {
    Hole holes[HOLE_COUNT];
    int score;
    float timeLeft;    // seconds left in the round
    float spawnTimer;  // seconds until the next mole comes up
    float swingTimer;  // mallet cooldown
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

#endif