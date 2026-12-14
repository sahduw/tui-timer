// timer.c:
// 1. calculate remaining time
// 2. handle pauses

#ifndef TIMER_H
#define TIMER_H

#include <time.h>

typedef enum{
	TIMER_FINISHED,
	TIMER_RUNNING,
	TIMER_PAUSED
} TimerState;

typedef struct{
	long duration;		   // duration in seconds
	long pause;
	TimerState state;
	struct timespec start; // for clock_gettime function
} Timer;

void init_timer(Timer *timer, long minutes);

long timer_remaining(const Timer *timer);

void timer_finish(Timer *timer);

void timer_update(Timer *timer, long *remaining);

void timer_pause(Timer *timer, long remaining);

void timer_resume(Timer *timer);

#endif
