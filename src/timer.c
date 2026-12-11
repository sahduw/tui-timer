#include "timer.h"
#include <time.h>

void init_timer(Timer *timer, long minutes){
	timer->duration = minutes * 60;
	clock_gettime(CLOCK_MONOTONIC, &timer->start);
	timer->state = TIMER_RUNNING;
}

long timer_remaining(const Timer *timer){
	struct timespec now;
	clock_gettime(CLOCK_MONOTONIC, &now);

	time_t elapsed_sec = now.tv_sec - timer->start.tv_sec;
	long elapsed_nsec = now.tv_nsec - timer->start.tv_nsec;

	if(elapsed_nsec < 0){
		elapsed_sec--;
	}

	long remaining = timer->duration - (long)elapsed_sec;

	if(remaining < 0){
		remaining = 0;
	}
	return remaining;
}

static void timer_finish(Timer *timer){
	timer->state = TIMER_FINISHED;
}

void timer_update(Timer *timer, long *remaining){
	*remaining = timer_remaining(timer);

	if(*remaining == 0){
		timer_finish(timer);
	}
}
