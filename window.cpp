#include "window.h"

#include "config.h"

#include <GL/freeglut.h>
#include <X11/Xlib.h>
#include <X11/extensions/Xrandr.h>

#include <cstdio>
#include <cstdlib>

static int g_width = WINDOW_WIDTH;
static int g_height = WINDOW_HEIGHT;

int window_width(void) {
	return g_width;
}

int window_height(void) {
	return g_height;
}

void window_set_size(int width, int height) {
	g_width = width;
	g_height = height;
}

void window_center_on_current_monitor(int width, int height) {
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

	char cmd[256];
	snprintf(cmd, sizeof(cmd),
		"i3-msg -q '[title=\"%s\"] move absolute position %d %d'",
		WINDOW_TITLE, x, y);
	system(cmd);

	XCloseDisplay(dpy);
}
