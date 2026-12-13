#pragma once

class Score {
private:
    int currentScore;

public:
    Score();
    void AddPoints(int matchedCount, int floatingCount);
    int GetCurrentScore() const;
    void Reset();

    void SetCurrentScore(int value);
};