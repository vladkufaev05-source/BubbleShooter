#pragma once

#include <iostream>
#include <random>
#include <utility>

const int ROWS = 12;
const int COLS = 14;

enum class BallColor {
    INVALID = -1,
    EMPTY = 0,
    RED = 1,
    BLUE = 2,
    GREEN = 3,
    YELLOW = 4,
    PURPLE = 5
};


class Board {
private:
    BallColor grid[ROWS][COLS];
    bool IsValidCoordinate(int row, int col) const;

public:
    Board();
    void Clear();
    BallColor GetCell(int row, int col) const;
    bool SetCell(int row, int col, BallColor color);
    void Initialize(int rowsToFill);
    void Draw() const;
    bool isEmpty() const;
    bool bottomReached() const;
};