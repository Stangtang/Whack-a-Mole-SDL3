#include <SDL3/SDL_main.h>

#include "game.hpp"

static bool windowShouldClose(const SDL_Event& event) {
    return event.type == SDL_EVENT_QUIT || (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE);
}

static void updateTitle(SDL_Window* window, const Game& game) {
    std::string title = "Whack-a-Mole    Score: " + std::to_string(game.score);

    if (game.gameOver) {
        title += "    (press R to play again)";
    }

    SDL_SetWindowTitle(window, title.c_str());
}

static bool processEvents(Game& game, SDL_Window* window) {  // return false if window should close
    static SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (windowShouldClose(event)) {
            return false;
        }

        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
            if (handleClick(game, event.button.x, event.button.y)) {
                updateTitle(window, game);
            }
        }

        if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
            if (event.key.key == SDLK_R && game.gameOver) {
                resetGame(game);
                updateTitle(window, game);
            }
        }
    }

    return true;
}

int main(int, char*[]) {
    GraphicsContext graphics;
    if (!initSDL(graphics)) {
        return EXIT_FAILURE;
    }

    auto& renderer = graphics.renderer;
    auto& window = graphics.window;

    Textures textures;
    if (!loadTextures(renderer.get(), textures)) {
        destroyTextures(textures);  // destroy loaded ones
        return EXIT_FAILURE;
    }

    Game game;
    resetGame(game);
    updateTitle(window.get(), game);

    Uint64 lastTimePoint = SDL_GetTicks();

    while (processEvents(game, window.get())) {
        const Uint64 now = SDL_GetTicks();
        const float dt = std::min(MAX_DT, (now - lastTimePoint) / 1000.0f);
        lastTimePoint = now;

        if (!updateGame(game, dt)) {
            updateTitle(window.get(), game);
        }

        draw(renderer.get(), textures, game);
    }

    destroyTextures(textures);
    return EXIT_SUCCESS;
}