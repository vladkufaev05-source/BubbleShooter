#include <clocale>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "GameManager.h"

namespace
{
    void InitializeConsole()
    {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);


        std::setlocale(LC_CTYPE, ".UTF-8");

        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

        if (console == INVALID_HANDLE_VALUE || console == nullptr)
        {
            return;
        }

        DWORD mode = 0;

        if (GetConsoleMode(console, &mode))
        {
            SetConsoleMode(
                console,
                mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
            );
        }
#else
        std::setlocale(LC_CTYPE, "");
#endif
    }
}

int main()
{
    InitializeConsole();

    GameManager game;
    game.run();

    return 0;
}
