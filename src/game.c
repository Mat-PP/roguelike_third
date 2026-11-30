#include "game.h"

#include <stdlib.h> //NULL rand()
#include <time.h>

void game_destroy(Game *game){
    if (game == NULL)
        return;
    
    amulet_list_clear(&game->player.inventory);

    if (game->room.chest !=NULL){
        amulet_list_clear(&game->room.chest->chestStorage);
        free(game->room.chest);
    }

    free(game->room.monster);

    free(game);
}

void game_init(Game *game){
    player_spawn(&game->player);
    game->room.room_number = 1;
    game->room.chest = NULL;
    game->room.monster = NULL;

    room_gen(&game->room);

    srand(time(NULL));
}

void game_combat(Player *player, Monster **monster_ptr){
    Monster *monster = *monster_ptr;

    monster->hp -= (rand() % 6 + 1) * (player->strengthBase + player->strengthBonus);
    if (monster->hp <= 0){
        player->experience += monster->experience;
        free(monster);
        *monster_ptr = NULL;
        return;
    }

    player->hpCurr -= (rand() % 6 + 1) * monster->strengthBase;
    if (player->hpCurr <= 0){
        player->hpCurr = 0;
    }
}