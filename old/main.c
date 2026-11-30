#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <ncurses.h>
#include <time.h>
#include <string.h>

#define WIDTH 60
#define HEIGHT 25

int parseInput(char* str, long *result);
WINDOW *create_win(int h, int w, int y, int x);

int main(int argc, char* argv[]){
	if(argc != 2){
		printf("Usage: %s <time_in_minutes>\n", argv[0]);
		return EXIT_FAILURE;
	}

	long totalMinute;
	if(!parseInput(argv[1], &totalMinute)){
		fprintf(stderr, "Failed to convert string.\n");
		return EXIT_FAILURE;
	}
	if(totalMinute <= 0){
		fprintf(stderr, "Enter a number larger than 0.\n");
		return EXIT_FAILURE;
	} else if(totalMinute >= 1000){
		fprintf(stderr, "Enter a number smaller than 1000.\n");
		return EXIT_FAILURE;
	}


	// ncurses tui
	WINDOW* timerWin;
	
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
	if(timerWin == NULL){
		endwin();
		fprintf(stderr, "Terminal is too small. The TUI program is 25x60.\n");
		return EXIT_FAILURE;
	}
	
	long duration = totalMinute * 60;			// duration in seconds
	struct timespec start; // start the timer count when the program starts
	clock_gettime(CLOCK_MONOTONIC, &start);

	int flag = 1;
	int beepOnce = 0;
	while(flag){
		struct timespec now; // get the time for when the actual timer starts
		clock_gettime(CLOCK_MONOTONIC, &now);

		double elapsed = (now.tv_sec - start.tv_sec) +
						 (now.tv_nsec - start.tv_nsec) / 1000000000.0;
		// time elapsed in seconds
		long remaining = duration - (long)elapsed;	// remaining time in seconds
		if(remaining < 0){
			remaining = 0;
		}

		long hours = remaining / 3600;
		long minutes = (remaining % 3600) / 60;
		long seconds = remaining % 60;

		werase(timerWin);
		erase();
		attron(A_STANDOUT);
		char *mesg = "Press 'q' to quit";
		mvprintw(starty-1, (startx-strlen(mesg))/2, "%s", mesg);
		attroff(A_STANDOUT);
		wnoutrefresh(stdscr);

		box(timerWin, 0, 0);
		mvwprintw(timerWin, 0, 4, "Timer");
		if(hours == 0){
			mvwprintw(timerWin, HEIGHT/2, (WIDTH-6)/2,
					  "%02ld:%02ld", minutes, seconds);
		} else{
			mvwprintw(timerWin, HEIGHT/2, (WIDTH-6)/2,
					  "%02ld:%02ld:%02ld",
					 hours, minutes, seconds);
		}

		if(remaining == 0 && !beepOnce){
			beepOnce = 1;
			mvwprintw(timerWin, (HEIGHT+4)/2, (WIDTH-8)/2, "Time's up!");
			beep();
		}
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

WINDOW *create_win(int h, int w, int y, int x){
	WINDOW *local_win;
	local_win = newwin(h, w, y, x);
	if(local_win == NULL){
		fprintf(stderr, "Terminal too small to draw interface.\n");
		endwin();
	}
	box(local_win, 0, 0);

	return local_win;
}
