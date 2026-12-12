// Common.h
#pragma once

const int ROWS = 12;
const int COLS = 14;

enum BallColor {
    EMPTY = 0,
    RED = 1,
    BLUE = 2,
    GREEN = 3,
    YELLOW = 4,
    PURPLE = 5
};

constexpr int MAX_TRAJECTORY_POINTS = 500;