#ifndef MONSTER_H
#define MONSTER_H

typedef struct{
    int level;
    int hp;
    int strength;
    int experience;
} Monster;

void monster_spawn(Monster *monster);

#endif