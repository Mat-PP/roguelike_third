#include "app.h"

#include <stdio.h>

int main(){
    //перенаправление потока вывода ошибок
    if (freopen(".log", "w", stderr) == NULL){
        return -1;
    }

    //чтбы выподилось сразу, без буфера
    setvbuf(stderr, NULL, _IONBF, 0);

    App app;

    if(!app_init(&app)){
        perror("[ERROR] Error during app init");
        return -1;
    }
    fprintf(stderr, "[INFO] App inited\n");

    app_run(&app);
    app_deinit(&app);

    return 0;
}