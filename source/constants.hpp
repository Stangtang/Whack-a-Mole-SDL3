#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>

// Window
constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;
constexpr float MAX_DT = 0.1f;  // the longest frame allowed in seconds

// Holes
constexpr int HOLE_COLS = 3;
constexpr int HOLE_ROWS = 3;
constexpr int HOLE_COUNT = HOLE_COLS * HOLE_ROWS;
constexpr float HOLE_WIDTH = 200.0f;
constexpr float HOLE_HEIGHT = 100.0f;
constexpr float FIRST_HOLE_X = 70.0f;
constexpr float FIRST_HOLE_Y = 176.0f;
constexpr float HOLE_GAP_X = 230.0f;
constexpr float HOLE_GAP_Y = 160.0f;

// Moles
constexpr float MOLE_WIDTH = 120.0f;
constexpr float MOLE_OFFSET_X = 40.0f;  // from edge of hole
constexpr float MOLE_BASE_Y = 70.0f;
constexpr float MOLE_MAX_SHOW = 130.0f;
constexpr float RISE_SPEED = 520.0f;

// Bomb Moles
constexpr int BOMB_ONE_IN = 5;
constexpr int BOMB_PENALTY = 5;
// constexpr SDL_Color BOMB_TINT = {75, 8, 4, 255};
constexpr SDL_Color BOMB_TINT = {110, 25, 5, 255};
// constexpr SDL_Color BOMB_TINT = {165, 45, 5, 255};
constexpr float SHAKE_TIME = 0.25f;
constexpr int SHAKE_PIXELS = 30;  // maximum in each direction

// Round and Timing
constexpr float ROUND_TIME = 60.0f;
constexpr float START_UP_TIME = 1.2f;  // time moles stay up at the start of a round
constexpr float END_UP_TIME = 0.55f;   // and at the end of the round
constexpr float START_SPAWN_GAP = 0.9f;
constexpr float END_SPAWN_GAP = 0.45f;
constexpr int SPAWN_TRIES = 10;
constexpr float BONK_TIME = 0.4f;   // time a bonked mole is dazed
constexpr float FLASH_TIME = 0.1f;  // and how long it flashes red
constexpr SDL_Color FLASH_TINT = {255, 120, 120, 255};
constexpr float SWING_TIME = 0.15f;
constexpr float STAR_TIME = 0.4f;  // time for a star to fade away

// Mallet
constexpr float MALLET_SIZE = 128.0f;
constexpr SDL_FPoint MALLET_HEAD = {15.0f, 75.0f};
constexpr SDL_FPoint MALLET_PIVOT = {110.5f, 110.5f};  // end of the handle
constexpr double SWING_ANGLE = -35.0;

// Star
constexpr float STAR_SIZE = 96.0f;
constexpr float STAR_GROWTH = 1.5f;
constexpr float STAR_Y = -40.0f;  // from top of hole

// HUD
constexpr float STRIP_HEIGHT = 70.0f;
constexpr float TITLE_X = 12.0f;
constexpr float TITLE_Y = 2.0f;
constexpr float TITLE_SCALE = 0.4f;
constexpr SDL_FRect TIMER_BAR = {470.0f, 24.0f, 300.0f, 22.0f};
constexpr float BAR_INSET = 4.0f;

constexpr SDL_Color STRIP_COLOR = {20, 50, 20, 110};     // transparent green
constexpr SDL_Color FRAME_COLOR = {255, 255, 255, 255};  // white
constexpr SDL_Color BAR_COLOR = {155, 225, 93, 255};     // bright green
constexpr SDL_Color DIM_COLOR = {0, 0, 0, 120};

#endif