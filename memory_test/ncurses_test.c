#include <ncurses.h>

int main(void)
{
    SCREEN *screen = newterm(NULL, stdout, stdin);
	if (screen == NULL) {
		return 1;
	}

	endwin();
	delscreen(screen);
	
	return 0;
}
