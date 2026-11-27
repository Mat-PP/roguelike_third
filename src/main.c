#include "app.h"

#include <stdio.h>

int main(){
    //будет много аллокаций, так что нужен вывод ошибок

    if (freopen(".log", "w", stderr) == NULL){
        return -1;
    }

    setvbuf(stderr, NULL, _IONBF, 0);

    App app;

    app_init(&app); //error during init?
    fprintf(stderr, "[INFO] App inited\n");
    app_run(&app);
    app_deinit(&app);

    return 0;
}