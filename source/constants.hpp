#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

// TODO: rename constants?

// Window
constexpr int WINDOW_W = 800;
constexpr int WINDOW_H = 600;
constexpr float MAX_DELTA = 0.1f;  // the longest frame allowed in seconds

// Holes
constexpr int HOLE_COLS = 3;
constexpr int HOLE_ROWS = 3;
constexpr int HOLE_COUNT = HOLE_COLS * HOLE_ROWS;
constexpr float HOLE_W = 200.0f;
constexpr float HOLE_H = 100.0f;
constexpr float FIRST_HOLE_X = 70.0f;
constexpr float FIRST_HOLE_Y = 176.0f;
constexpr float HOLE_GAP_X = 230.0f;
constexpr float HOLE_GAP_Y = 160.0f;

// Moles
constexpr float MOLE_W = 120.0f;
constexpr float MOLE_OFFSET_X = 40.0f;  // from edge of hole
constexpr float MOLE_BASE_Y = 70.0f;
constexpr float MOLE_MAX_SHOW = 130.0f;
constexpr float RISE_SPEED = 520.0f;

// Round and Timing
constexpr float ROUND_TIME = 60.0f;
constexpr float START_UP_TIME = 1.2f;  // amount of time moles wait at the beginning of a round
constexpr float END_UP_TIME = 0.55f;   // and by the end of the round
constexpr float START_SPAWN_GAP = 0.9f;
constexpr float END_SPAWN_GAP = 0.45f;
constexpr int SPAWN_TRIES = 10;

#endif