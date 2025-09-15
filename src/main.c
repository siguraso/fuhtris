#include <glad/glad.h>

#include "gfx/renderer.h"
#include "globalelements/backdrop.h"
#include "globalelements/text.h"
#include "scenes/ingame/ingame.h"
#include "scenes/levelselect/levelselect.h"
#include "sfx/sound.h"
#include <GLFW/glfw3.h>
#include <stdio.h>

GLFWwindow *window;
struct VAO *backdropVAO;

int init();

int quitProgram();

int main() {
  if (init() != 0) {
    return -1;
  }

  // initIngameScene(window, backdropVAO);
  // ingameRenderLoop();

  initLevelSelectScene(window, backdropVAO);
  levelSelectRenderLoop();

  destroyIngameScene();

  quitProgram();

  return 0;
}

int init() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  window = glfwCreateWindow(1024, 768, "fuhtris", NULL, NULL);

  if (!window) {
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    printf("did NOT initialize glad");
    return -1;
  }

  int framebufferWidth, framebufferHeight;
  glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
  glViewport(0, 0, framebufferWidth, framebufferHeight);

  initRenderer();

  // intiate global elements
  loadTextAtlas();
  initAudio();
  loadBackdrop();

  backdropVAO = createBackdropVAO();
  selectBackdropSprite(BACKDROP_INGAME, backdropVAO);

  return 0;
}

int quitProgram() {
  glfwDestroyWindow(window);
  glfwTerminate();
  destroyBackdrop();
  destroyVAO(backdropVAO);
  destroyTextAtlas();
  destroyAudio();
  return 0;
}