#include "tui.h"
#include <ncurses.h>
#include <string.h>

#define WIN_WIDTH 60
#define WIN_HEIGHT 25

static WINDOW* create_win(Tui *tui){
	WINDOW* win;
	win = newwin(tui->height, tui->width, tui->pos_y, tui->pos_x);
	if(win == NULL){
		return NULL;
	}
	box(win, 0, 0);

	return win;
}

int tui_get_key(Tui *tui){

	int ch;
	ch = wgetch(tui->win);
	switch(ch){
		case 'q':
			return TUI_QUIT;
		case ' ':
			return TUI_PAUSE;
		case KEY_RESIZE:
			return TUI_WIN_RESIZE;
		default:
			return TUI_NONE;
	}
}

int tui_init(Tui *tui){
	initscr();
	cbreak();
	keypad(stdscr, TRUE);
	noecho();
	timeout(100);

	tui->height = WIN_HEIGHT;
	tui->width = WIN_WIDTH;

	int y, x;
	getmaxyx(stdscr, y, x);

	tui->pos_y = (y - WIN_HEIGHT) / 2;
	tui->pos_x = (x - WIN_WIDTH) / 2;
	tui->win = create_win(tui);
	if(tui->win == NULL){
		endwin();
		return TUI_FAILURE;
	}

	wtimeout(tui->win, 100);
	keypad(tui->win, TRUE);

	return TUI_SUCCESS;
}

void tui_draw(Tui *tui, long minutes, long seconds){
	werase(tui->win);

	char buffer[16];

	box(tui->win, 0, 0);
	int y, x;
	char *quit_msg = "Press 'q' to quit";
	int msg_len = (int)strlen(quit_msg);
	getmaxyx(stdscr, y, x);

	mvwprintw(stdscr, y-1, (x-msg_len)/2, "%s", quit_msg);
	mvwprintw(tui->win, 0, 2, "Timer");
	mvwprintw(tui->win, WIN_HEIGHT/2, WIN_WIDTH/2,
		   "%02ld:%02ld", minutes, seconds);

	wnoutrefresh(stdscr);
	wnoutrefresh(tui->win);

	doupdate();
}

void tui_clean(Tui *tui){
	delwin(tui->win);
	endwin();
}
