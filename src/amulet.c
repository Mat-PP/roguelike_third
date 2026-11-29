#include "amulet.h"
#include <stdlib.h>

void amulet_gen(Amulet *amulet){
    amulet->hpMultPercent = rand() % 21;
    amulet->strengthMultPercent = rand() % 51;
    amulet->capacityBonus = (rand() % 100 < 20) ? 1 : 0;
}