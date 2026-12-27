#include "game.hpp"

bool initSDL(GraphicsContext& graphics) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }
    std::atexit(SDL_Quit);

    graphics.window.reset(SDL_CreateWindow("Whack-a-Mole", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_HIGH_PIXEL_DENSITY));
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

static void drawHole(SDL_Renderer* renderer, const Textures& t, const Hole& hole) {
    const SDL_FRect holeRect = {hole.x, hole.y, HOLE_WIDTH, HOLE_HEIGHT};
    SDL_RenderTexture(renderer, t.holeBack, nullptr, &holeRect);

    if (hole.shown > 0.0f) {
        SDL_FRect source = {0.0f, 0.0f, MOLE_WIDTH, hole.shown};
        SDL_FRect dest = moleRect(hole);

        const bool bonked = hole.state == MoleState::Bonked;
        SDL_Texture* picture = bonked ? t.moleBonked : t.mole;
        SDL_FlipMode flip = hole.facingLeft ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

        const bool flashing = bonked && hole.timer > BONK_TIME - FLASH_TIME;
        if (flashing) {
            SDL_SetTextureColorMod(picture, FLASH_TINT.r, FLASH_TINT.g, FLASH_TINT.b);
        }

        SDL_RenderTextureRotated(renderer, picture, &source, &dest, 0.0, nullptr, flip);

        if (flashing) {
            SDL_SetTextureColorMod(picture, 255, 255, 255);  // back to normal
        }
    }

    SDL_RenderTexture(renderer, t.holeFront, nullptr, &holeRect);
}

void draw(SDL_Renderer* renderer, const Textures& textures, const Game& game) {
    SDL_RenderTextureTiled(renderer, textures.grass, nullptr, 1.0f, nullptr);

    for (const Hole& hole : game.holes) {
        drawHole(renderer, textures, hole);
    }

    SDL_RenderPresent(renderer);
}