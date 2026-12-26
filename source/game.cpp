#include "game.hpp"

void resetGame(Game& game) {
    for (int i = 0; i < HOLE_COUNT; i++) {
        Hole& hole = game.holes[i];
        int col = i % HOLE_COLS;
        int row = i / HOLE_COLS;
        hole.x = FIRST_HOLE_X + col * HOLE_GAP_X;
        hole.y = FIRST_HOLE_Y + row * HOLE_GAP_Y;

        hole.state = MoleState::Hidden;
        hole.shown = 0.0f;
        hole.timer = 0.0f;
        hole.starTimer = 0.0f;
        hole.facingLeft = false;  // TODO: may not need this
    }

    game.score = 0;
    game.swingTimer = 0.0f;
    game.gameOver = false;
}