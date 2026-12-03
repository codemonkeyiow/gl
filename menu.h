#ifndef MENU_H
#define MENU_H

#include "config.h"

enum MenuAction {
	MENU_ACTION_NONE,
	MENU_ACTION_START,
	MENU_ACTION_SETTINGS,
	MENU_ACTION_QUIT,
	MENU_ACTION_BACK,
	MENU_ACTION_SELECT_RESOLUTION
};

struct MenuEvent {
	MenuAction action;
	int resolution_index;
};

void menu_layout(void);
void menu_draw(Scene scene);
MenuEvent menu_handle_click(Scene scene, int x, int y);

#endif
