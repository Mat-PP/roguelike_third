#include "player.h"

void player_spawn(Player *player){
    player->level = 0;
    player->experience = 0;
    player->hpBase = PLAYER_INIT_HP;
    player->hpCurr = PLAYER_INIT_HP;
    player->hpBonus = 0;
    player->strengthBase = PLAYER_INIT_STRENGTH;
    player->strengthBonus = 0;
    player->capacityBase = PLAYER_INIT_CAPACITY;
    player->capacityBonus = 0;
}