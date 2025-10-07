#include "levelselect.h"
#include "../../gfx/renderer.h"
#include "../../globalelements/backdrop.h"
#include "../../globalelements/text.h"
#include "../../sfx/sound.h"
#include "../scene.h"
#include "cursor.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <stdio.h>

struct LevelSelectState *state;
struct InputState *inputState;
struct Scene *levelSelectScene;

struct GLFWwindow *levelSelectWindow;

void processLevelSelectInput();

unsigned int currentSelectedLevel = 0;

int initLevelSelectScene(struct GLFWwindow *window) {
  levelSelectScene = createScene(2, 2);

  state = malloc(sizeof(struct LevelSelectState));
  currentSelectedLevel = currentSelectedLevel;
  state->startGame = false;

  inputState = malloc(sizeof(struct InputState));
  inputState->upPressed = false;
  inputState->downPressed = false;
  inputState->leftPressed = false;
  inputState->rightPressed = false;
  inputState->enterPressed = false;
  inputState->xPressed = false;

  levelSelectWindow = window;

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

  struct StaticTextVAO *staticText = createStaticTextVAO(11, false);

  addTextToStaticVAO(staticText, "A-TYPE", -0.173f, 0.805f, DEFAULT_CHAR_WIDTH,
                     DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING);

  addTextToStaticVAO(staticText, "LEVEL", -0.43f, 0.47f, DEFAULT_CHAR_WIDTH,
                     DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING);

  struct VAO *cursorVAO = createCursorVAO(currentSelectedLevel);

  addVAOToScene(levelSelectScene, getBackdropVAO());
  addVAOToScene(levelSelectScene, staticText->vao);

  addColoredVAOToScene(levelSelectScene, cursorVAO);
  addColoredVAOToScene(levelSelectScene, levelNums->vao);

  if (glGetError() != GL_NO_ERROR) {
    return -1;
  }

  return 0;
}

int levelSelectRenderLoop() {
  while (!state->startGame && !glfwWindowShouldClose(levelSelectWindow)) {

    processLevelSelectInput();

    renderNormalSceneVAOs(levelSelectScene);
    renderColoredSceneVAOs(levelSelectScene);

    glfwSwapBuffers(levelSelectWindow);
    glfwPollEvents();
  }

  return state->currentSelected;
}

void processLevelSelectInput() {
  if (glfwGetKey(levelSelectWindow, GLFW_KEY_UP) == GLFW_PRESS) {
    if (currentSelectedLevel > 4 && !inputState->upPressed) {
      currentSelectedLevel -= 5;
      updateCursorVAO(levelSelectScene->coloredVAO[0], currentSelectedLevel);
      inputState->upPressed = true;
      playSfx(SOUND_EFFECT_MENU_MOVE);
    }
  } else {
    inputState->upPressed = false;
  }

  if (glfwGetKey(levelSelectWindow, GLFW_KEY_DOWN)) {
    if (currentSelectedLevel < 5 && !inputState->downPressed) {
      currentSelectedLevel += 5;
      updateCursorVAO(levelSelectScene->coloredVAO[0], currentSelectedLevel);
      inputState->downPressed = true;
      playSfx(SOUND_EFFECT_MENU_MOVE);
    }
  } else {
    inputState->downPressed = false;
  }

  if (glfwGetKey(levelSelectWindow, GLFW_KEY_LEFT) == GLFW_PRESS) {
    if (currentSelectedLevel % 5 != 0 && !inputState->leftPressed) {
      currentSelectedLevel -= 1;
      updateCursorVAO(levelSelectScene->coloredVAO[0], currentSelectedLevel);
      inputState->leftPressed = true;
      playSfx(SOUND_EFFECT_MENU_MOVE);
    }
  } else {
    inputState->leftPressed = false;
  }

  if (glfwGetKey(levelSelectWindow, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    if (currentSelectedLevel % 5 != 4 && !inputState->rightPressed) {
      currentSelectedLevel += 1;
      updateCursorVAO(levelSelectScene->coloredVAO[0], currentSelectedLevel);
      inputState->rightPressed = true;
      playSfx(SOUND_EFFECT_MENU_MOVE);
    }
  } else {
    inputState->rightPressed = false;
  }

  if (glfwGetKey(levelSelectWindow, GLFW_KEY_ENTER) == GLFW_PRESS) {
    if (glfwGetKey(levelSelectWindow, GLFW_KEY_X) == GLFW_PRESS) {
      state->startGame = true;
      state->currentSelected = currentSelectedLevel + 10;
    } else {
      state->startGame = true;
      state->currentSelected = currentSelectedLevel;
    }
    playSfx(SOUND_EFFECT_MENU_SELECT);
  }
}

void destroyLevelSelectScene() {
  removeVAOFromScene(levelSelectScene, 0);

  destroyScene(levelSelectScene);

  free(state);
}