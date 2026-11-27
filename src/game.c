#include "game.h"

#include <stdlib.h> //NULL rand()

void game_init(Game *game){
    player_spawn(&game->player);
    game->room.room_number = 1;
    game->room.chest = NULL;
    game->room.monster = NULL;

    room_gen(&game->room);
}

void game_combat(Player *player, Monster **monster_ptr){
    Monster *monster = *monster_ptr;

    monster->hp -= (rand() % 6 + 1) * (player->strength + player->strength_bonus);
    if (monster->hp <= 0){
        player->experience += monster->experience;
        free(monster);
        *monster_ptr = NULL;
        return;
    }

    player->hp_curr -= (rand() % 6 + 1) * monster->strength;
    if (player->hp_curr <= 0){
        player->hp_curr = 0;
    }
}