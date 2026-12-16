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

static void toggle_flag(Tui *tui){
	tui->flag = !tui->flag;
}

int tui_get_key(Tui *tui){
	int ch;
	if(tui->win == NULL) ch = getch();
	else				 ch = wgetch(tui->win);
	switch(ch){
		case 'q':
			return TUI_QUIT;
		case ' ':
			toggle_flag(tui);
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

	if(tui->win != NULL){
		delwin(tui->win);
	}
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
	tui->flag = 0;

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

void tui_draw(Tui *tui, long hours, long minutes, long seconds){
	if(tui->win == NULL){
		mvwprintw(stdscr, 0, 0, "Screen too small. Resize the terminal window.");
		wrefresh(stdscr);
		
		return;
	}

	erase();
	werase(tui->win);

	char *hint_msg = "[space] pause/resume	[q] quit";
	int msg_len = (int)strlen(hint_msg);

	// cast timer display into str to get length
	char buffer[32];
	if(hours >= 1)
		snprintf(buffer, sizeof(buffer), "%02ld:%02ld:%02ld", hours, minutes, seconds);
	else
		snprintf(buffer, sizeof(buffer), "%02ld:%02ld", minutes, seconds);
	int display_len = (int)strlen(buffer);

	box(tui->win, 0, 0);
	int y, x;
	getmaxyx(stdscr, y, x);

	// if flag is 1 (paused)
	if(tui->flag >= 1){
		mvwprintw(tui->win, 0, 2, "| Timer (Paused) |");
	} else{
		mvwprintw(tui->win, 0, 2, "| Timer |");
	}
	mvwprintw(stdscr, y-1, (x-msg_len)/2, "%s", hint_msg);
	mvwprintw(tui->win, tui->height/2, (tui->width-display_len)/2,
		   "%s", buffer);

	wnoutrefresh(stdscr);
	wnoutrefresh(tui->win);

	doupdate();
}

void tui_clean(Tui *tui){
	if(tui->win != NULL){
		delwin(tui->win);
	}
	endwin();
}
