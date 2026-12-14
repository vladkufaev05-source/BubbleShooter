#pragma once

#include <iostream>
#include <random>
#include <utility>
#include "../Game/Score.h"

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

struct Point {
    int row;
    int col;
};

struct NeighborList {
    Point points[6];
    int count;
};

struct PointList {
    Point points[ROWS * COLS];
    int count;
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

    bool WorldToCell(double x, double y, int& row, int& col) const;
    bool HasCollision(double x, double y) const;
    bool ReachedTop(double y) const;

    bool PlaceBallNear(
        double x,
        double y,
        BallColor color,
        int& placedRow,
        int& placedCol
    );

    void Initialize(int rowsToFill);
    void Draw() const;

    bool isEmpty() const;
    bool bottomReached() const;

    NeighborList GetNeighbors(int row, int col) const;
    PointList FindMatches(int startRow, int startCol) const;

    int RemoveGroup(const PointList& group);
    int DropFloatingBalls();

    void HandlePlacedBall(int row, int col, Score& score);
};
