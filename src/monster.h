#ifndef MONSTER_H
#define MONSTER_H

typedef struct{
    int level;
    int hp;
    int strengthBase;
    int experience;
} Monster;

void monster_spawn(Monster *monster);

#endif