#ifndef TUI_H
#define TUI_H

#include <ncurses.h>

typedef struct{
	WINDOW* win;
	int height;
	int width;
	int pos_x;
	int pos_y;
} Tui;

typedef enum{
	TUI_SUCCESS,
	TUI_FAILURE
} Tui_Status;

int tui_init(Tui *tui);

void tui_draw(Tui *tui);

void tui_clean(Tui *tui);

#endif
