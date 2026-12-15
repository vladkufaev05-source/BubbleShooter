#include "GameManager.h"

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

// Преобразование числового значения цвета в букву.
char GetColorLetter(int color)
{
    switch (color)
    {
        case 1: return 'R'; // Красный
        case 2: return 'B'; // Синий
        case 3: return 'G'; // Зелёный
        case 4: return 'Y'; // Жёлтый
        case 5: return 'P'; // Фиолетовый
        default: return '?';
    }
}

// Получение ANSI-кода соответствующего цвета.
const char* GetColorCode(int color)
{
    switch (color)
    {
        case 1: return "\033[91m"; // Красный
        case 2: return "\033[94m"; // Синий
        case 3: return "\033[92m"; // Зелёный
        case 4: return "\033[93m"; // Жёлтый
        case 5: return "\033[95m"; // Фиолетовый
        default: return "\033[0m";
    }
}

GameManager::GameManager()
    : playerName("Игрок"),
      running(true),
      shooter(COLS / 2.0, ROWS)
{
}

void GameManager::showMenu() const
{
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
    std::cout << "Текущий игрок: " << playerName << "\n";
    std::cout << "1. Начать игру\n";
    std::cout << "2. Ввести или изменить имя игрока\n";
    std::cout << "3. Продолжить сохранённую игру\n";
    std::cout << "4. Посмотреть таблицу рекордов\n";
    std::cout << "5. Выйти из игры\n";
    std::cout << "Выбор: ";
}

int GameManager::getUserChoice() const
{
    std::string input;

    if (!std::getline(std::cin, input))
    {
        return -1;
    }

    if (input.length() == 1 &&
        input[0] >= '1' &&
        input[0] <= '5')
    {
        return input[0] - '0';
    }

    return 0;
}

void GameManager::changeName()
{
    std::cout << "Введите новое имя (до 20 символов): ";

    std::string newName;

    if (!std::getline(std::cin, newName))
    {
        running = false;
        return;
    }

    size_t start = newName.find_first_not_of(" \t");
    size_t end = newName.find_last_not_of(" \t");

    if (start == std::string::npos)
    {
        std::cout << "Имя не может быть пустым. Оставлено старое: "
                  << playerName << "\n";
        return;
    }

    newName = newName.substr(start, end - start + 1);

    if (newName.length() > 20)
    {
        newName = newName.substr(0, 20);
        std::cout << "Имя обрезано до 20 символов.\n";
    }

    playerName = newName;

    std::cout << "Имя успешно изменено на: "
              << playerName << "\n";
}

void GameManager::startGame()
{
    std::cout << "\n=== НОВАЯ ИГРА ===\n";

    board.Initialize(4);
    score.Reset();
    shooter.Reset();

    playGameLoop();
}

void GameManager::continueGame()
{
    std::cout << "\n=== ЗАГРУЗКА ИГРЫ ===\n";

    playGameLoop();
}

void GameManager::ShootProjectile()
{
    Projectile projectile = shooter.Shoot();

    const double deltaTime = 0.05;
    const double minX = 0.0;
    const double maxX = COLS - 0.5;

    int placedRow = -1;
    int placedCol = -1;

    bool ballPlaced = false;

    std::cout << "\nСнаряд запущен!\n";

    int steps = 0;
    const int maxSteps = 1000;

    while (projectile.IsActive() && steps < maxSteps)
    {
        projectile.Update(deltaTime, minX, maxX);

        ++steps;

        double x = projectile.GetX();
        double y = projectile.GetY();

        // Проверяем достижение верхней границы.
        if (board.ReachedTop(y))
        {
            projectile.Stop();

            ballPlaced = board.PlaceBallNear(
                x,
                y,
                static_cast<BallColor>(projectile.GetColor()),
                placedRow,
                placedCol
            );

            break;
        }

        // Проверяем столкновение с другими шарами.
        if (board.HasCollision(x, y))
        {
            projectile.Stop();

            ballPlaced = board.PlaceBallNear(
                x,
                y,
                static_cast<BallColor>(projectile.GetColor()),
                placedRow,
                placedCol
            );

            break;
        }
    }

    if (!ballPlaced)
    {
        projectile.Stop();
        std::cout << "Не удалось разместить шар на поле.\n";
        return;
    }

    std::cout << "Шар размещён в ячейке: "
              << placedRow << ", " << placedCol << "\n";

    board.HandlePlacedBall(placedRow, placedCol, score);

    std::cout << "Выстрел завершён.\n";
    std::cout << "Текущий счёт: "
              << score.GetCurrentScore() << "\n";
}

