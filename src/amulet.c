#include "amulet.h"
#include <stdlib.h>

void amulet_gen(Amulet *amulet){
    amulet->hpMultPercent = rand() % 21;
    amulet->strengthMultPercent = rand() % 101;
    amulet->capacityBonus = (rand() % 100 < 10) ? 1 : 0;
}