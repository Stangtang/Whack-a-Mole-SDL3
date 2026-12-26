#include <SDL3/SDL_render.h>

#include "game.hpp"

bool initSDL(GraphicsContext& graphics) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }
    std::atexit(SDL_Quit);

    graphics.window.reset(SDL_CreateWindow("Whack-a-Mole", WINDOW_W, WINDOW_H, SDL_WINDOW_HIGH_PIXEL_DENSITY));
    if (!graphics.window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return false;
    }

    graphics.renderer.reset(SDL_CreateRenderer(graphics.window.get(), nullptr));
    if (!graphics.renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return false;
    }

    SDL_SetRenderVSync(graphics.renderer.get(), 1);

    SDL_SetRenderDrawBlendMode(graphics.renderer.get(), SDL_BLENDMODE_BLEND);

    SDL_Surface* icon = IMG_Load("assets/icon.png");
    if (icon != nullptr) {
        SDL_SetWindowIcon(graphics.window.get(), icon);
        SDL_DestroySurface(icon);  // safe to destroy
    }

    return true;
}

void draw(SDL_Renderer* renderer, const Textures& textures) {
    SDL_RenderTextureTiled(renderer, textures.grass, nullptr, 1.0f, nullptr);

    SDL_RenderPresent(renderer);
}