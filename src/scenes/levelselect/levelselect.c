#include "levelselect.h"
#include "../../gfx/renderer.h"
#include "../../globalelements/backdrop.h"
#include "../../globalelements/text.h"
#include "../scene.h"
#include "cursor.h"
#include <stdio.h>

struct LevelSelectState *state;
struct InputState *inputState;
struct Scene *scene;

GLFWwindow *ingameWindow;

bool startGame = false;

void processLevelSelectInput();

int initLevelSelectScene(GLFWwindow *window) {
  scene = createScene(1, 2);

  state = malloc(sizeof(struct LevelSelectState));
  state->currentSelected = 0;

  inputState = malloc(sizeof(struct InputState));
  inputState->upPressed = false;
  inputState->downPressed = false;
  inputState->leftPressed = false;
  inputState->rightPressed = false;
  inputState->enterPressed = false;
  inputState->xPressed = false;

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

  addColoredVAOToScene(scene, cursorVAO);
  addColoredVAOToScene(scene, levelNums->vao);

  if (glGetError() != GL_NO_ERROR) {
    return -1;
  }

  return 0;
}

int levelSelectRenderLoop() {
  while (!startGame && !glfwWindowShouldClose(ingameWindow)) {

    processLevelSelectInput();

    renderNormalSceneVAOs(scene);
    renderColoredSceneVAOs(scene);

    glfwSwapBuffers(ingameWindow);
    glfwPollEvents();
  }

  return state->currentSelected;
}

void processLevelSelectInput() {
  if (glfwGetKey(ingameWindow, GLFW_KEY_UP) == GLFW_PRESS) {
    if (state->currentSelected > 4 && !inputState->upPressed) {
      state->currentSelected -= 5;
      updateCursorVAO(&scene->coloredVAO[0], state->currentSelected);
      inputState->upPressed = true;
    }
  } else {
    inputState->upPressed = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_DOWN)) {
    if (state->currentSelected < 5 && !inputState->downPressed) {
      state->currentSelected += 5;
      updateCursorVAO(&scene->coloredVAO[0], state->currentSelected);
      inputState->downPressed = true;
    }
  } else {
    inputState->downPressed = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_LEFT) == GLFW_PRESS) {
    if (state->currentSelected % 5 != 0 && !inputState->leftPressed) {
      state->currentSelected -= 1;
      updateCursorVAO(&scene->coloredVAO[0], state->currentSelected);
      inputState->leftPressed = true;
    }
  } else {
    inputState->leftPressed = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    if (state->currentSelected % 5 != 4 && !inputState->rightPressed) {
      state->currentSelected += 1;
      updateCursorVAO(&scene->coloredVAO[0], state->currentSelected);
      inputState->rightPressed = true;
    }
  } else {
    inputState->rightPressed = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_ENTER) == GLFW_PRESS) {
    if (glfwGetKey(ingameWindow, GLFW_KEY_X) == GLFW_PRESS) {
      startGame = true;
      state->currentSelected += 10;
    } else {
      startGame = true;
    }
  }
}

void destroyLevelSelectScene() {
  removeVAOFromScene(scene, 0);

  destroyScene(scene);

  free(state);
}