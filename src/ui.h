#ifndef UI_H
#define UI_H

#include "app.h"

void ui_init(void);
void ui_deinit(void);

void ui_render(App *app);
Action ui_get_action(Scene scene);

//попап с сообщением для пользователя
void ui_message(char *message);

#endif