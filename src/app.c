#include "app.h"
#include "ui.h"

#include <stddef.h> //for NULL
#include <stdio.h> //for perror
#include <stdlib.h> //for free
#include <math.h> //for round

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

    case ACTION_DEFAULT:
    break;
    }
}

void app_update_scene_game(Scene *scene, Game *game, Action action){
    switch (action){
    case ACTION_EXIT:
        *scene = SCENE_MAIN_MENU;
    break;

    case ACTION_INTERACT:
        if  (game->player.hpCurr == 0){
            break;
        }
        if (game->room.monster != NULL){
            game_combat(&game->player, &game->room.monster);
            //ui_message("Вы ударили монстра. Монстр ударил вас.");
            if (game->player.experience >= (game->player.level + 1) * 10){
                //формула опыта для нового уровня: 10 оп для 1, 20 оп для 2
                game->player.level += 1;
                game->player.experience = 0;
                *scene = SCENE_GAME_PLAYER_LEVEL_UP;
            }
            if (game->room.monster == NULL
                && game->room.chest == NULL
                && rand() % 2){
                game->room.chest = malloc(sizeof (Chest));
                chest_gen(game->room.chest);
            }
        }
        else if(game->room.chest != NULL){
            *scene = SCENE_GAME_CHEST;
        }
        else if(game->room.chest == NULL && game->room.monster == NULL){
            if (game->room.room_number < MAX_ROOM_NUMBER){
                room_gen(&game->room);
                game->room.room_number += 1;
            }
        }
    break;

    case ACTION_DEFAULT:
    break;
    }
}

void app_update_scene_game_player_level_up(Scene *scene, Player *player, Action action){
    switch (action){
    case ACTION_UPGRADE_HP:
        player->hpBase = (int)round((float)player->hpBase * PLAYER_HP_UPGRADE_MULT);
    break;
    case ACTION_UPGRADE_STRENGTH:
        player->strengthBase = (int)round((float)player->strengthBase * PLAYER_STRENGTH_UPGRADE_MULT);
    break;
    case ACTION_UPGRADE_CAPACITY:
        player->capacityBase += PLAYER_CAPACITY_UPGRADE_VALUE;
    break;

    case ACTION_DEFAULT:
        return;
    break;
    }
    player_apply_amulet_effects(player);
    *scene = SCENE_GAME;
}

void app_update_scene_game_chest(Scene *scene, Player *player, Chest **chest_ptr, Action action){
    Chest *chest = *chest_ptr;

    switch (action){
    case ACTION_EXIT:
        if (chest->storageChosen != NO_STORAGE){
            chest->storageChosen = NO_STORAGE;
            chest->storageChosenSlot = -1;
            break;
        }
        amulet_list_clear(&chest->chestStorage);
        free(*chest_ptr);
        *chest_ptr = NULL;
        *scene = SCENE_GAME;
    break;

    case ACTION_DRINK:
        if (chest->chestHeel > 0 ){
            player->hpCurr += chest->chestHeel;
            chest->chestHeel = 0;
            if (player->hpCurr >= player->hpBase + player->hpBonus){
                player->hpCurr = player->hpBase + player->hpBonus;
            }
        }
    break;

    case ACTION_SELECT_INVENTORY:
        if (player->inventory.count > 0)
            chest->storageChosen = INVENTORY;
    break;
    case ACTION_SELECT_CHEST:
        if (chest->chestStorage.count > 0)
            chest->storageChosen = CHEST;
    break;

    case ACTION_SELECT_1:
    case ACTION_SELECT_2:
    case ACTION_SELECT_3:
    case ACTION_SELECT_4:
    case ACTION_SELECT_5:
        int index = action - ACTION_SELECT_1;
        if (chest->storageChosen == INVENTORY){
            if (index + 1 < player->inventory.count)
                chest->storageChosenSlot = index;
        }
        else if (chest->storageChosen == CHEST){
            if (index + 1 <= chest->chestStorage.count)
                chest->storageChosenSlot = index;
        }
    break;

    case ACTION_DEFAULT:
        return;
    }

    if (chest->storageChosenSlot == -1){
        return;
    }
    if (chest->storageChosen == INVENTORY){
        amulet_list_remove_node_with_index(&player->inventory, chest->storageChosenSlot);
    }
    else if (chest->storageChosen == CHEST){
        if (player->inventory.count + 1 > INVENTORY_SIZE
            || player->inventory.count + 1 > player->capacityBase + player->capacityBonus){
            ui_message("Достигнуты пределы инветаря.");
            return;
        }
        Amulet amulet = *amulet_list_find_amulet_with_index(&chest->chestStorage, chest->storageChosenSlot);
        amulet_list_add_start_amulet(&player->inventory, amulet);
        amulet_list_remove_node_with_index(&chest->chestStorage, chest->storageChosenSlot);
    }
    player_apply_amulet_effects(player);
    chest->storageChosen = NO_STORAGE;
    chest->storageChosenSlot = -1;
}

void app_update(App *app, Action action){
    switch (app->scene){
    case SCENE_MAIN_MENU:
        app_update_scene_main_menu(app, action);
    break;

    case SCENE_GAME:
        app_update_scene_game(&app->scene, app->game, action);
    break;

    case SCENE_GAME_PLAYER_LEVEL_UP:
        app_update_scene_game_player_level_up(&app->scene, &app->game->player, action);
    break;

    case SCENE_GAME_CHEST:
        app_update_scene_game_chest(&app->scene, &app->game->player, &app->game->room.chest, action);
    }
}

void app_run(App *app){
    while (app->isRunning == true){
        ui_render(app);
        Action action = ui_get_action(app->scene);
        app_update(app, action);
    }
}