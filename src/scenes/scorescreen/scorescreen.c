#include "scorescreen.h"
#include "../../gfx/renderer.h"
#include "../../globalelements/backdrop.h"
#include "../../globalelements/text.h"
#include "../scene.h"
#include <stdbool.h>

GLFWwindow *scoreScreenWindow;
struct Scene *scoreScreenScene;

bool animationActive = true;

int initScoreScreenScene(GLFWwindow *window, int finalScore,
                         ScoreScreenType type) {
  scoreScreenScene = createScene(3, 2);

  scoreScreenWindow = window;

  // selct backdrop

  if (type == SCORE_SCREEN_CHURCH) {
    selectBackdropSprite(BACKDROP_SCORE_SCREEN_CHRUCH);
  } else {
    selectBackdropSprite(BACKDROP_SCORE_SCREEN_NORMAL);
  }

  // create number vao for score

  struct TextVAO *scoreValueText =
      createNumberVAO(6, finalScore, -0.5f, 0.0f, 0.1f, 0.2f, 0.02f, false);

  struct TextVAO *scoreLabelText =
      createTextVAO("SCORE", -0.3f, 0.3f, 0.1f, 0.2f, 0.02f, false);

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