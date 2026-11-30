#ifndef SAVES_H
#define SAVES_H

#include "game.h"

#define SAVES_MAX_COUNT 5
#define SAVES_FILENAME_LENGTH 17

typedef struct{
    bool occupied[SAVES_MAX_COUNT];
    int selected;
} Saves;

Saves *saves_create();
void saves_refresh(Saves *saves); //обновить список файлов сохранений
void saves_destroy(Saves *saves);

bool save_write(int slot, Game *game); //сделать сохранение
Game *save_read(int slot); //загрузить сохранение
bool save_remove(int slot); //удалить сохранение

#endif