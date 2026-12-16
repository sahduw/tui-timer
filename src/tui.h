#ifndef TUI_H
#define TUI_H

#include <ncurses.h>

typedef struct{
	int flag;	// 1 for paused, 0 for running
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

typedef enum{
	TUI_QUIT,
	TUI_WIN_RESIZE,
	TUI_PAUSE,
	TUI_NONE
} Tui_Key;

int tui_init(Tui *tui);

int tui_get_key(Tui *tui);

int tui_resize(Tui *tui);

void tui_draw(Tui *tui, long hours, long minutes, long seconds);

void tui_clean(Tui *tui);

#endif
