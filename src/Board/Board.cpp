#include "Board.h"

#include <cmath>
#include <iostream>
#include <random>

// Получение ANSI-кода соответствующего цвета.
const char* GetBallColorCode(BallColor color)
{
    switch (color)
    {
        case BallColor::RED:
            return "\033[91m"; // Красный

        case BallColor::BLUE:
            return "\033[94m"; // Синий

        case BallColor::GREEN:
            return "\033[92m"; // Зелёный

        case BallColor::YELLOW:
            return "\033[93m"; // Жёлтый

        case BallColor::PURPLE:
            return "\033[95m"; // Фиолетовый

        default:
            return "\033[0m";
    }
}

// Преобразование цвета шара в букву.
char GetBallSymbol(BallColor color)
{
    switch (color)
    {
        case BallColor::RED:
            return 'R';

        case BallColor::BLUE:
            return 'B';

        case BallColor::GREEN:
            return 'G';

        case BallColor::YELLOW:
            return 'Y';

        case BallColor::PURPLE:
            return 'P';

        default:
            return '.';
    }
}

Board::Board()
{
    Clear();
}

bool Board::IsValidCoordinate(int row, int col) const
{
    return row >= 0 && row < ROWS && col >= 0 && col < COLS;
}

bool Board::WorldToCell(double x, double y, int& row, int& col) const
{
    row = static_cast<int>(std::floor(y));

    if (row < 0 || row >= ROWS)
    {
        return false;
    }

    double offset = (row % 2 == 0) ? 0.0 : 0.5;
    col = static_cast<int>(std::round(x - offset));

    return IsValidCoordinate(row, col);
}

bool Board::HasCollision(double x, double y) const
{
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (grid[row][col] == BallColor::EMPTY)
            {
                continue;
            }

            double offset = (row % 2 == 0) ? 0.0 : 0.5;

            double ballX = col + offset;
            double ballY = row + 0.5;

            double dx = x - ballX;
            double dy = y - ballY;

            double distanceSquared = dx * dx + dy * dy;

            if (distanceSquared <= 1.15 * 1.15)
            {
                return true;
            }
        }
    }

    return false;
}

bool Board::ReachedTop(double y) const
{
    return y <= 0.0;
}

bool Board::PlaceBallNear(
    double x,
    double y,
    BallColor color,
    int& placedRow,
    int& placedCol)
{
    if (color == BallColor::EMPTY ||
        color == BallColor::INVALID)
    {
        return false;
    }

    bool candidates[ROWS][COLS] = {};

    // Если снаряд достиг верхней границы,
    // ищем свободное место в первой строке.
    if (ReachedTop(y))
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (grid[0][col] == BallColor::EMPTY)
            {
                candidates[0][col] = true;
            }
        }
    }
    else
    {
        // Ищем шары, рядом с которыми произошло столкновение.
        for (int row = 0; row < ROWS; ++row)
        {
            for (int col = 0; col < COLS; ++col)
            {
                if (grid[row][col] == BallColor::EMPTY)
                {
                    continue;
                }

                double offset = (row % 2 == 0) ? 0.0 : 0.5;

                double ballX = col + offset;
                double ballY = row + 0.5;

                double dx = x - ballX;
                double dy = y - ballY;

                if (dx * dx + dy * dy <= 1.15 * 1.15)
                {
                    NeighborList neighbors = GetNeighbors(row, col);

                    for (int i = 0; i < neighbors.count; ++i)
                    {
                        Point neighbor = neighbors.points[i];

                        if (grid[neighbor.row][neighbor.col] ==
                            BallColor::EMPTY)
                        {
                            candidates[neighbor.row][neighbor.col] = true;
                        }
                    }
                }
            }
        }
    }

    // Выбираем ближайшую свободную ячейку.
    double minDistance = 1e9;

    int bestRow = -1;
    int bestCol = -1;

    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (!candidates[row][col])
            {
                continue;
            }

            double offset = (row % 2 == 0) ? 0.0 : 0.5;

            double cellX = col + offset;
            double cellY = row + 0.5;

            double dx = x - cellX;
            double dy = y - cellY;

            double distanceSquared = dx * dx + dy * dy;

            if (distanceSquared < minDistance)
            {
                minDistance = distanceSquared;
                bestRow = row;
                bestCol = col;
            }
        }
    }

    if (bestRow == -1)
    {
        return false;
    }

    grid[bestRow][bestCol] = color;

    placedRow = bestRow;
    placedCol = bestCol;

    return true;
}

void Board::Clear()
{
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            grid[row][col] = BallColor::EMPTY;
        }
    }
}

BallColor Board::GetCell(int row, int col) const
{
    if (IsValidCoordinate(row, col))
    {
        return grid[row][col];
    }

    return BallColor::INVALID;
}

bool Board::SetCell(int row, int col, BallColor color)
{
    if (!IsValidCoordinate(row, col))
    {
        return false;
    }

    if (color != BallColor::EMPTY &&
        color != BallColor::RED &&
        color != BallColor::BLUE &&
        color != BallColor::GREEN &&
        color != BallColor::YELLOW &&
        color != BallColor::PURPLE)
    {
        return false;
    }

    grid[row][col] = color;

    return true;
}

void Board::Initialize(int rowsToFill)
{
    Clear();

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> colorDist(1, 5);

    for (int row = 0; row < rowsToFill && row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            grid[row][col] = static_cast<BallColor>(colorDist(gen));
        }
    }
}

