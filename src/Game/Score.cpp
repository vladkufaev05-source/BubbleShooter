#include "Score.h"

Score::Score() : currentScore(0) {}

void Score::AddPoints(int matchedCount, int floatingCount) {
    if (matchedCount > 0) {
        currentScore += (10 * matchedCount) + (20 * floatingCount);
    }
}

int Score::GetCurrentScore() const {
    return currentScore;
}

void Score::Reset() {
    currentScore = 0;
}

void Score::SetCurrentScore(int value) {
    if (value >= 0) {
        currentScore = value;
    }
}
