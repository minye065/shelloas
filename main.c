#include <stdio.h>
#include <stdlib.h>
#include <time.h>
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
            targetEnemy->x = (1 + rand()) % (roomWidth - 2);
            targetEnemy->y = (1 + rand() )% (roomHeight - 2);
        } while(abs(targetEnemy->x - gameState->playerX) + abs(targetEnemy->y - gameState->playerY) < 4);
    }
}


int main(void)
{
    initConsole();
    int running = 1;
    gameState runGameState = {0};
    runGameState.playerX = 11;
    runGameState.playerY = 5;
    runGameState.hp = 100;
    runGameState.maxHp = 100;
    runGameState.roomNumber = 1;
    onRoomStart(&runGameState);
    while(running)
    {
        while(_kbhit())
        {
            int c = _getch();
            if(c == 27) running = 0;
            else if(c == ' ')
            {

            }
            else if(c == '1')
            {

            }
            else if(/*(*/c == 'N' /* || c == 'n')  && (GetAsyncKeyState(VK_SHIFT) & 0x8000) */)
            {
                runGameState.hp /= 2;
                if(runGameState.hp < 1) runGameState.hp = 1;
                runGameState.roomNumber++;
                runGameState.skipMessageTimer = 30;
                onRoomStart(&runGameState);
            }
            else if ((c == 'w' || c == 'W') && runGameState.playerY > 1) { runGameState.playerY--; }
            else if ((c == 's' || c == 'S') && runGameState.playerY < roomHeight - 2) { runGameState.playerY++; }
            else if ((c == 'a' || c == 'A') && runGameState.playerX > 1) { runGameState.playerX--; }
            else if ((c == 'd' || c == 'D') && runGameState.playerX < roomWidth - 2) { runGameState.playerX++; }
        }
        printf("\033[H");
        for(int y = 0; y < roomHeight; y++)
        {
            for(int x = 0; x < roomWidth; x++)
            {
                if(x == runGameState.playerX && y ==runGameState.playerY)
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
        printf("Room: %d | HP: %d/%d\033[K\n", runGameState.roomNumber, runGameState.hp, runGameState.maxHp);
        printf("\033[H");
        for (int y = 0; y < roomHeight; y++)
        {
            for (int x = 0; x < roomWidth; x++)
            {
                enemy *enemyHere = NULL;
                for (int i = 0; i < MAX_ENEMIES; i++)
                {
                    if (runGameState.enemies[i].alive &&
                        runGameState.enemies[i].x == x &&
                        runGameState.enemies[i].y == y)
                    {
                        enemyHere = &runGameState.enemies[i];
                        break;
                    }
                }

                if (x == runGameState.playerX && y == runGameState.playerY)
                {
                    printf("\033[96m&\033[0m");
                }
                else if (enemyHere != NULL)
                {
                    if (enemyHere->type == NORMAL)       printf("\033[91m¢\033[0m");
                    else if (enemyHere->type == TANK)    printf("\033[93m©\033[0m");
                    else if (enemyHere->type == ASSASIN) printf("\033[95m£\033[0m");
                }
                else if (y == 0 || y == roomHeight - 1 || x == 0 || x == roomWidth - 1)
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
        if (runGameState.skipMessageTimer > 0)
        {
            printf("\033[92mRoom skipped!\033[0m\033[K\n");
            runGameState.skipMessageTimer--;
        }
        else
        {
            printf("\033[K\n");
        }
        fflush(stdout);
        Sleep(33);
    }
    printf("\033[?25h\033[?1049l");
    return 0;
}