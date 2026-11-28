#include "monster.h"

void monster_spawn(Monster *monster){
    monster->level = 0;
    monster->hp = 10;
    monster->strengthBase = 1;
    monster->experience = 4;
}