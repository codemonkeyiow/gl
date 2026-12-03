#include "game.h"

#include "window.h"

#include <GL/gl.h>
#include <GL/freeglut.h>
#include <GL/glu.h>

static float g_angle = 0.0f;

static void set_game_projection(void) {
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.0,
		(double)window_width() / (double)window_height(),
		0.1, 100.0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(0.0, 0.0, 3.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

void game_reset(void) {
	g_angle = 0.0f;
}

void game_draw(void) {
	glEnable(GL_DEPTH_TEST);
	glClearColor(1.0f, 0.0f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	set_game_projection();

	g_angle += 2.0f;
	glRotatef(g_angle, 1.0f, 1.0f, 1.0f);
	glColor3f(1.0f, 1.0f, 1.0f);
	glutWireTeapot(0.7f);
}
