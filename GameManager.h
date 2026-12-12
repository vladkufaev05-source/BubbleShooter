// GameManager.h
#pragma once
#include <string>
#include "Board.h" // <--- Теперь GameManager знает про Board

class GameManager {
private:
    std::string playerName;
    bool running;
    Board board; // <--- Поле участника 1

    void showMenu() const;
    int getUserChoice() const;
    void startGame();
    void showRecords();
    void changeName();

public:
    GameManager();
    void run();
};