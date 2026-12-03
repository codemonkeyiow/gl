#include "menu.h"

#include "settings.h"
#include "window.h"

#include <GL/gl.h>
#include <GL/freeglut.h>
#include <GL/glu.h>

struct MenuItem {
	const char *label;
	int x;
	int y;
	int width;
	int height;
};

static MenuItem menu_start;
static MenuItem menu_settings;
static MenuItem menu_quit;
static MenuItem settings_resolutions[3];
static MenuItem settings_back;

static void layout_buttons(MenuItem *items, int count, int button_width, int button_height, int gap) {
	int total_height = count * button_height + (count - 1) * gap;
	int y = (window_height() + total_height) / 2 - button_height;
	int x = (window_width() - button_width) / 2;

	for (int i = 0; i < count; ++i) {
		items[i].width = button_width;
		items[i].height = button_height;
		items[i].x = x;
		items[i].y = y;
		y -= button_height + gap;
	}
}

static int hit_menu_item(const MenuItem *item, int x, int y) {
	int bottom_up_y = window_height() - y;
	return x >= item->x && x <= item->x + item->width
		&& bottom_up_y >= item->y && bottom_up_y <= item->y + item->height;
}

static void set_menu_projection(void) {
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, window_width(), 0, window_height());
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

static void draw_bitmap_text(int x, int y, const char *text) {
	glRasterPos2i(x, y);
	for (const char *c = text; *c; ++c) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
	}
}

static void draw_menu_item(const MenuItem *item, int selected) {
	if (selected) {
		glColor3f(0.35f, 0.45f, 0.70f);
	} else {
		glColor3f(0.25f, 0.28f, 0.40f);
	}
	glBegin(GL_QUADS);
	glVertex2i(item->x, item->y);
	glVertex2i(item->x + item->width, item->y);
	glVertex2i(item->x + item->width, item->y + item->height);
	glVertex2i(item->x, item->y + item->height);
	glEnd();

	glColor3f(0.85f, 0.88f, 1.0f);
	glBegin(GL_LINE_LOOP);
	glVertex2i(item->x, item->y);
	glVertex2i(item->x + item->width, item->y);
	glVertex2i(item->x + item->width, item->y + item->height);
	glVertex2i(item->x, item->y + item->height);
	glEnd();

	int text_width = glutBitmapLength(GLUT_BITMAP_HELVETICA_18,
		(const unsigned char *)item->label);
	int text_x = item->x + (item->width - text_width) / 2;
	int text_y = item->y + (item->height - 18) / 2 + 4;
	glColor3f(1.0f, 1.0f, 1.0f);
	draw_bitmap_text(text_x, text_y, item->label);
}

void menu_layout(void) {
	MenuItem main_items[3];
	layout_buttons(main_items, 3, 180, 40, 20);
	menu_start = main_items[0];
	menu_start.label = "Start";
	menu_settings = main_items[1];
	menu_settings.label = "Settings";
	menu_quit = main_items[2];
	menu_quit.label = "Quit";

	MenuItem settings_items[4];
	layout_buttons(settings_items, 4, 200, 40, 16);
	for (int i = 0; i < resolution_count; ++i) {
		settings_resolutions[i] = settings_items[i];
		settings_resolutions[i].label = resolutions[i].label;
	}
	settings_back = settings_items[3];
	settings_back.label = "Back";
}

static void draw_main_menu(void) {
	draw_menu_item(&menu_start, 0);
	draw_menu_item(&menu_settings, 0);
	draw_menu_item(&menu_quit, 0);
}

static void draw_settings_menu(void) {
	int selected = settings_selected_resolution();
	for (int i = 0; i < resolution_count; ++i) {
		draw_menu_item(&settings_resolutions[i], i == selected);
	}
	draw_menu_item(&settings_back, 0);
}

void menu_draw(Scene scene) {
	glDisable(GL_DEPTH_TEST);
	glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	set_menu_projection();

	if (scene == SCENE_SETTINGS) {
		draw_settings_menu();
	} else {
		draw_main_menu();
	}
}

MenuEvent menu_handle_click(Scene scene, int x, int y) {
	MenuEvent event = { MENU_ACTION_NONE, -1 };

	if (scene == SCENE_MENU) {
		if (hit_menu_item(&menu_start, x, y)) {
			event.action = MENU_ACTION_START;
		} else if (hit_menu_item(&menu_settings, x, y)) {
			event.action = MENU_ACTION_SETTINGS;
		} else if (hit_menu_item(&menu_quit, x, y)) {
			event.action = MENU_ACTION_QUIT;
		}
	} else if (scene == SCENE_SETTINGS) {
		for (int i = 0; i < resolution_count; ++i) {
			if (hit_menu_item(&settings_resolutions[i], x, y)) {
				event.action = MENU_ACTION_SELECT_RESOLUTION;
				event.resolution_index = i;
				return event;
			}
		}
		if (hit_menu_item(&settings_back, x, y)) {
			event.action = MENU_ACTION_BACK;
		}
	}

	return event;
}
