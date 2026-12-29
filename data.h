#ifndef DATA_H
#define DATA_H

#define MAX_ENEMIES 49
#define MAX_ACTIVE_PIECES 9
#define MAX_PASSIVES 49

typedef enum enemyType
{
    NORMAL,
    TANK,
    ASSASIN,
} enemyType;

typedef enum directions
{
    UP,
    DOWN,
    LEFT,
    RIGHT,
} directions;

typedef struct normalData
{
    int trySomethingNew;
    int baseStartingHealth;
}normalData;

typedef struct tankData
{
    int lastMovedCounter;
    int baseStartingHealth;
}tankData;

typedef struct assasinData
{
    int disappearanceResolved;
    int baseStartingHealth;
}assasinData;

typedef struct enemy
{
    int id;
    enemyType type;
    int x, y;
    int hp, maxHp;
    int hitFlashTimer;
    int attackTargetX, attackTargetY;
    int alive;
    union data
    {
        normalData normal;
        tankData tank;
        assasinData assasin;
    }data;
}enemy;

typedef struct activePieces
{
    int id;
    char name[24];
    int currentCooldown;
    int cooldownLeft;
}activePieces;

typedef struct passivePieces
{
    int id;
    char name[24];
    int activationId;
}passivePieces;

typedef struct gameState
{
    int playerX, playerY;
    directions faceDirection;
    int hp, maxHp;
    int damage, baseDamage;
    int missAnimTimer;
    int missX, missY;
    int attackX, attackY;
    int roomNumber;
    int givenChoices[3]; // change to var later
    int skipMessageTimer; // change into timers for all messages later, as 2d array or smth
    int enemiesAlive;
    int isAttacking;
    int attackTimer;
    enemy enemies[MAX_ENEMIES];
    activePieces hand[MAX_ACTIVE_PIECES];
    passivePieces backpack[MAX_PASSIVES];
}gameState;

#endif