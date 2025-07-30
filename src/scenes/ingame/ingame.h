#ifndef INGAMESCENE_H
#define INGAMESCENE_H

#include <glad/glad.h>

#include "../scene.h"
#include <GLFW/glfw3.h>

int initIngameScene();
void ingameRenderLoop(GLFWwindow *window);
void destroyIngameScene();

#endif // INGAMESCENE_H