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
        hole.starTimer = 0.0f;
    }

    game.score = 0;
    game.timeLeft = ROUND_TIME;
    game.spawnTimer = START_SPAWN_GAP;
    game.swingTimer = 0.0f;
    game.shakeTimer = 0.0f;
    game.gameOver = false;
}

static float lerp(const float a, const float b, const float t) {
    return a + (b - a) * t;
}

static void spawnMole(Game& game) {
    for (int triesLeft = SPAWN_TRIES; --triesLeft >= 0;) {
        Hole& hole = game.holes[SDL_rand(HOLE_COUNT)];
        if (hole.state != MoleState::Hidden) {
            continue;
        }

        hole.state = MoleState::Rising;
        hole.facingLeft = (SDL_rand(2) == 0);
        hole.isBomb = (SDL_rand(BOMB_ONE_IN) == 0);
        return;
    }
}

static void updateHole(Hole& hole, const float dt, const float upTime) {
    switch (hole.state) {
        case MoleState::Hidden:
            break;

        case MoleState::Rising:
            hole.shown += RISE_SPEED * dt;
            if (hole.shown >= MOLE_MAX_SHOW) {
                hole.shown = MOLE_MAX_SHOW;
                hole.state = MoleState::Up;
                hole.timer = upTime;
            }
            break;

        case MoleState::Up:
        case MoleState::Bonked:
            hole.timer -= dt;
            if (hole.timer <= 0.0f) {
                hole.state = MoleState::Sinking;
            }
            break;

        case MoleState::Sinking:
            hole.shown -= RISE_SPEED * dt;
            if (hole.shown <= 0.0f) {
                hole.shown = 0.0f;
                hole.state = MoleState::Hidden;
            }
            break;
    }

    if (hole.starTimer > 0.0f) {
        hole.starTimer -= dt;
    }
}

bool updateGame(Game& game, const float dt) {                // return false if game is over, and true otherwise
    game.shakeTimer = std::max(0.0f, game.shakeTimer - dt);  // allow bombs to finish shaking after time is up

    if (game.gameOver) {
        return false;
    }

    game.timeLeft -= dt;
    if (game.timeLeft <= 0.0f) {
        game.timeLeft = 0.0f;
        game.gameOver = true;
        return false;
    }

    const float progress = 1.0f - game.timeLeft / ROUND_TIME;
    const float upTime = lerp(START_UP_TIME, END_UP_TIME, progress);

    for (Hole& hole : game.holes) {
        updateHole(hole, dt, upTime);
    }

    game.spawnTimer -= dt;
    if (game.spawnTimer <= 0.0f) {
        spawnMole(game);
        game.spawnTimer += lerp(START_SPAWN_GAP, END_SPAWN_GAP, progress);
    }

    if (game.swingTimer > 0.0f) {
        game.swingTimer -= dt;
    }

    return true;
}

SDL_FRect moleRect(const Hole& hole) {
    return {hole.x + MOLE_OFFSET_X,
            hole.y + MOLE_BASE_Y - hole.shown,
            MOLE_WIDTH,
            hole.shown};
}

static bool whack(Game& game, const SDL_FPoint mousePos) {  // return true if a mole got whacked, false otherwise
    for (Hole& hole : game.holes) {
        const bool canHit = hole.state == MoleState::Rising || hole.state == MoleState::Up;
        SDL_FRect rect = moleRect(hole);

        if (canHit && SDL_PointInRectFloat(&mousePos, &rect)) {
            hole.state = MoleState::Bonked;
            hole.timer = BONK_TIME;
            hole.starTimer = STAR_TIME;

            if (hole.isBomb) {
                game.score -= BOMB_PENALTY;
                game.shakeTimer = SHAKE_TIME;
            } else {
                ++game.score;
            }
            return true;
        }
    }

    return false;
}

bool handleClick(Game& game, const float x, const float y) {  // return true if score got updated, false otherwise
    game.swingTimer = SWING_TIME;
    const SDL_FPoint mousePos = {x, y};
    return !game.gameOver && whack(game, mousePos);
}