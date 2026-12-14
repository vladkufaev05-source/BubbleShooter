#include "SaveManager.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <cmath>

bool SaveManager::Save(
    const std::string& filename,
    const std::string& playerName,
    const Score& score,
    const Board& board,
    double shooterAngle,
    int shooterColor
) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Ошибка: Не удалось открыть файл для записи.\n";
        return false;
    }

    file << "PLAYER=" << playerName << "\n";
    file << "SCORE=" << score.GetCurrentScore() << "\n";
    file << "ANGLE=" << shooterAngle << "\n";
    file << "COLOR=" << shooterColor << "\n";

    file << "BOARD:\n";

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            int colorAsInt = static_cast<int>(board.GetCell(r, c));
            file << colorAsInt << " ";
        }

        file << "\n";
    }

    if (!file.good()) {
        std::cerr << "Ошибка: Не удалось записать сохранение.\n";
        return false;
    }

    return true;
}

bool SaveManager::Load(
    const std::string& filename,
    std::string& outPlayerName,
    Score& outScore,
    Board& outBoard,
    double& outShooterAngle,
    int& outShooterColor
) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Ошибка: Файл сохранения не найден.\n";
        return false;
    }

    std::string line;
    std::string loadedPlayerName;

    int loadedScore;
    double loadedAngle;
    int loadedColor;


    if (!std::getline(file, line) || line.find("PLAYER=") != 0) {
        return false;
    }

    loadedPlayerName = line.substr(7);

    if (loadedPlayerName.empty() || loadedPlayerName.length() > 20) {
        return false;
    }


    if (!std::getline(file, line) || line.find("SCORE=") != 0) {
        return false;
    }

    try {
        std::string value = line.substr(6);
        size_t pos = 0;

        loadedScore = std::stoi(value, &pos);

        if (pos != value.length() || loadedScore < 0) {
            return false;
        }
    }
    catch (...) {
        return false;
    }

    // Читаем угол пушки.
    if (!std::getline(file, line) || line.find("ANGLE=") != 0) {
        return false;
    }

    try {
        std::string value = line.substr(6);
        size_t pos = 0;

        loadedAngle = std::stod(value, &pos);

        if (pos != value.length() ||
            !std::isfinite(loadedAngle) ||
            loadedAngle < 30.0 ||
            loadedAngle > 150.0) {
            return false;
        }
    }
    catch (...) {
        return false;
    }

    if (!std::getline(file, line) || line.find("COLOR=") != 0) {
        return false;
    }

    try {
        std::string value = line.substr(6);
        size_t pos = 0;

        loadedColor = std::stoi(value, &pos);

        if (pos != value.length() ||
            loadedColor < 1 ||
            loadedColor > 5) {
            return false;
        }
    }
    catch (...) {
        return false;
    }

    if (!std::getline(file, line) || line != "BOARD:") {
        return false;
    }


    Board loadedBoard;

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            int colorAsInt;

            if (!(file >> colorAsInt)) {
                std::cerr << "Ошибка: Поврежденный формат поля.\n";
                return false;
            }

            if (colorAsInt < 0 || colorAsInt > 5) {
                std::cerr << "Ошибка: Некорректный цвет шара.\n";
                return false;
            }

            if (!loadedBoard.SetCell(
                r, c, static_cast<BallColor>(colorAsInt))) {
                return false;
            }
        }
    }


    file >> std::ws;

    if (!file.eof()) {
        std::cerr << "Ошибка: Лишние данные в файле сохранения.\n";
        return false;
    }


    outPlayerName = loadedPlayerName;
    outScore.SetCurrentScore(loadedScore);
    outBoard = loadedBoard;
    outShooterAngle = loadedAngle;
    outShooterColor = loadedColor;

    return true;
}
