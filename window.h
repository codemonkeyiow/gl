#ifndef WINDOW_H
#define WINDOW_H

int window_width(void);
int window_height(void);
void window_set_size(int width, int height);
void window_center_on_current_monitor(int width, int height);

#endif
