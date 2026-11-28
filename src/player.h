#ifndef PLAYER_H
#define PLAYER_H

#define INVENTORY_SIZE 5
#define PLAYER_INIT_HP 15
#define PLAYER_INIT_STRENGTH 1
#define PLAYER_INIT_CAPACITY 1

#define PLAYER_HP_UPGRADE_MULT 1.5
#define PLAYER_STRENGTH_UPGRADE_MULT 1.5
#define PLAYER_CAPACITY_UPGRADE_VALUE 1

#include "amulet.h"

typedef struct{
    int level;
    int experience;
    int hpBase;
    int hpBonus;
    int hpCurr;
    int strengthBase;
    int strengthBonus;
    int capacityBase;
    int capacityBonus;

    Amulet inventory[INVENTORY_SIZE];
} Player;

void player_spawn(Player *player);

#endif