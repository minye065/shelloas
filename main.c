#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include "data.h"
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
static int roomHeight = 13;
static int roomWidth = 26;
// C:\Users\Period6\tcc\tcc.exe -run main.c cardTriggers.c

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
        if(gameState->roomNumber <= 4) targetEnemy->type = NORMAL;
        else if(gameState->roomNumber <= 8) targetEnemy->type = rand() % 2;
        else targetEnemy->type = rand() % 3;
        targetEnemy->hitFlashTimer = 0;
        
        do
        {
            targetEnemy->x = 1 + rand() % (roomWidth - 2);
            targetEnemy->y = 1 + rand() % (roomHeight - 2);
        } while(abs(targetEnemy->x - gameState->playerX) + abs(targetEnemy->y - gameState->playerY) < 4);
    }
}

int isTileBlocked(gameState *gameState, int x, int y)
{
    if(x <= 0 || x>= roomWidth - 1 || y<= 0 || y>= roomHeight - 1) return 1;
    if(x == gameState->playerX && y == gameState->playerY) return 1;
    for(int i = 0; i < MAX_ENEMIES; i++)
    {
        if(gameState->enemies[i].alive && gameState->enemies[i].x == x && gameState->enemies[i].y == y) return 1;
    }
    return 0;
}

int enemyMove(gameState *gameState, enemy *e, int targetX, int targetY)
{
    if(targetX == 0 && targetY == 0) return 0;
    if(!isTileBlocked(gameState, e->x + targetX, e->y + targetY))
    {
        e->x += targetX;
        e->y += targetY;
        return 1;
    }
    if(targetX != 0 && !isTileBlocked(gameState, e->x + targetX, e->y))
    {
        e->y += targetY;
        return 1;
    }
    if(targetX != 0 && !isTileBlocked(gameState, e->x, e->y + targetY))
    {
        e->y += targetY;
        return 1;
    }
}

void normalAI(gameState *gameState, enemy *e, int *moveTargetX, int *moveTargetY)
{
    int distanceToPlayerX = gameState->playerX - e->x;
    int distanceToPlayerY = gameState->playerY - e->y;
    *moveTargetX = 0;
    *moveTargetY = 0;

    if(abs(distanceToPlayerX) > abs(distanceToPlayerY))
    {
        *moveTargetX = (distanceToPlayerX > 0) ? 1 : (distanceToPlayerX < 0 ? -1 : 0);
    }
    else
    {
        *moveTargetY = (distanceToPlayerY > 0) ? 1 : (distanceToPlayerY < 0 ? -1 : 0);
    }
}

void tankAI(gameState *gameState, enemy *e, int *moveTargetX, int *moveTargetY)
{
    int distanceToPlayerX = gameState->playerX - e->x;
    int distanceToPlayerY = gameState->playerY - e->y;
    int doIReallyWantToMove = 0;
    *moveTargetX = 0;
    *moveTargetY = 0;

    if(e->data.tank.lastMovedCounter > 2)
    {
        doIReallyWantToMove = 1;
    }
    else
    {
        if(e->data.tank.lastMovedCounter == 0)
        {
            doIReallyWantToMove = ((rand() % 5) > 1) ? 0 : 1;
        }
        else
        {
            doIReallyWantToMove = ((rand() % 6) > 2) ? 0 : 1;
        }
    }

    if(doIReallyWantToMove == 1)
    {
        e->data.tank.lastMovedCounter = 0;
        if(abs(distanceToPlayerX) > abs(distanceToPlayerY))
        {
            *moveTargetX = (distanceToPlayerX > 0) ? 1 : (distanceToPlayerX < 0 ? -1 : 0);
        }
        else
        {
            *moveTargetY = (distanceToPlayerY > 0) ? 1 : (distanceToPlayerY < 0 ? -1 : 0);
        }
    }
    else
    {
        e->data.tank.lastMovedCounter++;
    }
}

void assasinAI(gameState *gameState, enemy *e, int *moveTargetX, int *moveTargetY)
{
    int worthIt = 0;
    int distanceToPlayerX = gameState->playerX - e->x;
    int distanceToPlayerY = gameState->playerY - e->y;
    *moveTargetX = 0;
    *moveTargetY = 0;

    if(gameState->enemiesAlive > 5)
    {
        worthIt = 1;
    }
    else if(gameState->enemiesAlive > 2)
    {
        worthIt = (rand() % 2 == 1) ? 0 : 1;
    }

    if(worthIt == 1)
    {
        if(abs(distanceToPlayerX) > abs(distanceToPlayerY))
        {
            *moveTargetX = (distanceToPlayerX > 0) ? 1 : (distanceToPlayerX < 0 ? -1 : 0);
        }
        else
        {
            *moveTargetY = (distanceToPlayerY > 0) ? 1 : (distanceToPlayerY < 0 ? -1 : 0);
        }
    }
    else
    {
        e->alive = 0;
    }
}

int main(void)
{
    initConsole();
    srand((unsigned)time(NULL));
    int running = 1;
    gameState runGameState = {0};
    runGameState.playerX = 6;
    runGameState.playerY = 6;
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
            else if(c == 'N')
            {
                runGameState.hp /= 2;
                if(runGameState.hp < 1) runGameState.hp = 1;
                runGameState.roomNumber++;
                runGameState.skipMessageTimer = 30;
                onRoomStart(&runGameState);
            }
            else if((c == 'w' || c == 'W') && runGameState.playerY > 1) { runGameState.playerY--; }
            else if((c == 's' || c == 'S') && runGameState.playerY < roomHeight - 2) { runGameState.playerY++; }
            else if((c == 'a' || c == 'A') && runGameState.playerX > 1) { runGameState.playerX--; }
            else if((c == 'd' || c == 'D') && runGameState.playerX < roomWidth - 2) { runGameState.playerX++; }
        }
        printf("\033[H");
        for(int y = 0; y < roomHeight; y++)
        {
            for(int x = 0; x < roomWidth; x++)
            {
                enemy *enemyHere = NULL;
                for(int i = 0; i < MAX_ENEMIES; i++)
                {
                    if(runGameState.enemies[i].alive &&
                       runGameState.enemies[i].x == x &&
                       runGameState.enemies[i].y == y)
                    {
                        enemyHere = &runGameState.enemies[i];
                        break;
                    }
                }

                if(x == runGameState.playerX && y == runGameState.playerY)
                {
                    printf("\033[96m&\033[0m");
                }
                else if(enemyHere != NULL)
                {
                    if(enemyHere->type == NORMAL) printf("\033[91m¢\033[0m");
                    else if(enemyHere->type == TANK) printf("\033[93m©\033[0m");
                    else if(enemyHere->type == ASSASIN) printf("\033[95m£\033[0m");
                }
                else if(y == 0 || y == roomHeight - 1 || x == 0 || x == roomWidth - 1)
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
        if(runGameState.skipMessageTimer > 0)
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