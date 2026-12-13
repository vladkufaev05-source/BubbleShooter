#include "Score.h"

Score::Score() : currentScore(0) {}

void Score::AddPoints(int matchedCount, int droppedCount) {
    if (matchedCount > 0) {
        currentScore += (10 * matchedCount) + (20 * droppedCount);
    }
}

int Score::GetCurrentScore() const { return currentScore; }
void Score::Reset() { currentScore = 0; }