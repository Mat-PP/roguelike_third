#ifndef CHEST_H
#define CHEST_H

#include "amulet_list.h"

#define CHEST_SIZE 5

typedef enum{
    NO_STORAGE,
    INVENTORY,
    CHEST
} StorageType;

typedef struct{
    AmuletList chestStorage;
    int storageChosenSlot;
    StorageType storageChosen;

    int chestHeel;
} Chest;

void chest_gen(Chest *chest);

#endif