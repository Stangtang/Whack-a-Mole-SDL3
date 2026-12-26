#ifndef GAME_HPP
#define GAME_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>

// Constants
// TODO: rename constants?
constexpr int WINDOW_W = 800;
constexpr int WINDOW_H = 600;
constexpr float MAX_DELTA = 0.1f;  // the longest frame allowed in seconds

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

// textures.cpp
SDL_Texture* loadTexture(SDL_Renderer* renderer, const char* path);
bool loadTextures(SDL_Renderer* renderer, Textures& t);
void destroyTexture(SDL_Texture*& texture);
void destroyTextures(Textures& t);

#endif