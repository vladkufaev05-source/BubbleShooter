
#include <iostream>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Board.h"
#include "Score.h"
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

    EnableConsoleColors();

    GameManager game;
    game.run();

    return 0;
}
