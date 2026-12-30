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
static int running = 0;
//0 = exit
//1 = running game
//2 = redo state

// C:\Users\Period6\tcc\tcc.exe -run main.c cardTriggers.c
//& "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\Launch-VsDevShell.ps1" -SkipAutomaticLocation
//cl main.c cardTriggers.c /Fe:main.exe; if ($?) { .\main.exe }

#ifndef ENABLE_QUICK_EDIT_MODE
#define ENABLE_QUICK_EDIT_MODE 0x0040
#endif
#ifndef ENABLE_EXTENDED_FLAGS
#define ENABLE_EXTENDED_FLAGS 0x0080
#endif

void initConsole(void)
{
    SetConsoleOutputCP(65001);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD inMode = 0;
    GetConsoleMode(hIn, &inMode);
    inMode &= ~ENABLE_QUICK_EDIT_MODE;
    inMode |= ENABLE_EXTENDED_FLAGS;
    SetConsoleMode(hIn, inMode);
    printf("\033[?1049h\033[?25l\033[2J");
}

void onRoomStart(gameState *gameState)
{
    int count = 4 * gameState->roomNumber - 2 * gameState->roomNumber;
    if(count > MAX_ENEMIES) count = MAX_ENEMIES;
    gameState->enemiesAlive = count;

    for(int i = 0; i < MAX_ENEMIES; i++) gameState->enemies[i].alive = 0;

    for(int i = 0; i < count; i++)
    {
        enemy *targetEnemy = &gameState->enemies[i];
        targetEnemy->alive = 1;
        if(gameState->roomNumber <= 4) targetEnemy->type = NORMAL;
        else if(gameState->roomNumber <= 8) targetEnemy->type = rand() % 2;
        else targetEnemy->type = rand() % 3;
        targetEnemy->data = (union data){0};
        targetEnemy->hitFlashTimer = 0;
        do
        {
            targetEnemy->x = 1 + rand() % (roomWidth - 2);
            targetEnemy->y = 1 + rand() % (roomHeight - 2);
        } while(abs(targetEnemy->x - gameState->playerX) + abs(targetEnemy->y - gameState->playerY) < 4);
        if(targetEnemy->type == NORMAL)
        {
            targetEnemy->hp = 2;
            targetEnemy->data.normal.baseStartingDamage = 2;
        }
        if(targetEnemy->type == TANK)
        {
            targetEnemy->hp = 4;
            targetEnemy->data.normal.baseStartingDamage = 1;
        }
        if(targetEnemy->type == ASSASIN)
        {
            targetEnemy->hp = 1;
            targetEnemy->data.normal.baseStartingDamage = 10;
        }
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
        e->x += targetX;
        return 1;
    }
    if(targetY != 0 && !isTileBlocked(gameState, e->x, e->y + targetY))
    {
        e->y += targetY;
        return 1;
    }
    return 0;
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
        e->data.assasin.disappearanceResolved = 1;
        gameState->enemiesAlive--;
    }
}

