#ifndef GAME_H
#define GAME_H

#define MAX_ROOM_NUMBER 10

#include "player.h"
#include "room.h"

typedef struct{
    Player player;
    Room room;
} Game;

void game_init(Game *game);
void game_combat(Player *player, Monster **monster);

#endif