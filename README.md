# gl-template

OpenGL/GLUT app with a main menu, settings, and a teapot scene.

```bash
make
make run
```

## Layout

| File | Role |
|------|------|
| `main.cpp` | GLUT entry point and input routing |
| `menu.cpp` | Main/settings menus |
| `game.cpp` | Teapot scene |
| `settings.cpp` | Resolution list and `settings.json` |
| `window.cpp` | Window size and multi-monitor centering |
| `config.h` | Shared constants and scene enum |
