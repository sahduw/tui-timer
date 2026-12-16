#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "timer.h"
#include "args.h"
#include "tui.h"

int main(int argc, char *argv[]){
	if(argc != 2){
		fprintf(stderr, "Usage: %s [timer_duration_in_minute]\n", argv[0]);
		return EXIT_FAILURE;
	}

	Timer timer;
	long duration, remaining;
	ParseStatus status = parse_input(argv[1], &duration);
	if(status != PARSE_SUCCESS){
		fprintf(stderr, "Error: %s\n", status_to_string(status));
		return EXIT_FAILURE;
	}

	init_timer(&timer, duration);

	Tui tui;
	if((tui_init(&tui)) == TUI_FAILURE){
		fprintf(stderr, "Screen is too small for window creation.\n");

		// no pause for fallback cuz idk how to make :)
		printf("Fall-back mode enabled.\n");
		while(timer.state == TIMER_RUNNING){
			timer_update(&timer, &remaining);
			long hours = remaining / 3600;
			long minutes = (remaining % 3600) / 60;
			long seconds = remaining % 60;

			printf("Remaining: %02ld:%02ld:%02ld\r", hours, minutes, seconds);
			fflush(stdout);

			usleep(100000);
		}
		printf("\nTime's up!\a\n");

		return EXIT_SUCCESS;
	}

	while(timer.state != TIMER_FINISHED){
		int key;

		timer_update(&timer, &remaining);
		long hours = remaining / 3600;
		long minutes = (remaining % 3600) / 60;
		long seconds = remaining % 60;

		tui_draw(&tui, hours, minutes, seconds);

		key = tui_get_key(&tui);
		switch(key){
			case TUI_QUIT:
				timer_finish(&timer);
				break;
			case TUI_PAUSE:
				if(timer.state == TIMER_RUNNING){
					timer_pause(&timer, remaining);
				} else{
					timer_resume(&timer);
				}
				break;
			case TUI_WIN_RESIZE:
				tui_resize(&tui);
				break;
			case TUI_NONE:
				continue;
		}
	}
	tui_clean(&tui);
	if(remaining == 0){
		printf("Time's up!\a\n");
	}

	return EXIT_SUCCESS;
}