// Отрисовка игрового поля с цветными буквами.
void Board::Draw() const
{
    std::cout << "  ";

    for (int col = 0; col < COLS; ++col)
    {
        std::cout << "--";
    }

    std::cout << "-\n";

    for (int row = 0; row < ROWS; ++row)
    {
        // Смещение нечётных строк.
        if (row % 2 != 0)
        {
            std::cout << " ";
        }

        std::cout << "|";

        for (int col = 0; col < COLS; ++col)
        {
            BallColor color = grid[row][col];

            char symbol = GetBallSymbol(color);

            if (color == BallColor::EMPTY)
            {
                std::cout << symbol << " ";
            }
            else
            {
                std::cout << GetBallColorCode(color)
                          << symbol
                          << "\033[0m ";
            }
        }

        std::cout << "|\n";
    }

    std::cout << "  ";

    for (int col = 0; col < COLS; ++col)
    {
        std::cout << "--";
    }

    std::cout << "-\n";
}

bool Board::isEmpty() const
{
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (grid[row][col] != BallColor::EMPTY)
            {
                return false;
            }
        }
    }

    return true;
}

bool Board::bottomReached() const
{
    for (int col = 0; col < COLS; ++col)
    {
        if (grid[ROWS - 1][col] != BallColor::EMPTY)
        {
            return true;
        }
    }

    return false;
}

NeighborList Board::GetNeighbors(int row, int col) const
{
    NeighborList neighbors;
    neighbors.count = 0;

    if (!IsValidCoordinate(row, col))
    {
        return neighbors;
    }

    int offsetsEven[6][2] = {
        {-1, -1}, {-1, 0},
        {0, -1}, {0, 1},
        {1, -1}, {1, 0}
    };

    int offsetsOdd[6][2] = {
        {-1, 0}, {-1, 1},
        {0, -1}, {0, 1},
        {1, 0}, {1, 1}
    };

    for (int i = 0; i < 6; ++i)
    {
        int dRow = (row % 2 == 0)
            ? offsetsEven[i][0]
            : offsetsOdd[i][0];

        int dCol = (row % 2 == 0)
            ? offsetsEven[i][1]
            : offsetsOdd[i][1];

        int nRow = row + dRow;
        int nCol = col + dCol;

        if (IsValidCoordinate(nRow, nCol))
        {
            neighbors.points[neighbors.count] = {nRow, nCol};
            neighbors.count++;
        }
    }

    return neighbors;
}

PointList Board::FindMatches(int startRow, int startCol) const
{
    PointList matches;
    matches.count = 0;

    if (!IsValidCoordinate(startRow, startCol) ||
        grid[startRow][startCol] == BallColor::EMPTY)
    {
        return matches;
    }

    BallColor targetColor = grid[startRow][startCol];

    bool visited[ROWS][COLS] = {};
    Point queue[ROWS * COLS];

    int head = 0;
    int tail = 0;

    queue[tail++] = {startRow, startCol};
    visited[startRow][startCol] = true;

    while (head < tail)
    {
        Point current = queue[head++];

        matches.points[matches.count++] = current;

        NeighborList neighbors = GetNeighbors(
            current.row,
            current.col
        );

        for (int i = 0; i < neighbors.count; ++i)
        {
            Point n = neighbors.points[i];

            if (!visited[n.row][n.col] &&
                grid[n.row][n.col] == targetColor)
            {
                visited[n.row][n.col] = true;
                queue[tail++] = n;
            }
        }
    }

    return matches;
}

int Board::RemoveGroup(const PointList& group)
{
    if (group.count < 3)
    {
        return 0;
    }

    for (int i = 0; i < group.count; ++i)
    {
        if (IsValidCoordinate(
            group.points[i].row,
            group.points[i].col))
        {
            grid[group.points[i].row][group.points[i].col] =
                BallColor::EMPTY;
        }
    }

    return group.count;
}

int Board::DropFloatingBalls()
{
    bool connected[ROWS][COLS] = {};
    Point queue[ROWS * COLS];

    int head = 0;
    int tail = 0;

    // Находим все шары, соединённые с верхней строкой.
    for (int col = 0; col < COLS; ++col)
    {
        if (grid[0][col] != BallColor::EMPTY)
        {
            queue[tail++] = {0, col};
            connected[0][col] = true;
        }
    }

    // Поиск связанных шаров с помощью BFS.
    while (head < tail)
    {
        Point current = queue[head++];

        NeighborList neighbors = GetNeighbors(
            current.row,
            current.col
        );

        for (int i = 0; i < neighbors.count; ++i)
        {
            Point n = neighbors.points[i];

            if (!connected[n.row][n.col] &&
                grid[n.row][n.col] != BallColor::EMPTY)
            {
                connected[n.row][n.col] = true;
                queue[tail++] = n;
            }
        }
    }

    // Удаляем все шары, не соединённые с верхней границей.
    int dropped = 0;

    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (grid[row][col] != BallColor::EMPTY &&
                !connected[row][col])
            {
                grid[row][col] = BallColor::EMPTY;
                dropped++;
            }
        }
    }

    return dropped;
}

void Board::HandlePlacedBall(int row, int col, Score& score)
{
    if (!IsValidCoordinate(row, col) ||
        grid[row][col] == BallColor::EMPTY)
    {
        return;
    }

    PointList matches = FindMatches(row, col);

    int matchedCount = 0;
    int droppedCount = 0;

    // Удаляем группу, если найдено три или больше шаров.
    if (matches.count >= 3)
    {
        matchedCount = RemoveGroup(matches);
        droppedCount = DropFloatingBalls();
    }

    score.AddPoints(matchedCount, droppedCount);
}
