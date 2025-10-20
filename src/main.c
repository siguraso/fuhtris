#include <glad/glad.h>

#include "gfx/renderer.h"
#include "globalelements/backdrop.h"
#include "globalelements/text.h"
#include "scenes/ingame/ingame.h"
#include "scenes/levelselect/levelselect.h"
#include "scenes/scorescreen/scorescreen.h"
#include "sfx/sound.h"
#include <GLFW/glfw3.h>
#include <stdio.h>

GLFWwindow *window;

int init();

int quitProgram();

int main() {
  if (init() != 0) {
    return -1;
  }

  while (!glfwWindowShouldClose(window)) {

    /*
    initLevelSelectScene(window);
    int level = levelSelectRenderLoop();
    destroyLevelSelectScene();

    if (glfwWindowShouldClose(window)) {
      break;
    }

    initIngameScene(window, level);
    int score = ingameRenderLoop();
    destroyIngameScene();

    if (glfwWindowShouldClose(window)) {
      break;
    }

    */

    int score = 31000; // for testing

    if (initScoreScreenScene(window, score) == 0) {
      scoreScreenRenderLoop();
      destroyScoreScreenScene();
    }

    if (glfwWindowShouldClose(window)) {
      break;
    }
  }

  return quitProgram();
}

int init() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  window = glfwCreateWindow(960, 768, "fuhtris", NULL, NULL);

  if (!window) {
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    printf("did NOT initialize glad");
    return 1;
  }

  int framebufferWidth, framebufferHeight;
  glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
  glViewport(0, 0, framebufferWidth, framebufferHeight);

  initRenderer();

  // intiate global elements
  loadTextAtlas();
  initAudio();
  loadBackdrop();

  createBackdropVAO();
  selectBackdropSprite(BACKDROP_INGAME);

  return 0;
}

int quitProgram() {
  destroyBackdrop();
  destroyTextAtlas();
  destroyAudio();
  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}
