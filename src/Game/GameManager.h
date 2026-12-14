#pragma once

#include <string>
#include "Board.h"
#include "Score.h"
#include "SaveManager.h"
#include "RecordsTable.h"
#include "../shooter/cannon/Shooter.h"

class GameManager {
private:
    std::string playerName;
    bool running;

    Board board;
    Score score;
    RecordsTable records;
    Shooter shooter;

    void continueGame();
    void playGameLoop();
    void ShootProjectile();

    void showMenu() const;
    int getUserChoice() const;
    void startGame();
    void showRecords();
    void changeName();

public:
    GameManager();
    void run();
};
