#include "tui.h"
#include <ncurses.h>
#include <stdio.h>

#define WIDTH 60
#define HEIGHT 25

static WINDOW* create_win(Tui *tui){
	WINDOW* win;
	win = newwin(tui->height, tui->width, tui->pos_y, tui->pos_x);
	if(win == NULL){
		return NULL;
	}

	return win;
}

int tui_init(Tui *tui){
	initscr();
	cbreak();
	keypad(stdscr, TRUE);
	tui->height = HEIGHT;
	tui->width = WIDTH;

	int y, x;
	getmaxyx(stdscr, y, x);

	tui->pos_y = (y - HEIGHT) / 2;
	tui->pos_x = (x - WIDTH) / 2;
	tui->win = create_win(tui);

	if(tui->win == NULL){
		return TUI_FAILURE;
	}

	return TUI_SUCCESS;
}

void tui_draw(Tui *tui){
	box(tui->win, 0, 0);
	mvwprintw(tui->win, 1, 1, "test");

	wnoutrefresh(tui->win);
	wnoutrefresh(stdscr);

	doupdate();
}
