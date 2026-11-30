#include "room.h"

#include <stdlib.h> //rand()
#include <stdio.h> //perror

void room_gen(Room *room){
    int r = rand() % 4;
    if (r >= 2){
        room->monster = malloc(sizeof *room->monster);
        if (room->monster == NULL){
            perror("[ERROR] Fail in monster allocation");
            return;
        }
        monster_spawn(room->monster, room->room_number);
    }
    else if (r == 1){
        room->chest = malloc(sizeof *room->chest);
        if (room->chest == NULL){
            perror("[ERROR] Fail in chest allocation");
            return;
        }
        chest_gen(room->chest);
    }
}