#ifndef ROOM_H
#define ROOM_H

#include "monster.h"
#include "chest.h"

typedef struct{
    int room_number;
    Chest *chest;
    Monster *monster;
} Room;

void room_gen(Room *room); //сгенерировать комнатцу

#endif