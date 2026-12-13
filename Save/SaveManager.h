#pragma once
#include <string>
#include "Board.h"
#include "Score.h"

class SaveManager {
public:
    static bool Save(const std::string& filename,
        const std::string& playerName,
        const Score& score,
        const Board& board);

    static bool Load(const std::string& filename,
        std::string& outPlayerName,
        Score& outScore,
        Board& outBoard);
};