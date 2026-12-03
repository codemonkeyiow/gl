#include <GL/gl.h>
#include <GL/freeglut.h>
#include <GL/glu.h>
#include <X11/Xlib.h>
#include <X11/extensions/Xrandr.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define WINDOW_TITLE "gl-template"
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define SETTINGS_PATH "settings.json"

enum Scene {
	SCENE_MENU,
	SCENE_SETTINGS,
	SCENE_GAME
};

struct MenuItem {
	const char *label;
	int x;
	int y;
	int width;
	int height;
};

struct Resolution {
	const char *label;
	int width;
	int height;
};

static Scene scene = SCENE_MENU;
static int window_width = WINDOW_WIDTH;
static int window_height = WINDOW_HEIGHT;
static float angle = 0.0f;

static const Resolution resolutions[] = {
	{ "800x600", 800, 600 },
	{ "1024x768", 1024, 768 },
	{ "1920x1080", 1920, 1080 },
};
static const int resolution_count = 3;
static int selected_resolution = 0;

static MenuItem menu_start;
static MenuItem menu_settings;
static MenuItem menu_quit;
static MenuItem settings_resolutions[3];
static MenuItem settings_back;

static void LayoutButtons(MenuItem *items, int count, int button_width, int button_height, int gap) {
	int total_height = count * button_height + (count - 1) * gap;
	int y = (window_height + total_height) / 2 - button_height;
	int x = (window_width - button_width) / 2;

	for (int i = 0; i < count; ++i) {
		items[i].width = button_width;
		items[i].height = button_height;
		items[i].x = x;
		items[i].y = y;
		y -= button_height + gap;
	}
}

static void LayoutMenu(void) {
	MenuItem main_items[3];
	LayoutButtons(main_items, 3, 180, 40, 20);
	menu_start = main_items[0];
	menu_start.label = "Start";
	menu_settings = main_items[1];
	menu_settings.label = "Settings";
	menu_quit = main_items[2];
	menu_quit.label = "Quit";

	MenuItem settings_items[4];
	LayoutButtons(settings_items, 4, 200, 40, 16);
	for (int i = 0; i < resolution_count; ++i) {
		settings_resolutions[i] = settings_items[i];
		settings_resolutions[i].label = resolutions[i].label;
	}
	settings_back = settings_items[3];
	settings_back.label = "Back";
}

static int HitMenuItem(const MenuItem *item, int x, int y) {
	int bottom_up_y = window_height - y;
	return x >= item->x && x <= item->x + item->width
		&& bottom_up_y >= item->y && bottom_up_y <= item->y + item->height;
}

static void CenterOnCurrentMonitor(int width, int height) {
	Display *dpy = XOpenDisplay(NULL);
	if (!dpy) {
		return;
	}

	int win_x = glutGet(GLUT_WINDOW_X);
	int win_y = glutGet(GLUT_WINDOW_Y);
	int win_w = glutGet(GLUT_WINDOW_WIDTH);
	int win_h = glutGet(GLUT_WINDOW_HEIGHT);
	int cx = win_x + win_w / 2;
	int cy = win_y + win_h / 2;

	int mon_x = 0;
	int mon_y = 0;
	int mon_w = DisplayWidth(dpy, DefaultScreen(dpy));
	int mon_h = DisplayHeight(dpy, DefaultScreen(dpy));

	Window root = DefaultRootWindow(dpy);
	XRRScreenResources *res = XRRGetScreenResourcesCurrent(dpy, root);
	if (res) {
		for (int i = 0; i < res->ncrtc; ++i) {
			XRRCrtcInfo *crtc = XRRGetCrtcInfo(dpy, res, res->crtcs[i]);
			if (!crtc) {
				continue;
			}
			if (crtc->mode != None && crtc->noutput > 0
				&& cx >= crtc->x && cx < crtc->x + (int)crtc->width
				&& cy >= crtc->y && cy < crtc->y + (int)crtc->height) {
				mon_x = crtc->x;
				mon_y = crtc->y;
				mon_w = (int)crtc->width;
				mon_h = (int)crtc->height;
				XRRFreeCrtcInfo(crtc);
				break;
			}
			XRRFreeCrtcInfo(crtc);
		}
		XRRFreeScreenResources(res);
	}

	int x = mon_x + (mon_w - width) / 2;
	int y = mon_y + (mon_h - height) / 2;
	if (x < mon_x) {
		x = mon_x;
	}
	if (y < mon_y) {
		y = mon_y;
	}

	glutPositionWindow(x, y);

	/* i3 often ignores client moves; pin floating window explicitly. */
	char cmd[256];
	snprintf(cmd, sizeof(cmd),
		"i3-msg -q '[title=\"%s\"] move absolute position %d %d'",
		WINDOW_TITLE, x, y);
	system(cmd);

	XCloseDisplay(dpy);
}

static int FindResolutionIndex(const char *label) {
	for (int i = 0; i < resolution_count; ++i) {
		if (strcmp(resolutions[i].label, label) == 0) {
			return i;
		}
	}
	return -1;
}

