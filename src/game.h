#ifndef GAME_H
#define GAME_H

#define MAX_ROOM_NUMBER 20

#include "player.h"
#include "room.h"

typedef struct{
    Player player;
    Room room;
} Game;

void game_destroy(Game *game);
void game_init(Game *game);

void game_combat(Player *player, Monster **monster); //логика боя

#endif