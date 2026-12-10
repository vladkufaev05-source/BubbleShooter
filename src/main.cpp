#include <iostream>
#include "Board.h"
#include "Score.h"

int main() {
    setlocale(LC_ALL, "Russian");
    Board board;
    Score score;
    std::cout << "Инициализация поля:\n";
    board.Initialize(4);
    board.Draw();
    std::cout << "Текущий счет: " << score.GetCurrentScore() << "\n";
    return 0;
}