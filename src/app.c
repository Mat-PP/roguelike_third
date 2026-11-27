#include "app.h"
#include "ui.h"

#include <stddef.h> //for NULL
#include <stdio.h> //for perror
#include <stdlib.h> //for free

void app_init(App *app){
    app->isRunning = true;
    app->scene = SCENE_MAIN_MENU;

    app->game = NULL;

    ui_init();
}

void app_deinit(App *app){
    ui_deinit();
    if (app->game != NULL){
        if (app->game->room.monster != NULL){
            free(app->game->room.monster);
        }
        if (app->game->room.chest != NULL){
            free(app->game->room.chest);
        }
        free(app->game);
    }
}

void app_update_scene_main_menu(App* app, Action action){
    switch (action){
    case ACTION_EXIT:
        app->isRunning = false;
    break;
    case ACTION_NEW_GAME:
        if (app->game != NULL){
            free(app->game); //destroy + free
        }

        //заменить на гейм_инит с плэйер инит
        app->game = malloc(sizeof *app->game);

        if (app->game == NULL){
            perror("[ERROR] Game allocation error");
            break;
        }

        game_init(app->game);
        
        app->scene = SCENE_GAME;
    break;

    case ACTION_CONTINUE_GAME:
        if (app->game == NULL){
            ui_message("Нет активной игровой сессии.");
            app->scene = SCENE_MAIN_MENU;
            break;
        }
        app->scene = SCENE_GAME;
    break;
    }
}

void app_update_scene_game(Scene *scene, Game *game, Action action){
    switch (action){
    case ACTION_EXIT:
        *scene = SCENE_MAIN_MENU;
    break;

    case ACTION_INTERACT:
        if  (game->player.hp_curr == 0){
            break;
        }
        if (game->room.monster != NULL){
            game_combat(&game->player, &game->room.monster);
        }
        else if(game->room.chest != NULL){
            game->player.hp_curr += game->room.chest->chestHeel;
            if (game->player.hp_curr >= game->player.hp_max + game->player.hp_bonus){
                game->player.hp_curr = game->player.hp_max + game->player.hp_bonus;
            }
            free(game->room.chest);
            game->room.chest = NULL;
        }
        else if(game->room.chest == NULL && game->room.monster == NULL){
            if (game->room.room_number < MAX_ROOM_NUMBER){
                room_gen(&game->room);
                game->room.room_number += 1;
            }
        }
    break;
    }
}

void app_update(App *app, Action action){
    switch (app->scene){
    case SCENE_MAIN_MENU:
        app_update_scene_main_menu(app, action);
    break;

    case SCENE_GAME:
        app_update_scene_game(&app->scene, app->game, action);
    break;
    }
}

void app_run(App *app){
    while (app->isRunning == true){
        ui_render(app);
        Action action = ui_get_action(app->scene);
        app_update(app, action);
    }
}