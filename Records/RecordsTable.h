#pragma once
#include <string>

const int MAX_RECORDS = 10;

struct Record {
    std::string name;
    int score;
};

class RecordsTable {
private:
    Record records[MAX_RECORDS];
    int count;

    void Sort();

public:
    RecordsTable(); 

    void Add(const std::string& playerName, int playerScore);
    void Show() const;
    bool SaveToFile() const;
    void LoadFromFile();
};