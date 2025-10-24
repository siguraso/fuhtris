#include <glad/glad.h>

#include "../../gfx/renderer.h"
#include "../../globalelements/backdrop.h"
#include "../../globalelements/text.h"
#include "../scene.h"
#include "rocket.h"
#include "scorescreen.h"
#include <GLFW/glfw3.h>
#include <stdbool.h>

struct GLFWwindow *scoreScreenWindow;
struct Scene *scoreScreenScene;
struct ScoreScreenState scoreScreenState;

unsigned int rocketVAOIndex;

void processScoreScreenInput();

/*
if this function returns -1, the score screen will not be shown
*/
int initScoreScreenScene(struct GLFWwindow *window, int finalScore) {
  switch (finalScore) {
  case 30000 ... 49999:
    selectBackdropSprite(BACKDROP_SCORE_SCREEN_NORMAL);
    scoreScreenState.type = SCORE_SCREEN_MINI_SHIP;
    break;
  case 50000 ... 69999:
    selectBackdropSprite(BACKDROP_SCORE_SCREEN_NORMAL);
    scoreScreenState.type = SCORE_SCREEN_SMALL_SHIP;
    break;
  case 70000 ... 99999:
    selectBackdropSprite(BACKDROP_SCORE_SCREEN_NORMAL);
    scoreScreenState.type = SCORE_SCREEN_LARGE_SHIP;
    break;
  case 100000 ... 119999:
    selectBackdropSprite(BACKDROP_SCORE_SCREEN_CHRUCH);
    scoreScreenState.type = SCORE_SCREEN_HUGE_SHIP;
    break;
  case 120000 ... 999999:
    selectBackdropSprite(BACKDROP_SCORE_SCREEN_CHRUCH);
    scoreScreenState.type = SCORE_SCREEN_CHURCH;
    break;
  default:
    return -1;
  }

  scoreScreenScene = createScene(4, 0);
  scoreScreenWindow = window;
  scoreScreenState.animationActive = true;
  scoreScreenState.currentDy = 0.004f;

  initRocketTextureMap();

  struct TextVAO *scoreValueText =
      createNumberVAO(6, finalScore, 0.021f, 0.7f, DEFAULT_CHAR_WIDTH,
                      DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING, false);

  struct TextVAO *scoreLabelText =
      createTextVAO("SCORE", -0.387f, 0.7f, DEFAULT_CHAR_WIDTH,
                    DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING, false);

  struct VAO *rocketVAO = createRocketVAO(scoreScreenState.type);

  addVAOToScene(scoreScreenScene, getBackdropVAO());
  addVAOToScene(scoreScreenScene, scoreLabelText->vao);

  addVAOToScene(scoreScreenScene, rocketVAO);
  rocketVAOIndex = scoreScreenScene->currentVAOIndex - 1;

  addVAOToScene(scoreScreenScene, scoreValueText->vao);
  return 0;
}

void scoreScreenRenderLoop() {

  scoreScreenState.animationStartTime = glfwGetTime();

  scoreScreenState.lastSpeedChange = glfwGetTime();
  scoreScreenState.lastStateChange = glfwGetTime();

  scoreScreenState.deltaState = 0;

  while (!glfwWindowShouldClose(scoreScreenWindow) &&
         scoreScreenState.animationActive) {

    if (glfwGetTime() - scoreScreenState.animationStartTime >
        ROCKET_ANIMATION_TIME) {

      if (glfwGetTime() - scoreScreenState.lastStateChange >
          SPRITE_CHANGE_INTERVAL) {
        scoreScreenState.deltaState++;
        scoreScreenState.lastStateChange = glfwGetTime();
      }

      if (glfwGetTime() - scoreScreenState.lastSpeedChange >
          SPEED_CHANGE_INTERVAL) {
        scoreScreenState.currentDy += 0.002f;
        scoreScreenState.lastSpeedChange = glfwGetTime();
      }

      transformRocketVAO(scoreScreenScene->vao[rocketVAOIndex], 0.0f,
                         scoreScreenState.currentDy,
                         scoreScreenState.deltaState % 2);
      if (glfwGetTime() - scoreScreenState.animationStartTime > FLOAT_TIME) {
        scoreScreenState.animationActive = false;
      }
    }

    processScoreScreenInput();

    renderNormalSceneVAOs(scoreScreenScene);

    glfwSwapBuffers(scoreScreenWindow);
    glfwPollEvents();
  }

  glfwSwapBuffers(scoreScreenWindow);
  glfwPollEvents();
}

void destroyScoreScreenScene() {
  removeVAOFromScene(scoreScreenScene, 0);

  destroyScene(scoreScreenScene);
}

void processScoreScreenInput() {
  if (glfwGetKey(scoreScreenWindow, GLFW_KEY_ENTER) == GLFW_PRESS) {
    scoreScreenState.animationActive = false;
  }
}