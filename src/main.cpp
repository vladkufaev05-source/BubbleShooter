#include <iostream>
#include <random>
#include <vector>
#include <utility>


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

    bool IsValidCoordinate(int row, int col) const {
        return row >= 0 && row < ROWS && col >= 0 && col < COLS;
    }

public:

    Board() {
        Clear();
    }

    void Clear() {
        for (int row = 0; row < ROWS; ++row) {
            for (int col = 0; col < COLS; ++col) {
                grid[row][col] = EMPTY;
            }
        }
    }

    int GetCell(int row, int col) const {
        if (IsValidCoordinate(row, col)) {
            return grid[row][col];
        }
        return -1;
    }

    bool SetCell(int row, int col, int color) {
        if (IsValidCoordinate(row, col)) {
            grid[row][col] = color;
            return true;
        }
        return false;
    }

    void Initialize(int rowsToFill) {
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

    void Draw() const {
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
};

int main() {
    setlocale(LC_ALL, "");
    Board board;
    std::cout << "Инициализация поля\n";
    board.Initialize(4);
    board.Draw();
    return 0;
}