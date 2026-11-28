#include "ui.h"

#include <ncurses.h>
#include <locale.h>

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

    if (game->player.hp_curr == 0){
        mvprintw(4, 1, "Вы пали в бою.");
    }
    if (game->room.room_number == MAX_ROOM_NUMBER
        && game->room.chest == NULL
        && game->room.monster == NULL){
        mvprintw(4, 1, "Вы зачистили подземелье");
    }    

    mvprintw(6, 1, "Уровень %d", game->player.level);
    mvprintw(6, 11, "Опыт %d", game->player.experience);
    mvprintw(7, 1, "Здоровье %d/%d", game->player.hp_curr, game->player.hp_max+game->player.hp_bonus);
    mvprintw(8, 1, "Сила %d", game->player.strength+game->player.strength_bonus);

    if (game->room.chest == NULL && game->room.monster == NULL){
        mvprintw(10, 1, "Дверь");
        if (game->player.hp_curr != 0 && game->room.room_number < MAX_ROOM_NUMBER){
            mvprintw(15, 1, "[C] Открыть и пройти");
        }
    }
    else if (game->room.chest != NULL){
        mvprintw(10, 1, "Сундук");

        if (game->player.hp_curr != 0){
            mvprintw(15, 1, "[C] Открыть сундук");
        }
    }
    else if (game->room.monster != NULL){
        mvprintw(10, 1, "Монстр");
        mvprintw(11, 1, "Уровень %d", game->room.monster->level);
        mvprintw(12, 1, "Здоровье %d", game->room.monster->hp);
        mvprintw(13, 1, "Сила %d", game->room.monster->strength);

        if (game->player.hp_curr != 0){
            mvprintw(15, 1, "[C] Атаковать");
        }
    }

    mvprintw(16, 1, "[X] Выйти");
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
    break;

    case SCENE_GAME:
        if (key == 'x')
            return ACTION_EXIT;
        if (key == 'c'){
            return ACTION_INTERACT;
        }
    break;
    }
}

void ui_message(char *message){
    erase();
    mvprintw(1, 1, message);
    mvprintw(3, 1, "Нажмите на любую клавишу.");
    refresh();
    getch();
}