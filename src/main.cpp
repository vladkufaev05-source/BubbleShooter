#include <iostream>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

#include "GameManager.h"

void EnableConsoleColors()
{
#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (GetConsoleMode(console, &mode))
    {
        SetConsoleMode(
            console,
            mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
        );
    }
#endif
}

int main()
{
    setlocale(LC_ALL, "");

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    EnableConsoleColors();

    GameManager game;
    game.run();

    return 0;
}
