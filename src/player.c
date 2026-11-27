#include "player.h"

void player_spawn(Player *player){
    player->level = 1;
    player->experience = 0;
    player->hp_max = PLAYER_INIT_HP;
    player->hp_curr = PLAYER_INIT_HP;
    player->hp_bonus = 0;
    player->strength = PLAYER_INIT_STRENGTH;
    player->strength_bonus = 0;
    player->capacity = PLAYER_INIT_CAPACITY;
    player->capacity_bonus = 0;
}