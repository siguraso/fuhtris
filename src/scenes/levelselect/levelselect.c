#include "levelselect.h"
#include "../../gfx/renderer.h"
#include "../../globalelements/backdrop.h"
#include "../../globalelements/text.h"
#include "../scene.h"
#include "cursor.h"
#include <stdio.h>

struct LevelSelectState *state;

GLFWwindow *ingameWindow;

struct Scene *scene;

int initLevelSelectScene(GLFWwindow *window) {
  scene = createScene(1, 2);
  state = malloc(sizeof(struct LevelSelectState));
  state->currentSelected = 0;

  ingameWindow = window;

  selectBackdropSprite(BACKDROP_LEVEL_SELECT);

  struct StaticTextVAO *levelNums = createStaticTextVAO(10, true);

  for (int i = 0; i < 10; i++) {
    char numStr[2];
    snprintf(numStr, sizeof(numStr), "%d", i);
    addColoredTextToStaticVAO(
        levelNums, numStr,
        LEVEL_LABEL_START_X + ((i % 5) * LEVEL_LABEL_SPACING_X),
        LEVEL_LABEL_START_Y - ((i / 5) * LEVEL_LABEL_SPACING_Y),
        DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT, 0.01f, DEFAULT_RED_R,
        DEFAULT_RED_G, DEFAULT_RED_B);
  }

  struct VAO *cursorVAO = createCursorVAO();

  addVAOToScene(scene, getBackdropVAO());

  addColoredVAOToScene(scene, levelNums->vao);
  addColoredVAOToScene(scene, cursorVAO);

  if (glGetError() != GL_NO_ERROR) {
    return -1;
  }

  return 0;
}

void levelSelectRenderLoop() {
  while (!glfwWindowShouldClose(ingameWindow)) {

    renderNormalSceneVAOs(scene);
    renderColoredSceneVAOs(scene);

    glfwSwapBuffers(ingameWindow);
    glfwPollEvents();
  }
}

void destroyLevelSelectScene() {
  removeVAOFromScene(scene, 0);

  destroyScene(scene);

  free(state);
}