#ifndef INGAMESCENE_H
#define INGAMESCENE_H

#include <glad/glad.h>

#include "../scene.h"
// Forward declaration to avoid including GLFW headers in this header file
struct GLFWwindow;
#include <stdbool.h>

#define ENTRY_DELAY_DURATION (10.0f / 60.0f)
#define DAS_BETWEEN (6.0f / 60.0f)
#define DAS_DELAY (16.0f / 60.0f)
#define SOFT_DROP_DELAY (2.0f / 60.0f)
#define LINE_CLEAR_ANIMATION_TIME_STEP (3.0f / 60.0f)
#define GAME_OVER_ANIMATION_TIME_STEP (4.0f / 60.0f)

struct GameState {
  unsigned int score;
  unsigned int level;
  unsigned int lineCount;
  unsigned int pushdownPointCount;
  unsigned int nextLevelIncrease;

  double lastDropTime;

  bool gameOver;
  bool paused;

  bool updateFallingBlock;
  bool placeBlockNext;

  bool polygonMode;

  bool returnToLevelSelect;
};

struct MovementState {
  double leftPressTime;
  bool leftPressed;
  bool leftDasActive;

  double rightPressTime;
  bool rightPressed;
  bool rightDasActive;

  double softDropPressTime;
  bool softDropActive;
  bool disableSoftDrop;

  double entryDelayActivationTime;
  bool entryDelayActive;

  bool turnLeftPressed;
  bool turnRightPressed;

  float currentDropTime;
};

int initIngameScene(struct GLFWwindow *window, int gameLevel);
int ingameRenderLoop();
void destroyIngameScene();

#endif // INGAMESCENE_H