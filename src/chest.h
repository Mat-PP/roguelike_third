#ifndef CHEST_H
#define CHEST_H

#include "amulet.h"

#define CHEST_SIZE 5

typedef struct{
    Amulet chest[CHEST_SIZE];
    int chestHeel;
} Chest;

void chest_gen(Chest *chest);

#endif