#include "ui.h"

#include <ncurses.h>
#include <locale.h>
#include <math.h> //for round

void ui_init(void){
    setlocale(LC_ALL, "");
    initscr();
    curs_set(0);
}

void ui_deinit(void){
    endwin();
}

void ui_render_scene_main_menu(void){
    mvprintw(1, 1, "[N] Новая игра");
    mvprintw(2, 1, "[C] Продолжить игру");
    mvprintw(3, 1, "[S] Сохранения");
    mvprintw(4, 1, "[X] Выйти");

    mvprintw(2, 26, ">~-=<ПОДЗЕМЕЛЬЯ>=-~<");
}

void ui_render_scene_game(Game *game){
    mvprintw(1, 1, "Подземелье");
    mvprintw(2, 1, "Комната %d/%d", game->room.room_number, MAX_ROOM_NUMBER);

    if (game->player.hpCurr == 0){
        mvprintw(4, 1, "Вы пали в бою.");
    }
    if (game->room.room_number == MAX_ROOM_NUMBER
        && game->room.chest == NULL
        && game->room.monster == NULL){
        mvprintw(4, 1, "Вы зачистили подземелье.");
    }    

    mvprintw(6, 1, "Уровень %d", game->player.level);
    mvprintw(6, 11, "Опыт %d", game->player.experience);
    mvprintw(7, 1, "Здоровье %d/%d", game->player.hpCurr, game->player.hpBase+game->player.hpBonus);
    mvprintw(8, 1, "Сила %d", game->player.strengthBase+game->player.strengthBonus);
    mvprintw(9, 1, "Грузоподъёмность %d", game->player.capacityBase+game->player.capacityBonus);

    if (game->room.chest == NULL && game->room.monster == NULL){
        mvprintw(11, 1, "Дверь");
        if (game->player.hpCurr != 0 && game->room.room_number < MAX_ROOM_NUMBER){
            mvprintw(16, 1, "[C] Открыть и пройти");
        }
    }
    else if (game->room.chest != NULL){
        mvprintw(11, 1, "Сундук");

        if (game->player.hpCurr != 0){
            mvprintw(16, 1, "[C] Открыть сундук");
        }
    }
    else if (game->room.monster != NULL){
        mvprintw(11, 1, "Монстр");
        mvprintw(12, 1, "Уровень %d", game->room.monster->level);
        mvprintw(13, 1, "Здоровье %d", game->room.monster->hp);
        mvprintw(14, 1, "Сила %d", game->room.monster->strengthBase);

        if (game->player.hpCurr != 0){
            mvprintw(16, 1, "[C] Атаковать");
        }
    }

    mvprintw(17, 1, "[X] Выйти");
}

void ui_render_scene_game_player_level_up(Player *player){
    mvprintw(1, 1, "Новый уровень! Уровень %d -> %d", player->level - 1, player->level);
    mvprintw(3, 1, "Доступно улучшение характеристики. Выберите.");
    mvprintw(5, 1, "[1] Здоровье %d -> %d",
        player->hpBase, (int)round((float)player->hpBase * PLAYER_HP_UPGRADE_MULT));
    mvprintw(6, 1, "[2] Сила %d -> %d",
        player->strengthBase, (int)round((float)player->strengthBase * PLAYER_STRENGTH_UPGRADE_MULT));
    mvprintw(7, 1, "[3] Грузоподъёмность %d -> %d", player->capacityBase, player->capacityBase + PLAYER_CAPACITY_UPGRADE_VALUE);
}

void ui_render_scene_game_chest(Player *player, Chest *chest){
    mvprintw(1, 1, "Сундук");
    if (chest->chestHeel > 0){
        mvprintw(3, 1, "Зелье исцеления [C] Выпить");
    }
    mvprintw(5, 1, "[X] Выйти");
}

void ui_render(App *app){
    erase();
    switch (app->scene){
    case SCENE_MAIN_MENU:
        ui_render_scene_main_menu();
    break;

    case SCENE_GAME:
        ui_render_scene_game(app->game);
    break;

    case SCENE_GAME_PLAYER_LEVEL_UP:
        ui_render_scene_game_player_level_up(&app->game->player);
    break;

    case SCENE_GAME_CHEST:
        ui_render_scene_game_chest(&app->game->player, app->game->room.chest);
    break;
    }
    refresh();
}

Action ui_get_action(Scene scene){
    int key = getch();
    /*
        if (key == '')
            return ;
    */
    switch (scene){
    case SCENE_MAIN_MENU:
        if (key == 'x')
            return ACTION_EXIT;
        if (key == 'n')
            return ACTION_NEW_GAME;
        if (key == 'c')
            return ACTION_CONTINUE_GAME;
        if (key == 's')
            return ACTION_ENTER_SAVES_MENU;
        return ACTION_DEFAULT;
    break;

    case SCENE_GAME:
        if (key == 'x')
            return ACTION_EXIT;
        if (key == 'c'){
            return ACTION_INTERACT;
        }
        return ACTION_DEFAULT;
    break;

    case SCENE_GAME_PLAYER_LEVEL_UP:
        if (key == '1')
            return ACTION_UPGRADE_HP;
        if (key == '2')
            return ACTION_UPGRADE_STRENGTH;
        if (key == '3')
            return ACTION_UPGRADE_CAPACITY;
        return ACTION_DEFAULT;
    break;

    case SCENE_GAME_CHEST:
        if (key == 'x')
            return ACTION_EXIT;
        if (key == 'c'){
            return ACTION_DRINK;
        }
    }
}

void ui_message(char *message){
    erase();
    mvprintw(1, 1, message);
    mvprintw(3, 1, "Нажмите на любую клавишу.");
    refresh();
    getch();
}