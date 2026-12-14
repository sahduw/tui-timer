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

	long remaining;
	if(timer->state == TIMER_PAUSED){
		return timer->pause;
	} else{
		remaining = timer->duration - (long)elapsed_sec;
	}

	if(remaining < 0){
		remaining = 0;
	}
	return remaining;
}

void timer_finish(Timer *timer){
	timer->state = TIMER_FINISHED;
}

void timer_update(Timer *timer, long *remaining){
	*remaining = timer_remaining(timer);

	if(*remaining == 0){
		timer_finish(timer);
	}
}

void timer_pause(Timer *timer, long remaining){
	timer->pause = remaining;
	timer->state = TIMER_PAUSED;
}

void timer_resume(Timer *timer){
	timer->duration = timer->pause;
	clock_gettime(CLOCK_MONOTONIC, &timer->start);
	timer->state = TIMER_RUNNING;
}
