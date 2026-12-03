#include <stdio.h>
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

void initConsole(void)
{
    SetConsoleOutputCP(65001);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    printf("\033[?1049h\033[?25l\033[2J");
}

void onRoomStart(gameState *gameState)
{
    int count = 4 * g-roomNumber - 2 * g-roomNUmber;
}


int main(void)
{
    initConsole();
    int running = 1;
    int px = 10, py = 5;
    int roomHeight = 12;
    int roomWidth = 24;

    while(running)
    {
        while(_kbhit())
        {
            int c = _getch();
            if(c == 27) running = 0;
            if(c == ' ')
            {
                
            }
            if(c == '1')
            {
                
            }
            else if ((c == 'w' || c == 'W') && py > 1) { py--; }
            else if ((c == 's' || c == 'S') && py < roomHeight - 2) { py++; }
            else if ((c == 'a' || c == 'A') && px > 1) { px--; }
            else if ((c == 'd' || c == 'D') && px < roomWidth - 2) { px++; }
        }
        printf("\033[H");
        for(int y = 0; y < roomHeight; y++)
        {
            for(int x = 0; x < roomWidth; x++)
            {
                if(x == px && y ==py)
                {
                    printf("\033[96m&\033[0m");
                }
                else if(y == 0 || y == roomHeight - 1 || x ==0 || x == roomWidth - 1)
                {
                    printf("\033[90m█\033[0m");
                }
                else
                {
                    printf("\033[90m.\033[0m");
                }
            }
            printf("\n");
        }
        fflush(stdout);
        Sleep(33);
    }
    printf("\033[?25h\033[?1049l");
    return 0;
}