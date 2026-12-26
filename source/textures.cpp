#include "game.hpp"

SDL_Texture* loadTexture(SDL_Renderer* renderer, const char* path) {
    SDL_Texture* texture = IMG_LoadTexture(renderer, path);
    if (texture == nullptr) {
        SDL_Log("Couldn't load %s: %s", path, SDL_GetError());
    }
    return texture;
}

bool loadTextures(SDL_Renderer* renderer, Textures& t) {
    t.grass = loadTexture(renderer, "assets/grass.png");
    t.holeBack = loadTexture(renderer, "assets/hole_back.png");
    t.holeFront = loadTexture(renderer, "assets/hole_front.png");
    t.mole = loadTexture(renderer, "assets/mole.png");
    t.moleBonked = loadTexture(renderer, "assets/mole_bonked.png");
    t.mallet = loadTexture(renderer, "assets/mallet.png");
    t.star = loadTexture(renderer, "assets/star.png");
    t.title = loadTexture(renderer, "assets/title.png");
    t.timesUp = loadTexture(renderer, "assets/times_up.png");

    return t.grass &&
           t.holeBack &&
           t.holeFront &&
           t.mole &&
           t.moleBonked &&
           t.mallet &&
           t.star &&
           t.title &&
           t.timesUp;
}

void destroyTexture(SDL_Texture*& texture) {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void destroyTextures(Textures& t) {
    destroyTexture(t.grass);
    destroyTexture(t.holeBack);
    destroyTexture(t.holeFront);
    destroyTexture(t.mole);
    destroyTexture(t.moleBonked);
    destroyTexture(t.mallet);
    destroyTexture(t.star);
    destroyTexture(t.title);
    destroyTexture(t.timesUp);
}