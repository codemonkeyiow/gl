#ifndef SETTINGS_H
#define SETTINGS_H

struct Resolution {
	const char *label;
	int width;
	int height;
};

extern const Resolution resolutions[];
extern const int resolution_count;

int settings_selected_resolution(void);
void settings_load(void);
void settings_save(void);
void settings_apply_resolution(int index);

#endif
