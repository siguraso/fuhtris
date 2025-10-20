// Forward declaration to avoid including GLFW headers in this header file
struct GLFWwindow;

#ifndef SCORESCREEN_H
#define SCORESCREEN_H

#include "../scene.h"

#define FLAME_WAIT_TIME 1.5f
#define ROCKET_ANIMATION_TIME 2.0f
#define FLOAT_TIME 2.5f

typedef enum {
  SCORE_SCREEN_MINI_SHIP = 0,
  SCORE_SCREEN_SMALL_SHIP = 2,
  SCORE_SCREEN_LARGE_SHIP = 4,
  SCORE_SCREEN_HUGE_SHIP = 6,
  SCORE_SCREEN_CHURCH = 8
} ScoreScreenType;

struct ScoreScreenState {
  bool animationActive;
  bool isRocketThrusting;

  ScoreScreenType type;
};

int initScoreScreenScene(struct GLFWwindow *window, int finalScore);
void scoreScreenRenderLoop();
void destroyScoreScreenScene();

#endif // SCORESCREEN_H