static void SaveSettings(void) {
	FILE *file = fopen(SETTINGS_PATH, "w");
	if (!file) {
		return;
	}
	fprintf(file, "{\n  \"resolution\": \"%s\"\n}\n",
		resolutions[selected_resolution].label);
	fclose(file);
}

static void LoadSettings(void) {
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

	int index = FindResolutionIndex(label);
	if (index >= 0) {
		selected_resolution = index;
		window_width = resolutions[index].width;
		window_height = resolutions[index].height;
	}
}

static void ApplyResolution(int index) {
	int width = resolutions[index].width;
	int height = resolutions[index].height;

	selected_resolution = index;
	glutReshapeWindow(width, height);
	CenterOnCurrentMonitor(width, height);
	SaveSettings();
}

static void SetMenuProjection(void) {
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, window_width, 0, window_height);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

static void SetGameProjection(void) {
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.0, (double)window_width / (double)window_height, 0.1, 100.0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(0.0, 0.0, 3.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

static void DrawBitmapText(int x, int y, const char *text) {
	glRasterPos2i(x, y);
	for (const char *c = text; *c; ++c) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
	}
}

static void DrawMenuItem(const MenuItem *item, int selected) {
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
	DrawBitmapText(text_x, text_y, item->label);
}

static void DrawMainMenu(void) {
	DrawMenuItem(&menu_start, 0);
	DrawMenuItem(&menu_settings, 0);
	DrawMenuItem(&menu_quit, 0);
}

static void DrawSettingsMenu(void) {
	for (int i = 0; i < resolution_count; ++i) {
		DrawMenuItem(&settings_resolutions[i], i == selected_resolution);
	}
	DrawMenuItem(&settings_back, 0);
}

static void DrawMenuScreen(void) {
	glDisable(GL_DEPTH_TEST);
	glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	SetMenuProjection();

	if (scene == SCENE_SETTINGS) {
		DrawSettingsMenu();
	} else {
		DrawMainMenu();
	}
}

static void DrawGame(void) {
	glEnable(GL_DEPTH_TEST);
	glClearColor(1.0f, 0.0f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	SetGameProjection();

	angle += 2.0f;
	glRotatef(angle, 1.0f, 1.0f, 1.0f);
	glColor3f(1.0f, 1.0f, 1.0f);
	glutWireTeapot(0.7f);
}

static void DisplayCallback(void) {
	if (scene == SCENE_GAME) {
		DrawGame();
	} else {
		DrawMenuScreen();
	}
	glutSwapBuffers();
}

static void ReshapeCallback(int width, int height) {
	if (height < 1) {
		height = 1;
	}
	window_width = width;
	window_height = height;
	glViewport(0, 0, width, height);
	LayoutMenu();
}

static void KeyboardCallback(unsigned char key, int x, int y) {
	(void)x;
	(void)y;
	if (key == 27 || key == 'q' || key == 'Q') {
		if (scene == SCENE_GAME || scene == SCENE_SETTINGS) {
			scene = SCENE_MENU;
			glutPostRedisplay();
		} else {
			glutLeaveMainLoop();
		}
	}
}

static void SpecialCallback(int key, int x, int y) {
	(void)key;
	(void)x;
	(void)y;
}

static void MouseCallback(int button, int state, int x, int y) {
	if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
		return;
	}

	if (scene == SCENE_MENU) {
		if (HitMenuItem(&menu_start, x, y)) {
			scene = SCENE_GAME;
			angle = 0.0f;
			glutPostRedisplay();
		} else if (HitMenuItem(&menu_settings, x, y)) {
			scene = SCENE_SETTINGS;
			glutPostRedisplay();
		} else if (HitMenuItem(&menu_quit, x, y)) {
			glutLeaveMainLoop();
		}
	} else if (scene == SCENE_SETTINGS) {
		for (int i = 0; i < resolution_count; ++i) {
			if (HitMenuItem(&settings_resolutions[i], x, y)) {
				ApplyResolution(i);
				glutPostRedisplay();
				return;
			}
		}
		if (HitMenuItem(&settings_back, x, y)) {
			scene = SCENE_MENU;
			glutPostRedisplay();
		}
	}
}

static void MotionCallback(int x, int y) {
	(void)x;
	(void)y;
}

static void IdleCallback(void) {
	glutPostRedisplay();
}

int main(int argc, char *argv[]) {
	LoadSettings();

	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(window_width, window_height);
	glutCreateWindow(WINDOW_TITLE);

	LayoutMenu();

	glutDisplayFunc(DisplayCallback);
	glutReshapeFunc(ReshapeCallback);
	glutKeyboardFunc(KeyboardCallback);
	glutSpecialFunc(SpecialCallback);
	glutMouseFunc(MouseCallback);
	glutMotionFunc(MotionCallback);
	glutIdleFunc(IdleCallback);

	glutMainLoop();

	return 0;
}
