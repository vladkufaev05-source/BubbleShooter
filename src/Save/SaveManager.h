#pragma once

#include <string>
#include "Board.h"
#include "Score.h"

class SaveManager {
public:
    static bool Save(
        const std::string& filename,
        const std::string& playerName,
        const Score& score,
        const Board& board,
        double shooterAngle,
        int shooterColor
    );

    static bool Load(
        const std::string& filename,
        std::string& outPlayerName,
        Score& outScore,
        Board& outBoard,
        double& outShooterAngle,
        int& outShooterColor
    );
};
