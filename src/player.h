#ifndef PLAYER_H
#define PLAYER_H

#define INVENTORY_SIZE 5
#define PLAYER_INIT_HP 15
#define PLAYER_INIT_STRENGTH 1
#define PLAYER_INIT_CAPACITY 1

#include "amulet.h"

typedef struct{
    int level;
    int experience;
    int hp_max;
    int hp_bonus;
    int hp_curr;
    int strength;
    int strength_bonus;
    int capacity;
    int capacity_bonus;

    Amulet inventory[INVENTORY_SIZE];
} Player;

void player_spawn(Player *player);

#endif