enemy *enemyAt(gameState *gameState, int x, int y)
{
    for(int i = 0; i < MAX_ENEMIES; i++)
    {
        if(gameState->enemies[i].alive &&
            gameState->enemies[i].x == x &&
            gameState->enemies[i].y == y)
        {
            return &gameState->enemies[i];
        }
    }
    return(NULL);
}
void onPlayerTurnComplete(gameState *gameState)
{
    for(int i = 0; i < MAX_ENEMIES; i++)
    {
        if(gameState->enemies[i].alive != 1) continue;
        enemy *enemy = &gameState->enemies[i];
        if(abs(gameState->playerX - enemy->x) <= 1 && (abs(gameState->playerY - enemy->y)) <= 1)
        {
            if(enemy->type == NORMAL) gameState->hp -= enemy->data.normal.baseStartingDamage;
            else if(enemy->type == TANK) gameState->hp -= enemy->data.tank.baseStartingDamage;
            else if(enemy->type == ASSASIN) gameState->hp -= enemy->data.assasin.baseStartingDamage;
        }

        int moveTargetX = 100;
        int moveTargetY = 100;
        if(gameState->enemies[i].type == NORMAL)
        {
            normalAI(gameState, &gameState->enemies[i], &moveTargetX, &moveTargetY);
        }
        else if(gameState->enemies[i].type == TANK)
        {
            tankAI(gameState, &gameState->enemies[i], &moveTargetX, &moveTargetY);
        }
        else if(gameState->enemies[i].type == ASSASIN)
        {
            assasinAI(gameState, &gameState->enemies[i], &moveTargetX, &moveTargetY);
        }
        enemyMove(gameState, &gameState->enemies[i], moveTargetX, moveTargetY);
    }
}
void render(gameState* gameState)
{
    const char* compass[3] = {"\\|/", "-&-", "/|\\"};
    const char* slashes[3][3] =
    {
        {"◜", "◠", "◝"},
        {"(", " ", ")"},
        {"◟", "◡", "◞"}
    };
    printf("\033[H");
    for(int y = 0; y < roomHeight; y++)
    {
        for(int x = 0; x < roomWidth; x++)
        {
            enemy *enemyHere = enemyAt(gameState, x, y);
            if((x == gameState->playerX) && (y == gameState->playerY))
            {
                printf("\033[96m&\033[0m");
            }
            else if(enemyHere != NULL)
            {
                const char* color = "\033[91m";
                const char* symbol = "£";
                if(enemyHere->type == NORMAL) { symbol = "¢";}
                else if(enemyHere->type == TANK) { symbol = "©";}
                if(enemyHere->hitFlashTimer > 0) color = "\033[94m";
                printf("%s%s\033[0m", color, symbol);
            }
            else if(gameState->missAnimTimer > 0 && x == gameState->missX && y == gameState->missY)
            {
                printf("\033[97m%s\033[0m", slashes[gameState->attackY + 1][gameState->attackX + 1]);
            }
            else if((y == 0) || (y == roomHeight - 1) || (x == 0) || (x == roomWidth - 1))
            {
                printf("\033[90m█\033[0m");
            }
            else
            {
                printf("\033[90m.\033[0m");
            }
        }
        int yOffset = y - roomHeight / 2;
        if((yOffset >= -1) && (yOffset <= 1))
        {
            printf("  ");
            for(int col = 0; col < 3; col++)
            {
                int xOffset = col - 1;
                const char* color = "\033[90m";
                if((gameState->isAttacking || gameState->attackTimer > 0) && xOffset == gameState->attackX && yOffset == gameState->attackY) color = "\033[91m";
                printf("%s%c\033[0m ", color, compass[yOffset + 1][col]);
            }
        }
        printf("\n");
    }
    printf("Room: %d | HP: %d/%d\033[K\n", gameState->roomNumber, gameState->hp, gameState->maxHp);
    if(gameState->skipMessageTimer > 0)
    {
        printf("\033[92mRoom skipped!\033[0m\033[K\n");
    }
    else
    {
        printf("\033[K\n");
    }
    fflush(stdout);
}

int handleOnPlayerAttack(gameState* gameState)
{
    int x = 0;
    int y = 0;
    gameState->attackX = 0;
    gameState->attackY = 0;
    render(gameState);
    while(1)
    {
        int c = _getch();
        if(c == ' ') break;
        else if(c == 'q') {x = -1; y = -1;}
        else if(c == 'w') {x = 0; y = -1;}
        else if(c == 'e') {x = 1; y = -1;}
        else if(c == 'd') {x = 1; y = 0;}
        else if(c == 'c') {x = 1; y = 1;}
        else if(c == 'x') {x = 0; y = 1;}
        else if(c == 'z') {x = -1; y = 1;}
        else if(c == 'a') {x = -1; y = 0;}
        else if(c == 'N')
        {
            gameState->hp /= 2;
            if(gameState->hp < 1) gameState->hp = 1;
            gameState->roomNumber++;
            gameState->skipMessageTimer = 30;
            onRoomStart(gameState);
            return 0;
        }
        else if(c == 27) {running = 0; return 0;}
        gameState->attackX = x;
        gameState->attackY = y;
        render(gameState);
    }
    if((x == 0) && (y == 0)) return 1;
    enemy *target = enemyAt(gameState, gameState->playerX + x, gameState->playerY + y);
    if(target == NULL)
    {
        gameState->missAnimTimer = 4;
        gameState->missX = gameState->playerX + x;
        gameState->missY = gameState->playerY + y;
    }
    else
    {
        target->hp -= gameState->damage;
        target->hitFlashTimer = 2;
        if(target->hp <= 0)
        {
            target->alive = 0;
            gameState->enemiesAlive--;
        }
    }
    return 1;
}

