#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

#include "GameManager.h"

namespace
{
    void InitializeConsole()
    {
        std::setlocale(LC_ALL, "");

#ifdef _WIN32
        SetConsoleCP(CP_UTF8);
        SetConsoleOutputCP(CP_UTF8);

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
