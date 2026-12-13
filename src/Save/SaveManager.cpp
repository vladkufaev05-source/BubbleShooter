
#include "SaveManager.h"
#include <fstream>
#include <iostream>

bool SaveManager::Save(const std::string& filename,
    const std::string& playerName,
    const Score& score,
    const Board& board) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: Не удалось открыть файл для записи.\n";
        return false;
    }

    file << "PLAYER=" << playerName << "\n";
    file << "SCORE=" << score.GetCurrentScore() << "\n";

    file << "BOARD:\n";
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            int colorAsInt = static_cast<int>(board.GetCell(r, c));
            file << colorAsInt << " ";
        }
        file << "\n";
    }

    file.close();
    return true;
}

bool SaveManager::Load(const std::string& filename,
    std::string& outPlayerName,
    Score& outScore,
    Board& outBoard) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: Файл сохранения не найден.\n";
        return false;
    }

    std::string line;
  
    if (std::getline(file, line) && line.find("PLAYER=") == 0) {
        outPlayerName = line.substr(7); 
    }
    else {
        return false; 
    }

    // Читаем очки
    if (std::getline(file, line) && line.find("SCORE=") == 0) {
        outScore.SetCurrentScore(std::stoi(line.substr(6)));
    }
    else {
        return false;
    }

    if (!(std::getline(file, line) && line == "BOARD:")) {
        return false;
    }

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            int colorAsInt;
            if (!(file >> colorAsInt)) {
                std::cerr << "Ошибка: Поврежденный формат поля.\n";
                return false;
            }
            BallColor color = static_cast<BallColor>(colorAsInt);
            outBoard.SetCell(r, c, color);
        }
    }

    file.close();
    return true;
}