void handleOnPlayerMove(gameState* gameState)
{
    while(_kbhit())
    {
        int c = _getch();
        if(c == 27) running = 0;
        else if(c == ' ')
        {
            gameState->isAttacking = 1;
            if(handleOnPlayerAttack(gameState))
            {
                onPlayerTurnComplete(gameState);
            }
            gameState->isAttacking = 0;
        }
        else if(c == '1')
        {

        }
        else if(c == 'N')
        {
            gameState->hp /= 2;
            if(gameState->hp < 1) gameState->hp = 1;
            gameState->roomNumber++;
            gameState->skipMessageTimer = 30;
            onRoomStart(gameState);
        }
        else if((c == 'w' || c == 'W') && gameState->playerY > 1)
        {
            if(isTileBlocked(gameState, gameState->playerX, gameState->playerY - 1) == 0) gameState->playerY--;
            gameState->faceDirection = UP;
            onPlayerTurnComplete(gameState);
        }
        else if((c == 's' || c == 'S') && gameState->playerY < roomHeight - 2) {
            if(isTileBlocked(gameState, gameState->playerX, gameState->playerY + 1) == 0) gameState->playerY++;
            gameState->faceDirection = DOWN;
            onPlayerTurnComplete(gameState);

        }
        else if((c == 'a' || c == 'A') && gameState->playerX > 1) {
            if(isTileBlocked(gameState, gameState->playerX - 1, gameState->playerY) == 0) gameState->playerX--;
            gameState->faceDirection = LEFT;
            onPlayerTurnComplete(gameState);

        }
        else if((c == 'd' || c == 'D') && gameState->playerX < roomWidth - 2) {
            if(isTileBlocked(gameState, gameState->playerX + 1, gameState->playerY) == 0) gameState->playerX++;
            gameState->faceDirection = RIGHT;
            onPlayerTurnComplete(gameState);

        }
    }
}

gameState initGame()
{
    initConsole();
    gameState runGameState = {0};
    runGameState.playerX = 6;
    runGameState.playerY = 6;
    runGameState.hp = 100;
    runGameState.maxHp = 100;
    runGameState.roomNumber = 1;
    runGameState.baseDamage = 1;
    runGameState.damage = runGameState.baseDamage;
    return runGameState;
}

void onPlayerLoss(gameState* gameState)
{
    running = 2;
}

int main(void)
{
    running = 1;
    srand((unsigned)time(NULL));
    gameState runGameState = initGame();
    onRoomStart(&runGameState);

    while(running != 0)
    {
        while(running == 1)
        {
            handleOnPlayerMove(&runGameState);
            if(runGameState.hp <= 0)
            {
                onPlayerLoss(&runGameState);
            }
            if(runGameState.enemiesAlive == 0)
            {
                runGameState.roomNumber++;
                onRoomStart(&runGameState);
            }        
            render(&runGameState);
            if(runGameState.skipMessageTimer > 0) runGameState.skipMessageTimer--; // add handling for timers
            if(runGameState.missAnimTimer > 0) runGameState.missAnimTimer--;
            for(int i = 0; i < MAX_ENEMIES; i++)
            {
                if(runGameState.enemies[i].hitFlashTimer > 0) runGameState.enemies[i].hitFlashTimer--;
            }
            Sleep(33);
        }
        if(running == 2)
        {
            //handle redo
            int c = _getch();
            if(c == 'r') running = 1;
            runGameState = initGame();
            onRoomStart(&runGameState);
        }
    }
    printf("\033[?25h\033[?1049l");
    return 0;
}