#ifndef UI_H
#define UI_H

#include "app.h"

SCREEN *ui_create(void);
void ui_destroy(SCREEN *screen);

void ui_render(App *app);
Action ui_get_action(Scene scene);

//попап с сообщением для пользователя
void ui_message(char *message);

#endif