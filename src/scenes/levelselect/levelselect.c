#include "levelselect.h"
#include "../../gfx/renderer.h"
#include "../../globalelements/backdrop.h"
#include "../../globalelements/text.h"
#include "../scene.h"

struct LevelSelectState *state;

GLFWwindow *ingameWindow;

struct Scene *scene;

int initLevelSelectScene(GLFWwindow *window, struct VAO *backdropVAO) {
  scene = createScene(5, 0);
  state = malloc(sizeof(struct LevelSelectState));
  state->currentSelected = 0;

  ingameWindow = window;

  selectBackdropSprite(BACKDROP_LEVEL_SELECT, backdropVAO);

  struct StaticTextVAO *levelNums = createStaticTextVAO(10);

  addTextToStaticVAO(levelNums, "1", LEVEL_LABEL_START_X, LEVEL_LABEL_START_Y,
                     DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT, 0.02f);

  addVAOToScene(scene, backdropVAO);
  addVAOToScene(scene, levelNums->vao);

  if (glGetError() != GL_NO_ERROR) {
    return -1;
  }

  return 0;
}

void levelSelectRenderLoop() {
  while (!glfwWindowShouldClose(ingameWindow)) {

    renderNormalSceneVAOs(scene);

    glfwSwapBuffers(ingameWindow);
    glfwPollEvents();
  }
}