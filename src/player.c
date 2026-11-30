#include "player.h"

#include <stdlib.h>
#include <math.h>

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

    player->inventory = (AmuletList){0};
}


void player_apply_amulet_effects(Player *player){
    player->hpBonus = 0;
    player->strengthBonus = 0;
    player->capacityBonus = 0;

    AmuletNode *node = player->inventory.head;

    while (node != NULL){
        player->hpBonus += round((float) player->hpBase * node->amulet.hpMultPercent / 100);
        player->strengthBonus += round((float) player->strengthBase * node->amulet.strengthMultPercent / 100);
        if (player->capacityBase + player->capacityBonus + node->amulet.capacityBonus <= INVENTORY_SIZE)
            player->capacityBonus += node->amulet.capacityBonus;
        node = node->next;
    }

    if (player->hpCurr > player->hpBase + player->hpBonus){
        player->hpCurr = player->hpBase + player->hpBonus;
    }
}