void GameManager::playGameLoop()
{
    bool gameRunning = true;
    bool paused = false;

    while (gameRunning)
    {
        if (paused)
        {
            std::cout << "\n--- ПАУЗА ---\n";
            std::cout << "1. Продолжить\n";
            std::cout << "2. Выйти в меню\n";
            std::cout << "Выбор: ";

            std::string choice;

            if (!std::getline(std::cin, choice))
            {
                running = false;
                return;
            }

            if (choice == "1")
            {
                paused = false;
            }
            else if (choice == "2")
            {
                gameRunning = false;
            }
            else
            {
                std::cout << "Некорректный ввод.\n";
            }

            continue;
        }

        // Проверка победы.
        if (board.isEmpty())
        {
            std::cout << "\nПОБЕДА! Счёт: "
                      << score.GetCurrentScore()
                      << "\nНажмите Enter...";

            records.Add(playerName, score.GetCurrentScore());

            std::cin.get();
            gameRunning = false;
            continue;
        }

        // Проверка поражения.
        if (board.bottomReached())
        {
            std::cout << "\nПОРАЖЕНИЕ. Счёт: "
                      << score.GetCurrentScore()
                      << "\nНажмите Enter...";

            records.Add(playerName, score.GetCurrentScore());

            std::cin.get();
            gameRunning = false;
            continue;
        }

        std::cout << "\n";

        board.Draw();

        std::cout << "Очки: "
                  << score.GetCurrentScore() << "\n";

        std::cout << "Угол пушки: "
                  << shooter.GetAngle() << " градусов\n";

        // Выводим следующий шар соответствующим цветом.
        int nextColor = shooter.GetCurrentColor();

        std::cout << "Следующий шар: "
                  << GetColorCode(nextColor)
                  << GetColorLetter(nextColor)
                  << "\033[0m\n";

        std::cout << "\n[A] Влево  [D] Вправо  [Space] Выстрел\n";
        std::cout << "[S] Сохранить  [P] Пауза  [M] Выйти\n";
        std::cout << "Команда: ";

        std::string input;

        if (!std::getline(std::cin, input))
        {
            running = false;
            return;
        }

        if (input.empty())
        {
            continue;
        }

        char cmd = static_cast<char>(
            std::tolower(static_cast<unsigned char>(input[0]))
        );

        if (cmd == 's')
        {
            if (SaveManager::Save(
                "savegame.txt",
                playerName,
                score,
                board,
                shooter.GetAngle(),
                shooter.GetCurrentColor()
            ))
            {
                std::cout << "УСПЕХ: Игра сохранена!\n";
            }
            else
            {
                std::cout << "ОШИБКА: Не удалось сохранить.\n";
            }
        }
        else if (cmd == 'p')
        {
            paused = true;
        }
        else if (cmd == 'm')
        {
            gameRunning = false;
        }
        else if (cmd == 'a')
        {
            shooter.Aim(-1);

            std::cout << "Пушка повернулась влево. Угол: "
                      << shooter.GetAngle() << "\n";
        }
        else if (cmd == 'd')
        {
            shooter.Aim(1);

            std::cout << "Пушка повернулась вправо. Угол: "
                      << shooter.GetAngle() << "\n";
        }
        else if (cmd == ' ')
        {
            ShootProjectile();
        }
        else
        {
            std::cout << "Неизвестная команда.\n";
        }
    }
}

void GameManager::showRecords()
{
    records.Show();

    std::cout << "Нажмите Enter для возврата в меню...";
    std::cin.get();
}

void GameManager::run()
{
    while (running)
    {
        showMenu();

        int choice = getUserChoice();

        switch (choice)
        {
            case -1:
                std::cout << "\nВвод завершён. Выход из игры.\n";
                running = false;
                break;

            case 1:
                startGame();
                break;

            case 2:
                changeName();
                break;

            case 3:
            {
                double savedAngle;
                int savedColor;

                if (SaveManager::Load(
                    "savegame.txt",
                    playerName,
                    score,
                    board,
                    savedAngle,
                    savedColor
                ))
                {
                    shooter.RestoreState(savedAngle, savedColor);

                    std::cout << "Игра успешно загружена!\n";
                    continueGame();
                }
                else
                {
                    std::cout << "Не удалось загрузить игру "
                              << "(файл не найден или повреждён).\n";
                }

                break;
            }

            case 4:
                showRecords();
                break;

            case 5:
                running = false;
                break;

            default:
                std::cout << "Некорректный ввод.\n";
                break;
        }
    }
}
