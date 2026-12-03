#include "settings.h"

#include "config.h"
#include "window.h"

#include <GL/freeglut.h>

#include <cstdio>
#include <cstring>

const Resolution resolutions[] = {
	{ "800x600", 800, 600 },
	{ "1024x768", 1024, 768 },
	{ "1920x1080", 1920, 1080 },
};

const int resolution_count = 3;

static int g_selected = 0;

static int find_resolution_index(const char *label) {
	for (int i = 0; i < resolution_count; ++i) {
		if (strcmp(resolutions[i].label, label) == 0) {
			return i;
		}
	}
	return -1;
}

int settings_selected_resolution(void) {
	return g_selected;
}

void settings_save(void) {
	FILE *file = fopen(SETTINGS_PATH, "w");
	if (!file) {
		return;
	}
	fprintf(file, "{\n  \"resolution\": \"%s\"\n}\n",
		resolutions[g_selected].label);
	fclose(file);
}

void settings_load(void) {
	FILE *file = fopen(SETTINGS_PATH, "r");
	if (!file) {
		return;
	}

	char buffer[256];
	size_t n = fread(buffer, 1, sizeof(buffer) - 1, file);
	fclose(file);
	buffer[n] = '\0';

	const char *key = strstr(buffer, "\"resolution\"");
	if (!key) {
		return;
	}
	const char *colon = strchr(key, ':');
	if (!colon) {
		return;
	}
	const char *start = strchr(colon, '"');
	if (!start) {
		return;
	}
	++start;
	const char *end = strchr(start, '"');
	if (!end || end <= start || (size_t)(end - start) >= 64) {
		return;
	}

	char label[64];
	memcpy(label, start, (size_t)(end - start));
	label[end - start] = '\0';

	int index = find_resolution_index(label);
	if (index >= 0) {
		g_selected = index;
		window_set_size(resolutions[index].width, resolutions[index].height);
	}
}

void settings_apply_resolution(int index) {
	if (index < 0 || index >= resolution_count) {
		return;
	}

	int width = resolutions[index].width;
	int height = resolutions[index].height;

	g_selected = index;
	glutReshapeWindow(width, height);
	window_center_on_current_monitor(width, height);
	settings_save();
}
