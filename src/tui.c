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

	keypad(win, TRUE);
	wtimeout(win, 100);

	return win;
}

static void calc_center(Tui *tui){
	int y, x;
	getmaxyx(stdscr, y, x);
	tui->pos_y = (y - WIN_HEIGHT) / 2;
	tui->pos_x = (x - WIN_WIDTH) / 2;
}

int tui_get_key(Tui *tui){
	int ch;
	if(tui->win == NULL) ch = getch();
	else				 ch = wgetch(tui->win);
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

int tui_resize(Tui *tui){
	clear();
	calc_center(tui);

	delwin(tui->win);
	tui->win = create_win(tui);

	if(tui->win == NULL){
		return TUI_FAILURE;
	}

	return TUI_SUCCESS;
}

int tui_init(Tui *tui){
	initscr();
	cbreak();
	keypad(stdscr, TRUE);
	noecho();
	timeout(100);

	tui->height = WIN_HEIGHT;
	tui->width = WIN_WIDTH;

	calc_center(tui);

	tui->win = create_win(tui);
	if(tui->win == NULL){
		endwin();
		return TUI_FAILURE;
	}

	return TUI_SUCCESS;
}

void tui_draw(Tui *tui, long minutes, long seconds){
	if(tui->win == NULL){
		mvwprintw(stdscr, 0, 0, "Screen too small. Resize the terminal window.");
		wrefresh(stdscr);
		
		return;
	}

	erase();
	werase(tui->win);

	char buffer[16];
	snprintf(buffer, sizeof(buffer), "%02ld:%02ld", minutes, seconds);
	int display_len = (int)strlen(buffer);

	box(tui->win, 0, 0);
	int y, x;
	char *hint_msg = "Press 'q' to quit, 'space' to pause.";
	int msg_len = (int)strlen(hint_msg);
	getmaxyx(stdscr, y, x);

	mvwprintw(stdscr, y-1, (x-msg_len)/2, "%s", hint_msg);
	mvwprintw(tui->win, 0, 2, "Timer");
	mvwprintw(tui->win, tui->height/2, (tui->width-display_len)/2,
		   "%s", buffer);

	wnoutrefresh(stdscr);
	wnoutrefresh(tui->win);

	doupdate();
}

void tui_clean(Tui *tui){
	delwin(tui->win);
	endwin();
}
