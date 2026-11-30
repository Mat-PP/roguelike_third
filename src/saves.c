#include "saves.h"

#include <stdlib.h>
#include <limits.h>
#include <sys/stat.h> //mkdir
#include <stdio.h>

typedef struct{
    FILE *file;
    bool reading;
} SaveStream;

bool transfer_number(SaveStream *stream, int *value){
    if (!stream->reading){
        return fprintf(stream->file, "%d\n", *value) >= 0;
    }

    int number = 0;
    int ch = fgetc(stream->file);

    if (ch < '0' || ch > '9')
        return false;
    
    while(ch >= '0' && ch <= '9'){
        int digit = ch - '0';

        if (number > (INT_MAX - digit) / 10)
            return false;
        
        number = number * 10 + digit;
        ch = fgetc(stream->file);
    }

    if (ch != '\n')
        return false;
    *value = number;
    return true;
}

bool transfer_amulet(SaveStream *stream, Amulet *amulet){
    return
        transfer_number(stream, &amulet->hpMultPercent)
        && transfer_number(stream, &amulet->strengthMultPercent)
        && transfer_number(stream, &amulet->capacityBonus);
}

bool transfer_amulet_list(
    SaveStream *stream,
    AmuletList *list,
    int max_count
){
    int count = list->count;

    if (!transfer_number(stream, &count))
        return false;
    
    if (count < 0 || count > max_count)
        return false;

    if (!stream->reading){
        AmuletNode *node = list->head;

        for (int i = 0; i < count; i++){
            if (node == NULL)
                return false;
            
            if (!transfer_amulet(stream, &node->amulet))
                return false;
            
            node = node -> next;
        }

        return node == NULL;
    }

    if (list->head != NULL || list->count != 0)
        return false;
    
    AmuletNode **tail = &list->head;

    for (int i = 0; i < count; i++){
        Amulet amulet;

        if(!transfer_amulet(stream, &amulet)){
            amulet_list_clear(list);
            return false;
        }

        AmuletNode *node = malloc(sizeof *node);

        if (node == NULL){
            amulet_list_clear(list);
            return false;
        }

        node->amulet = amulet;
        node->next = NULL;

        *tail = node;
        tail = &node->next;

        list->count++;
    }

    return true;
}

bool transfer_game(SaveStream *stream, Game *game){
    Player *player = &game->player;
    Room *room = &game->room;

    int *player_stats[] = {
        &player->level,
        &player->experience,
        &player->hpBase,
        &player->hpBonus,
        &player->hpCurr,
        &player->strengthBase,
        &player->strengthBonus,
        &player->capacityBase,
        &player->capacityBonus
    };

    int count = sizeof player_stats / sizeof player_stats[0];

    for (int i = 0; i < count; i++){
        if (!transfer_number(stream, player_stats[i]))
            return false;
    }

    if (!transfer_amulet_list(stream, &player->inventory, INVENTORY_SIZE)){
        return false;
    }

    if (!transfer_number(stream, &room->room_number))
        return false;
    
    if (room->room_number < 1 || room->room_number > MAX_ROOM_NUMBER)
        return false;
    
    int hasChest = room->chest != NULL;

    if (!transfer_number(stream, &hasChest))
        return false;
    
    if (hasChest != 0 && hasChest != 1)
        return false;
    
    if (hasChest){
        if (stream->reading){
            room->chest = malloc(sizeof *room->chest);

            if (room->chest == NULL)
                return false;
            
            *room->chest = (Chest){0};
        }

        Chest *chest = room->chest;

        if (!transfer_amulet_list(stream, &chest->chestStorage, CHEST_SIZE)){
            return false;
        }

        int storageType = chest->storageChosen;

        if (!transfer_number(stream, &storageType))
            return false;
        
        if (storageType != NO_STORAGE
            && storageType != INVENTORY
            && storageType != CHEST){
                return false;
        }

        if (stream->reading)
            chest->storageChosen = (StorageType) storageType;
        
        if (!transfer_number(stream, &chest->chestHeel))
            return false;
    }

    int hasMonster = room->monster != NULL;
        
    if (!transfer_number(stream, &hasMonster))
        return false;
    
    if(hasMonster != 0 && hasMonster != 1)
        return false;
    
    if (hasMonster){
        if (stream->reading){
            room->monster = malloc(sizeof *room->monster);
            
            if (room->monster == NULL)
                return false;
            
            *room->monster = (Monster){0};
        }

        Monster *monster = room->monster;

        int *monsterStats[] = {
            &monster->level,
            &monster->hp,
            &monster->strengthBase,
            &monster->experience
        };

        int monsterStatsCount = sizeof monsterStats / sizeof monsterStats[0];

        for (int i = 0; i < monsterStatsCount; i++){
            if (!transfer_number(stream, monsterStats[i]))
                return false;
        }
    }

    return true;
}

FILE *open_save_file(int slot, bool reading){
    if (slot < 0 || slot >= SAVES_MAX_COUNT)
        return NULL;

    if (!reading)
        mkdir("saves", 0755);
        //permissions in octal
        //owner group others
        //4 read 2 write 1 access
    
    char path[SAVES_FILENAME_LENGTH];

    snprintf(
        path, sizeof path,
        "saves/slot_%d.sav",
        slot + 1
    );

    return fopen(path, reading ? "r" : "w");
}

bool transfer_save(int slot, Game *game, bool reading){
    SaveStream stream = {
        .file = open_save_file(slot, reading),
        .reading = reading
    };

    if (stream.file == NULL)
        return false;
    
    bool success = transfer_game(&stream, game);

    if (fclose(stream.file) != 0)
        success = false;

    return success;
}

bool save_write(int slot, Game *game){
    if (game == NULL)
        return false;
    
    return transfer_save(slot, game, false);
}

Game *save_read(int slot){
    Game *game = malloc(sizeof *game);

    if (game == NULL)
        return NULL;

    *game = (Game){0};

    if (!transfer_save(slot, game, true)){
        game_destroy(game);
        return NULL;
    }

    return game;
}

bool save_remove(int slot){
    if (slot < 0 || slot >= SAVES_MAX_COUNT)
        return false;

    char path[SAVES_FILENAME_LENGTH];

    snprintf(
        path,
        sizeof path,
        "saves/slot_%d.sav",
        slot + 1
    );

    return remove(path) == 0;
}

Saves *saves_create(){
    Saves *saves = malloc(sizeof *saves);
    if (saves == NULL)
        return NULL;

    *saves = (Saves){ .selected = -1 };
    return saves;
}

void saves_destroy(Saves *saves){
    if (saves == NULL)
        return;
    free(saves);
}

void saves_refresh(Saves *saves){
    if (saves == NULL)
        return;
    
    for (int i = 0; i < SAVES_MAX_COUNT; i++){
        FILE *file = open_save_file(i, true);

        saves->occupied[i] = file != NULL;

        if (file != NULL)
            fclose(file);
    }
}