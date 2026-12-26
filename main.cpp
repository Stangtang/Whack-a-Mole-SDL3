#include <SDL3/SDL_main.h>

#include "game.hpp"

int main(int, char*[]) {
    SDLContext graphics;
    if (!initSDL(graphics)) {
        return EXIT_FAILURE;
    }

    auto& renderer = graphics.renderer;

    return EXIT_SUCCESS;
}