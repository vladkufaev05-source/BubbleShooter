#include "RecordsTable.h"
#include <iostream>
#include <fstream>

RecordsTable::RecordsTable() : count(0) {
    LoadFromFile();
}

void RecordsTable::Sort() {

    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (records[j].score < records[j + 1].score) {
                Record temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}

void RecordsTable::Add(const std::string& playerName, int playerScore) {
  
    if (count < MAX_RECORDS) {
        records[count].name = playerName;
        records[count].score = playerScore;
        count++;
    } 
    else if (playerScore > records[MAX_RECORDS - 1].score) {
        records[MAX_RECORDS - 1].name = playerName;
        records[MAX_RECORDS - 1].score = playerScore;
    } else {
        return; 
    }
    
    Sort();
    SaveToFile();
}

void RecordsTable::Show() const {
    std::cout << "\n=== ТАБЛИЦА РЕКОРДОВ ===\n";
    if (count == 0) {
        std::cout << "Рекордов пока нет.\n";
        return;
    }
    for (int i = 0; i < count; ++i) {
        std::cout << i + 1 << ". " << records[i].name << " - " << records[i].score << "\n";
    }
    std::cout << "========================\n";
}

bool RecordsTable::SaveToFile() const {
    std::ofstream file("records.txt");
    if (!file.is_open()) return false;

    for (int i = 0; i < count; ++i) {
        file << records[i].name << ";" << records[i].score << "\n";
    }
    return true;
}

void RecordsTable::LoadFromFile() {
    std::ifstream file("records.txt");
    if (!file.is_open()) return; 

    count = 0;
    std::string line;
    while (count < MAX_RECORDS && std::getline(file, line)) {
        size_t pos = line.find(';');
        if (pos != std::string::npos) {
            records[count].name = line.substr(0, pos);
            try {
                records[count].score = std::stoi(line.substr(pos + 1));
                count++;
            } catch (...) {
               
            }
        }
    }
    Sort(); 
}