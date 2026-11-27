#include "room.h"

#include <stdlib.h> //rand()
#include <time.h> //time(NULL);
#include <stdio.h> //perror

void room_gen(Room *room){
    srand(time(NULL));
    int r = rand() % 3;
    if (r == 2){
        room->monster = malloc(sizeof *room->monster);
        if (room->monster == NULL){
            perror("[ERROR] Fail in monster allocation");
        }
        monster_spawn(room->monster);
    }
    else if (r == 1){
        room->chest = malloc(sizeof *room->chest);
        chest_gen(room->chest);
    }
}