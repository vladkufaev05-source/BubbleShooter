#pragma once

class Score {
private:
    int currentScore;

public:
    Score();
    void AddPoints(int matchedCount, int droppedCount);
    int GetCurrentScore() const;
    void Reset();
};