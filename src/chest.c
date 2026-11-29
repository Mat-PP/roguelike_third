#include "chest.h"

#include <stdlib.h>

void chest_gen(Chest *chest){
    if (rand() % 2)
        chest->chestHeel=10;

    chest->storageChosen = NO_STORAGE;
    chest->storageChosenSlot = -1;
    chest->chestStorage = (AmuletList){0};

    int numberOfAmulets = rand() % (CHEST_SIZE + 1);

    if (numberOfAmulets == 0)
        return;

    chest->chestStorage.count = numberOfAmulets;
    Amulet amulet;
    for (int i = 0; i < numberOfAmulets; i++){
        amulet_gen(&amulet);
        amulet_list_add_start_amulet(&chest->chestStorage, amulet);
    }
}