#ifndef AMULET_H
#define AMULET_H

typedef struct{
    int hpMultPercent;
    int strengthMultPercent;
    int capacityBonus;
} Amulet;

void amulet_gen(Amulet *amulet);

#endif