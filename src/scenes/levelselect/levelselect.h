#ifndef LEVELSELECT_H
#define LEVELSELECT_H

#include "../../gfx/vao.h"
#include <glad/glad.h>
#include <stdbool.h>

// Forward declaration to avoid including GLFW headers in this header file
struct GLFWwindow;

#define LEVEL_LABEL_START_X (57.0f - 128.0f) / 128.0f
#define LEVEL_LABEL_START_Y 0.273f

#define LEVEL_LABEL_SPACING_X 0.125f
#define LEVEL_LABEL_SPACING_Y 0.14f

struct LevelSelectState {
  int currentSelected;
  bool startGame;
};

struct InputState {
  bool upPressed;
  bool downPressed;
  bool leftPressed;
  bool rightPressed;
  bool enterPressed;
  bool xPressed;
};

int initLevelSelectScene(struct GLFWwindow *window);

int levelSelectRenderLoop();
void destroyLevelSelectScene();

#endif
