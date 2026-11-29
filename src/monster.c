#include "monster.h"

#include <math.h>

void monster_spawn(Monster *monster, int room_number){
    monster->level = room_number / 10;
    if (monster->level < 0) monster->level = 0;
    monster->hp = 10 * pow(2, monster->level);
    monster->strengthBase = 1 * pow(2, monster->level);
    monster->experience = 4 * pow(2, monster->level);
}