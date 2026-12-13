#include "Board.h"

Board::Board() {
    Clear();
}

bool Board::IsValidCoordinate(int row, int col) const {
    return row >= 0 && row < ROWS && col >= 0 && col < COLS;
}

void Board::Clear() {
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            grid[row][col] = BallColor::EMPTY;
        }
    }
}

BallColor Board::GetCell(int row, int col) const {
    if (IsValidCoordinate(row, col)) {
        return grid[row][col];
    }
    return BallColor::INVALID;
}

bool Board::SetCell(int row, int col, BallColor color) {
    if (!IsValidCoordinate(row, col)) {
        return false;
    }

    if (color != BallColor::EMPTY &&
        color != BallColor::RED &&
        color != BallColor::BLUE &&
        color != BallColor::GREEN &&
        color != BallColor::YELLOW &&
        color != BallColor::PURPLE) {
        return false;
    }

    grid[row][col] = color;
    return true;
}

void Board::Initialize(int rowsToFill) {
    Clear();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> colorDist(1, 5);

    for (int row = 0; row < rowsToFill && row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            BallColor randomColor = static_cast<BallColor>(colorDist(gen));
            grid[row][col] = randomColor;
        }
    }
}

void Board::Draw() const {
    std::cout << "  ";
    for (int col = 0; col < COLS; ++col) std::cout << "--";
    std::cout << "-\n";

    for (int row = 0; row < ROWS; ++row) {
        if (row % 2 != 0) {
            std::cout << " ";
        }
        std::cout << "|";

        for (int col = 0; col < COLS; ++col) {
            char symbol = '.';
            switch (grid[row][col]) {
            case BallColor::RED:symbol = 'R'; break;
            case BallColor::BLUE:symbol = 'B'; break;
            case BallColor::GREEN:symbol = 'G'; break;
            case BallColor::YELLOW:symbol = 'Y'; break;
            case BallColor::PURPLE:symbol = 'P'; break;
            default:symbol = '.'; break;
            }
            std::cout << symbol << " ";
        }
        std::cout << "|\n";
    }

    std::cout << "  ";
    for (int col = 0; col < COLS; ++col) std::cout << "--";
    std::cout << "-\n";
}

bool Board::isEmpty() const {
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (grid[row][col] != BallColor::EMPTY) {
                return false;
            }
        }
    }
    return true;
}

bool Board::bottomReached() const {
    for (int col = 0; col < COLS; ++col) {
        if (grid[ROWS - 1][col] != BallColor::EMPTY) {
            return true;
        }
    }
    return false;
}