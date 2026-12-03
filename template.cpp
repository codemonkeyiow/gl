#include <GL/gl.h>
#include <GL/freeglut.h>
#include <GL/glu.h>

#define WINDOW_TITLE "gl-template"
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

enum Scene {
	SCENE_MENU,
	SCENE_GAME
};

static Scene scene = SCENE_MENU;
static int window_width = WINDOW_WIDTH;
static int window_height = WINDOW_HEIGHT;
static float angle = 0.0f;

struct MenuItem {
	const char *label;
	int x;
	int y;
	int width;
	int height;
};

static MenuItem menu_start;
static MenuItem menu_quit;

static void LayoutMenu(void) {
	const int button_width = 160;
	const int button_height = 40;
	const int gap = 24;

	menu_start.label = "Start";
	menu_start.width = button_width;
	menu_start.height = button_height;
	menu_start.x = (window_width - button_width) / 2;
	menu_start.y = window_height / 2 + gap / 2;

	menu_quit.label = "Quit";
	menu_quit.width = button_width;
	menu_quit.height = button_height;
	menu_quit.x = (window_width - button_width) / 2;
	menu_quit.y = window_height / 2 - gap / 2 - button_height;
}

static int HitMenuItem(const MenuItem *item, int x, int y) {
	/* GLUT mouse y is top-down; OpenGL y is bottom-up. */
	int bottom_up_y = window_height - y;
	return x >= item->x && x <= item->x + item->width
		&& bottom_up_y >= item->y && bottom_up_y <= item->y + item->height;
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

static void DrawMenuItem(const MenuItem *item) {
	glColor3f(0.25f, 0.28f, 0.40f);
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

static void DrawMenu(void) {
	glDisable(GL_DEPTH_TEST);
	glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	SetMenuProjection();

	DrawMenuItem(&menu_start);
	DrawMenuItem(&menu_quit);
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
	if (scene == SCENE_MENU) {
		DrawMenu();
	} else {
		DrawGame();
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
		if (scene == SCENE_GAME) {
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
	if (scene != SCENE_MENU || button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
		return;
	}

	if (HitMenuItem(&menu_start, x, y)) {
		scene = SCENE_GAME;
		angle = 0.0f;
		glutPostRedisplay();
	} else if (HitMenuItem(&menu_quit, x, y)) {
		glutLeaveMainLoop();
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
	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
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
