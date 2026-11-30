#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "timer.h"
#include "args.h"

int main(int argc, char *argv[]){
	if(argc != 2){
		fprintf(stderr, "Usage: %s [timer_duration_in_minute]\n", argv[0]);
		return EXIT_FAILURE;
	}

	Timer timer;
	long duration;

	ParseStatus status = parse_input(argv[1], &duration);
	if(status != PARSE_SUCCESS){
		fprintf(stderr, "Error: %s\n", status_to_string(status));
		return EXIT_FAILURE;
	}

	init_timer(&timer, duration);
	printf("Timer Duration: %lds\n", timer.duration);
	
	long remaining;
	while(1){
		remaining = timer_remaining(&timer);
		if(remaining == 0){
			timer_finish(&timer);
		}

		long minutes = remaining / 60;
		long seconds = remaining % 60;
		printf("Remaining: %02ld:%02ld\r", minutes, seconds);
		fflush(stdout);
		
		if(timer.state == TIMER_FINISHED){
			break;
		}

		usleep(100000);
	}
	printf("\nTime's up!\a\n");

	return EXIT_SUCCESS;
}
