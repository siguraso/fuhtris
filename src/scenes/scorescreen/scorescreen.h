#ifndef SCORESCREEN_H
#define SCORESCREEN_H

#include "../scene.h"
#include <GLFW/glfw3.h>

typedef enum {
  SCORE_SCREEN_MINI_SHIP,
  SCORE_SCREEN_SMALL_SHIP,
  SCORE_SCREEN_LARGE_SHIP,
  SCORE_SCREEN_HUGE_SHIP,
  SCORE_SCREEN_CHURCH
} ScoreScreenType;

int initScoreScreenScene(GLFWwindow *window, int finalScore,
                         ScoreScreenType type);
void scoreScreenRenderLoop();
void destroyScoreScreenScene();

#endif // SCORESCREEN_H