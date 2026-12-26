#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

// TODO: rename constants?

// window
constexpr int WINDOW_W = 800;
constexpr int WINDOW_H = 600;
constexpr float MAX_DELTA = 0.1f;  // the longest frame allowed in seconds

// holes
constexpr int HOLE_COLS = 3;
constexpr int HOLE_ROWS = 3;
constexpr int HOLE_COUNT = HOLE_COLS * HOLE_ROWS;
constexpr float HOLE_W = 200.0f;
constexpr float HOLE_H = 100.0f;
constexpr float FIRST_HOLE_X = 70.0f;
constexpr float FIRST_HOLE_Y = 176.0f;
constexpr float HOLE_GAP_X = 230.0f;
constexpr float HOLE_GAP_Y = 160.0f;

#endif