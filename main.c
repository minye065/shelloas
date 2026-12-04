#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include "data.h"
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
// C:\Users\Period6\tcc\tcc.exe -run main.c cardTriggers.c
static int roomHeight = 12;
static int roomWidth = 24;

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
    int count = 4 * gameState->roomNumber - 2 * gameState->roomNumber;
    if(count > MAX_ENEMIES) count = MAX_ENEMIES;

    for(int i = 0; i < MAX_ENEMIES; i++) gameState->enemies[i].alive = 0;

    for(int i = 0; i < count; i++)
    {
        enemy *targetEnemy = &gameState->enemies[i];
        targetEnemy->alive = 1;
        if(gameState->roomNumber < 4) targetEnemy->type = 1;
        if(gameState->roomNumber > 4 && gameState->roomNumber < 8) targetEnemy->type = rand() % 2;
        if(gameState->roomNumber > 8) targetEnemy->type = rand() % 3;
        targetEnemy->hitFlashTimer = 0;
        
        do
        {
            targetEnemy->x = 1 + rand() % roomWidth - 2;
            targetEnemy->y = 1 + rand() % roomHeight - 2;
        } while(abs(targetEnemy->x - gameState->playerX) + abs(targetEnemy->y - gameState->playerY) < 4);
    }
}


int main(void)
{
    initConsole();
    int running = 1;
    int px = 10, py = 5;
    gameState runGameState = {0};
    while(running)
    {
        while(_kbhit())
        {
            int c = _getch();
            if(c == 27) running = 0;
            if(c == ' ')
            {
                runGameState.hp /= 2;
                if(runGameState.hp < 1) runGameState.hp = 1;
                runGameState.roomNumber++;
                onRoomStart(&runGameState);
            }
            if(c == '1')
            {
                
            }
            if(c == 'N') ;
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