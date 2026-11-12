#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>
#include <string.h>

#define WIDTH 60
#define HEIGHT 25

int parseInput(char* str, long *result);

WINDOW* create_win(int h, int w, int y, int x);

int main(int argc, char* argv[]){
	if(argc != 2){
		printf("Usage: %s <time_in_minutes>\n", argv[0]);
		return EXIT_FAILURE;
	}

	long minute;
	if(!parseInput(argv[1], &minute)){
		fprintf(stderr, "Failed to convert string.\n");
		return EXIT_FAILURE;
	}

	// ncurses tui
	WINDOW *timerWin;
	
	int ch;
	int starty, startx;

	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	timeout(100);

	getmaxyx(stdscr, starty, startx);
	int y = (starty - HEIGHT) / 2; // timer window y 
	int x = (startx - WIDTH) / 2;  // timer window x
	timerWin = create_win(HEIGHT, WIDTH, y, x);

	int flag = 1;
	while(flag){
		werase(timerWin);
		attron(A_STANDOUT);
		mvprintw(starty-1, 0, "Press 'q' to quit");
		attroff(A_STANDOUT);
		wnoutrefresh(stdscr);

		box(timerWin, 0, 0);
		mvwprintw(timerWin, 0, 4, "Timer");
		mvwprintw(timerWin, HEIGHT/2, (WIDTH-6)/2, "%02ldm:%02lds", minute%60, minute/60);
		wnoutrefresh(timerWin);
		doupdate();

		ch = getch();
		switch(ch){
			case 'q':
				flag = 0;
				break;
			case KEY_RESIZE:
				getmaxyx(stdscr, starty, startx);
				y = (starty - HEIGHT) / 2;
				x = (startx - WIDTH) / 2;

				delwin(timerWin);
				timerWin = create_win(HEIGHT, WIDTH, y, x);
				clear();
				break;
		}

	}

	delwin(timerWin);
	endwin();

	return EXIT_SUCCESS;
}

int parseInput(char* str, long *result){
	errno = 0;
	char* endptr;

	if(str == NULL || *str == '\0'){
		return 0; // empty string
	}

	*result = strtol(str, &endptr, 10);

	if(errno == ERANGE){
		return 0; // overflowed or underflowed
	}
	if(*endptr != '\0'){
		return 0; // non numeric digits parsed
	}

	return 1;
}

WINDOW *create_win(int h, int w, int y, int x)
{
	WINDOW *local_win;
	local_win = newwin(h, w, y, x);
	box(local_win, 0, 0);

	return local_win;
}
