#include "config.h"
#include "game.h"
#include "menu.h"
#include "settings.h"
#include "window.h"

#include <GL/gl.h>
#include <GL/freeglut.h>

static Scene g_scene = SCENE_MENU;

static void display_callback(void) {
	if (g_scene == SCENE_GAME) {
		game_draw();
	} else {
		menu_draw(g_scene);
	}
	glutSwapBuffers();
}

static void reshape_callback(int width, int height) {
	if (height < 1) {
		height = 1;
	}
	window_set_size(width, height);
	glViewport(0, 0, width, height);
	menu_layout();
}

static void keyboard_callback(unsigned char key, int x, int y) {
	(void)x;
	(void)y;
	if (key == 27 || key == 'q' || key == 'Q') {
		if (g_scene == SCENE_GAME || g_scene == SCENE_SETTINGS) {
			g_scene = SCENE_MENU;
			glutPostRedisplay();
		} else {
			glutLeaveMainLoop();
		}
	}
}

static void special_callback(int key, int x, int y) {
	(void)key;
	(void)x;
	(void)y;
}

static void mouse_callback(int button, int state, int x, int y) {
	if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
		return;
	}

	MenuEvent event = menu_handle_click(g_scene, x, y);
	switch (event.action) {
	case MENU_ACTION_START:
		g_scene = SCENE_GAME;
		game_reset();
		glutPostRedisplay();
		break;
	case MENU_ACTION_SETTINGS:
		g_scene = SCENE_SETTINGS;
		glutPostRedisplay();
		break;
	case MENU_ACTION_QUIT:
		glutLeaveMainLoop();
		break;
	case MENU_ACTION_BACK:
		g_scene = SCENE_MENU;
		glutPostRedisplay();
		break;
	case MENU_ACTION_SELECT_RESOLUTION:
		settings_apply_resolution(event.resolution_index);
		glutPostRedisplay();
		break;
	case MENU_ACTION_NONE:
	default:
		break;
	}
}

static void motion_callback(int x, int y) {
	(void)x;
	(void)y;
}

static void idle_callback(void) {
	glutPostRedisplay();
}

int main(int argc, char *argv[]) {
	settings_load();

	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(window_width(), window_height());
	glutCreateWindow(WINDOW_TITLE);

	menu_layout();

	glutDisplayFunc(display_callback);
	glutReshapeFunc(reshape_callback);
	glutKeyboardFunc(keyboard_callback);
	glutSpecialFunc(special_callback);
	glutMouseFunc(mouse_callback);
	glutMotionFunc(motion_callback);
	glutIdleFunc(idle_callback);

	glutMainLoop();
	return 0;
}
