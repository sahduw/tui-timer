#ifndef TUI_TIMER_H
#define TUI_TIMER_H

int parseInput(char* str, long *result);
WINDOW* create_win(int h, int w, int y, int x);
int fallback(long m, long s);

#endif
