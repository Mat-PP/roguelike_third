#include "monster.h"

void monster_spawn(Monster *monster){
    monster->level = 1;
    monster->hp = 10;
    monster->strength = 1;
    monster->experience = 4;
}