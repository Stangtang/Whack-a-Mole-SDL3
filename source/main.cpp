#include <SDL3/SDL_main.h>

#include "game.hpp"

bool windowShouldClose(const SDL_Event& event) {
    return event.type == SDL_EVENT_QUIT || (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE);
}

bool processEvents() {  // return false if window should close
    static SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (windowShouldClose(event)) {
            return false;
        }

        // if (event.type != SDL_EVENT_KEY_DOWN || event.key.repeat) {
        //     continue;
        // }
    }

    return true;
}

int main(int, char*[]) {
    GraphicsContext graphics;
    if (!initSDL(graphics)) {
        return EXIT_FAILURE;
    }

    auto& renderer = graphics.renderer;

    Textures textures;
    if (!loadTextures(renderer.get(), textures)) {
        destroyTextures(textures);  // destroy loaded ones
        return EXIT_FAILURE;
    }

    Game game;
    resetGame(game);

    Uint64 lastTime = SDL_GetTicks();  // TODO: rename variable?

    while (processEvents()) {
        const Uint64 now = SDL_GetTicks();
        const float dt = std::min(MAX_DT, (now - lastTime) / 1000.0f);
        lastTime = now;

        updateGame(game, dt);

        draw(renderer.get(), textures, game);
    }

    return EXIT_SUCCESS;
}