#ifndef INGAMESCENE_H
#define INGAMESCENE_H

#include <glad/glad.h>

#include "../scene.h"
#include <GLFW/glfw3.h>

#define ENTRY_DELAY_DURATION (10.0f / 60.0f)
#define DAS_BETWEEN (6.0f / 60.0f)
#define DAS_DELAY (16.0f / 60.0f)
#define SOFT_DROP_DELAY (2.0f / 60.0f)
#define LINE_CLEAR_ANIMATION_TIME_STEP (3.0f / 60.0f)
#define GAME_OVER_ANIMATION_TIME_STEP (4.0f / 60.0f)

int initIngameScene(GLFWwindow *window);
void ingameRenderLoop();
void destroyIngameScene();

#endif // INGAMESCENE_H