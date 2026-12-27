#include "constants.hpp"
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

    SDL_HideCursor();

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
        if (hole.isBomb) {
            SDL_SetTextureColorMod(picture, BOMB_TINT.r, BOMB_TINT.g, BOMB_TINT.b);
        } else if (flashing) {
            SDL_SetTextureColorMod(picture, FLASH_TINT.r, FLASH_TINT.g, FLASH_TINT.b);
        }

        SDL_RenderTextureRotated(renderer, picture, &source, &dest, 0.0, nullptr, flip);

        if (hole.isBomb || flashing) {
            SDL_SetTextureColorMod(picture, 255, 255, 255);  // back to normal
        }
    }

    SDL_RenderTexture(renderer, t.holeFront, nullptr, &holeRect);
}

static void drawStar(SDL_Renderer* renderer, const Textures& t, const Hole& hole) {
    if (hole.starTimer <= 0.0f) {
        return;
    }

    const float progress = 1.0f - hole.starTimer / STAR_TIME;
    const float size = STAR_SIZE * STAR_GROWTH * progress;
    const float centerX = hole.x + HOLE_WIDTH / 2.0f;
    const float centerY = hole.y + STAR_Y;
    const SDL_FRect dest = {centerX - size / 2.0f,
                            centerY - size / 2.0f,
                            size, size};

    SDL_SetTextureAlphaMod(t.star, static_cast<Uint8>(255.0f * progress));
    SDL_RenderTexture(renderer, t.star, nullptr, &dest);
    SDL_SetTextureAlphaMod(t.star, 255);  // back to normal
}

static void drawMallet(SDL_Renderer* renderer, const Textures& t, const float mouseX, const float mouseY, const float swingTimer) {
    const SDL_FRect dest = {mouseX - MALLET_HEAD.x,
                            mouseY - MALLET_HEAD.y,
                            MALLET_SIZE, MALLET_SIZE};
    const double angle = swingTimer > 0.0f ? SWING_ANGLE * (swingTimer / SWING_TIME) : 0.0f;

    SDL_RenderTextureRotated(renderer, t.mallet, nullptr, &dest, angle, &MALLET_PIVOT, SDL_FLIP_NONE);
}

static void drawRect(SDL_Renderer* renderer, const SDL_FRect& rect, const SDL_Color& color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(renderer, &rect);
}

static void drawHud(SDL_Renderer* renderer, const Textures& t, const Game& game, const SDL_FPoint& shake) {
    const SDL_FRect strip = {shake.x, shake.y, static_cast<float>(WINDOW_WIDTH), STRIP_HEIGHT};
    drawRect(renderer, strip, STRIP_COLOR);

    float titleWidth, titleHeight;
    SDL_GetTextureSize(t.title, &titleWidth, &titleHeight);
    const SDL_FRect titleRect = {TITLE_X + shake.x,
                                 TITLE_Y + shake.y,
                                 titleWidth * TITLE_SCALE,
                                 titleHeight * TITLE_SCALE};
    SDL_RenderTexture(renderer, t.title, nullptr, &titleRect);

    SDL_FRect bar = TIMER_BAR;
    bar.x += shake.x;
    bar.y += shake.y;
    SDL_SetRenderDrawColor(renderer, FRAME_COLOR.r, FRAME_COLOR.g, FRAME_COLOR.b, FRAME_COLOR.a);
    SDL_RenderRect(renderer, &bar);

    const float fraction = game.timeLeft / ROUND_TIME;
    const SDL_FRect fill = {bar.x + BAR_INSET,
                            bar.y + BAR_INSET,
                            (bar.w - 2.0f * BAR_INSET) * fraction,
                            bar.h - 2.0f * BAR_INSET};
    drawRect(renderer, fill, BAR_COLOR);
}

static void drawTimesUp(SDL_Renderer* renderer, const Textures& t, const SDL_FPoint& shake) {
    const SDL_FRect everything = {shake.x, shake.y, static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)};
    drawRect(renderer, everything, DIM_COLOR);

    float width, height;
    SDL_GetTextureSize(t.timesUp, &width, &height);
    const SDL_FRect dest = {(WINDOW_WIDTH - width) / 2.0f + shake.x,
                            (WINDOW_HEIGHT - height) / 2.0f + shake.y,
                            width,
                            height};
    SDL_RenderTexture(renderer, t.timesUp, nullptr, &dest);
}

static float randomShakeOffset() {
    const int offset = SDL_rand(2 * SHAKE_PIXELS + 1) - SHAKE_PIXELS;
    return static_cast<float>(offset);
}

void draw(SDL_Renderer* renderer, const Textures& textures, const Game& game) {
    // first layer of grass will cover edges on shake
    SDL_RenderTextureTiled(renderer, textures.grass, nullptr, 1.0f, nullptr);

    SDL_FPoint shake = {0.0f, 0.0f};
    if (game.shakeTimer > 0.0f) {
        shake.x = randomShakeOffset();
        shake.y = randomShakeOffset();
        const SDL_FRect grass = {shake.x, shake.y, WINDOW_WIDTH, WINDOW_HEIGHT};
        SDL_RenderTextureTiled(renderer, textures.grass, nullptr, 1.0f, &grass);
    }

    for (Hole hole : game.holes) {
        hole.x += shake.x;
        hole.y += shake.y;
        drawHole(renderer, textures, hole);
        drawStar(renderer, textures, hole);
    }

    float mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);
    drawMallet(renderer, textures, mouseX + shake.x, mouseY + shake.y, game.swingTimer);

    drawHud(renderer, textures, game, shake);

    if (game.gameOver) {
        drawTimesUp(renderer, textures, shake);
    }

    SDL_RenderPresent(renderer);
}