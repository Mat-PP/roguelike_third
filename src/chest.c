#include "chest.h"

#include <stdlib.h>

void chest_gen(Chest *chest){
    *chest = (Chest){ .storageChosen = NO_STORAGE };

    chest->chestHeel = (rand() % 2) ? 10 : 0;

    int numberOfAmulets = rand() % (CHEST_SIZE + 1);

    Amulet amulet;
    for (int i = 0; i < numberOfAmulets; i++){
        amulet_gen(&amulet);
        if(!amulet_list_add_start_amulet(&chest->chestStorage, amulet))
            break;
    }
}