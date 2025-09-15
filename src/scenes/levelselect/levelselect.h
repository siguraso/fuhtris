#ifndef LEVELSELECT_H
#define LEVELSELECT_H

#include "../../gfx/vao.h"

#include <glad/glad.h>

#include <GLFW/glfw3.h>

#define LEVEL_LABEL_START_X (57.0f - 128.0f) / 128.0f
#define LEVEL_LABEL_START_Y 0.1f

struct LevelSelectState {
  int currentSelected;
};

int initLevelSelectScene(GLFWwindow *window, struct VAO *backdropVAO);

void levelSelectRenderLoop();
void destroyLevelSelectScene();

#endif
