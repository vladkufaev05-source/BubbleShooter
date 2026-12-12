
#include "GameManager.h"
#include <iostream>
#include <limits>
#include <string>
#include <algorithm>  
#include <cctype>     

GameManager::GameManager() : playerName("Игрок"), running(true) {}

void GameManager::showMenu() const {
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
    std::cout << "Текущий игрок: " << playerName << "\n";
    std::cout << "1. Начать игру\n";
    std::cout << "2. Ввести или изменить имя игрока\n";
    std::cout << "3. Продолжить сохранённую игру (пока недоступно)\n";
    std::cout << "4. Посмотреть таблицу рекордов\n";
    std::cout << "5. Выйти из игры\n";
    std::cout << "Выбор: ";
}

int GameManager::getUserChoice() const {
    std::string input;
    std::getline(std::cin, input);
    if (input.length() == 1 && input[0] >= '1' && input[0] <= '5') {
        return input[0] - '0';
    }
    return 0;
}

void GameManager::changeName() {
    std::cout << "Введите новое имя (до 20 символов): ";
    std::string newName;
    std::getline(std::cin, newName);

    size_t start = newName.find_first_not_of(" \t");
    size_t end = newName.find_last_not_of(" \t");
    if (start == std::string::npos) {
        std::cout << "Имя не может быть пустым. Оставлено старое: " << playerName << "\n";
        return;
    }
    newName = newName.substr(start, end - start + 1);

    if (newName.length() > 20) {
        newName = newName.substr(0, 20);
        std::cout << "Имя обрезано до 20 символов.\n";
    }

    playerName = newName;
    std::cout << "Имя успешно изменено на: " << playerName << "\n";
}

void GameManager::startGame() {
    // Создание новой сессии
    std::cout << "\n=== ИГРА ===\n";
    std::cout << "Игрок: " << playerName << "\n";

    board.Initialize(4);
    
    bool gameRunning = true;
    bool paused = false;

    while (gameRunning) {
      
        if (paused) {
            std::cout << "\n--- ПАУЗА ---\n";
            std::cout << "1. Продолжить\n";
            std::cout << "2. Выйти в главное меню\n";
            std::cout << "Ваш выбор: ";

            std::string choice;
            std::getline(std::cin, choice);

            if (choice == "1") {
                paused = false;
            }
            else if (choice == "2") {
                gameRunning = false;
            }
            else {
                std::cout << "Некорректный ввод.\n";
            }
            continue;
        }

        //  Отрисовка 
        std::cout << "\n";
        board.Draw();
        

        std::cout << "\n[A] Влево  [D] Вправо  [Space] Выстрел\n";
        std::cout << "[P] Пауза  [M] Выйти в меню\n";
        std::cout << "Команда: ";

        //  Ввод 
        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) continue; 

        char cmd = std::tolower(input[0]); 

        if (cmd == 'p') {
            paused = true;
        }
        else if (cmd == 'm') {
            std::cout << "Вы точно хотите выйти в меню? (y/n): ";
            std::string confirm;
            std::getline(std::cin, confirm);
            if (!confirm.empty() && std::tolower(confirm[0]) == 'y') {
                gameRunning = false; // Выход в меню
            }
        }
        else if (cmd == 'a' || cmd == 'd') {
            std::cout << "[ЗАГЛУШКА] Пушка повернула.\n";

        }
        else if (cmd == ' ') {
            std::cout << "[ЗАГЛУШКА] Выстрел.\n";
      
        }
        else {
            std::cout << "Неизвестная команда.\n";
        }

        if (board.isEmpty()) {
            std::cout << "\nПОБЕДА! Поле очищено.\n";
            gameRunning = false; // Сессия завершена
        }
        else if (board.bottomReached()) {
            std::cout << "\nПОРАЖЕНИЕ. Шарики достигли низа.\n";
            gameRunning = false; // Сессия завершена
        }
    }

    std::cout << "Возврат в главное меню...\n";
}


void GameManager::showRecords() {
    std::cout << "\n[ЗАГЛУШКА] Таблица рекордов пуста.\n";
    std::cout << "Нажмите Enter...";
    std::cin.get();
}

void GameManager::run() {
    while (running) {
        showMenu();
        int choice = getUserChoice();
        
        switch (choice) {
            case 1: 
                startGame(); 
                break;
            case 2: 
                changeName(); 
                break;
            case 3: 
                std::cout << "Сохранений пока нет.\n"; 
                break;
            case 4: 
                showRecords(); 
                break;
            case 5: 
                running = false; 
                std::cout << "Выход из игры. До свидания!\n"; 
                break;
            case 0: 
            default: 
                std::cout << "Некорректный ввод. Введите число от 1 до 5.\n"; 
                break;
        }
    }
}