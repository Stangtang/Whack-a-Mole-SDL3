#include "game.hpp"

SDL_Texture* loadTexture(SDL_Renderer* renderer, const char* path) {
    SDL_Texture* texture = IMG_LoadTexture(renderer, path);
    if (texture == nullptr) {
        SDL_Log("Couldn't load %s: %s", path, SDL_GetError());
    }
    return texture;
}