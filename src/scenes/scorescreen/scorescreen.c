#include "scorescreen.h"
#include "../../gfx/renderer.h"
#include "../../globalelements/backdrop.h"
#include "../../globalelements/text.h"
#include "../scene.h"
#include <stdbool.h>

GLFWwindow *scoreScreenWindow;
struct Scene *scoreScreenScene;
struct ScoreScreenState scoreScreenState;

int initScoreScreenScene(GLFWwindow *window, int finalScore) {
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
  case 100000 ... 119000:
    selectBackdropSprite(BACKDROP_SCORE_SCREEN_CHRUCH);
    scoreScreenState.type = SCORE_SCREEN_CHURCH;
    break;
  case 120000 ... 999999:
    selectBackdropSprite(BACKDROP_SCORE_SCREEN_CHRUCH);
    scoreScreenState.type = SCORE_SCREEN_HUGE_SHIP;
    break;
  default:
    return -1;
  }

  scoreScreenScene = createScene(3, 0);

  scoreScreenWindow = window;

  scoreScreenState.animationActive = true;

  struct TextVAO *scoreValueText =
      createNumberVAO(6, finalScore, 0.021f, 0.7f, DEFAULT_CHAR_WIDTH,
                      DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING, false);

  struct TextVAO *scoreLabelText =
      createTextVAO("SCORE", -0.387f, 0.7f, DEFAULT_CHAR_WIDTH,
                    DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING, false);

  addVAOToScene(scoreScreenScene, getBackdropVAO());
  addVAOToScene(scoreScreenScene, scoreLabelText->vao);
  addVAOToScene(scoreScreenScene, scoreValueText->vao);

  return 0;
}

void scoreScreenRenderLoop() {

  while (!glfwWindowShouldClose(scoreScreenWindow)) {
    renderNormalSceneVAOs(scoreScreenScene);

    glfwSwapBuffers(scoreScreenWindow);
    glfwPollEvents();
  }

  glfwSwapBuffers(scoreScreenWindow);
  glfwPollEvents();
}

void destroyScoreScreenScene() {
  destroyScene(scoreScreenScene);
}