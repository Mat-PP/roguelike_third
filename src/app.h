#ifndef APP_H
#define APP_H

#include "game.h"
#include "saves.h"

#include <ncurses.h>

typedef enum{
    ACTION_DEFAULT,

    ACTION_NEW_GAME,
    ACTION_CONTINUE_GAME,
    ACTION_ENTER_SAVES_MENU,

    ACTION_SELECT_INVENTORY,
    ACTION_SELECT_CHEST,

    ACTION_SELECT_1,
    ACTION_SELECT_2,
    ACTION_SELECT_3,
    ACTION_SELECT_4,
    ACTION_SELECT_5,

    ACTION_CREATE_SAVE,
    ACTION_LOAD_SAVE,
    ACTION_DELETE_SAVE,

    ACTION_INTERACT,

    ACTION_UPGRADE_HP,
    ACTION_UPGRADE_STRENGTH,
    ACTION_UPGRADE_CAPACITY,

    ACTION_DRINK,

    ACTION_EXIT
} Action;

typedef enum{
    SCENE_MAIN_MENU,
    SCENE_GAME,
    SCENE_GAME_PLAYER_LEVEL_UP,
    SCENE_GAME_CHEST,
    SCENE_SAVES
} Scene;

typedef struct{
    SCREEN *screen;

    bool isRunning;
    Scene scene;

    Game *game;
    Saves *saves;
} App;

bool app_init(App *app);
void app_deinit(App *app);
void app_run(App *app); //основной цикл программы

#endif