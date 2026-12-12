// Board.cpp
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
            grid[row][col] = EMPTY;
        }
    }
}

int Board::GetCell(int row, int col) const {
    if (IsValidCoordinate(row, col)) {
        return grid[row][col];
    }
    return -1;
}

bool Board::SetCell(int row, int col, int color) {
    if (IsValidCoordinate(row, col)) {
        grid[row][col] = color;
        return true;
    }
    return false;
}

void Board::Initialize(int rowsToFill) {
    Clear();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> colorDist(1, 5);

    for (int row = 0; row < rowsToFill && row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            grid[row][col] = colorDist(gen);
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
                case RED:    symbol = 'R'; break;
                case BLUE:   symbol = 'B'; break;
                case GREEN:  symbol = 'G'; break;
                case YELLOW: symbol = 'Y'; break;
                case PURPLE: symbol = 'P'; break;
                default:     symbol = '.'; break;
            }
            std::cout << symbol << " ";
        }
        std::cout << "|\n";
    }

    std::cout << "  ";
    for (int col = 0; col < COLS; ++col) std::cout << "--";
    std::cout << "-\n";
}
// Board.cpp

bool Board::isEmpty() const {
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (grid[row][col] != EMPTY) {
                return false; // Нашли хоть один шарик
            }
        }
    }
    return true; // Все клетки пустые
}

bool Board::bottomReached() const {
    // Проверяем самую нижнюю строку
    for (int col = 0; col < COLS; ++col) {
        if (grid[ROWS - 1][col] != EMPTY) {
            return true; // В нижней строке есть шарик — поражение
        }
    }
    return false;
}