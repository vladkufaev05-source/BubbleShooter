#include <iostream>
#include <random>
#include <vector>
#include <utility>
// main.cpp
#include "GameManager.h"
#include <clocale>


int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
   
	GameManager game;
    game.run();
    
    setlocale(LC_ALL, "");
    Board board;
    std::cout << "Инициализация поля\n";
    board.Initialize(4);
    board.Draw();
    return 0;
}
