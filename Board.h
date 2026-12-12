// Board.h
#pragma once
#include <iostream>
#include <random> // нужно для Initialize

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

class Board {
private:
    int grid[ROWS][COLS];

    bool IsValidCoordinate(int row, int col) const;

public:
    Board();
    bool isEmpty() const;
    bool bottomReached() const;
    void Clear();
    int GetCell(int row, int col) const;
    bool SetCell(int row, int col, int color);
    void Initialize(int rowsToFill);
    void Draw() const;
};