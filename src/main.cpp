#include <iostream>
#include "Board.h"
#include "Score.h"
#include "GameManager.h"

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    GameManager game;
    game.run();
    return 0;
}