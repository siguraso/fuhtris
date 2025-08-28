#include "ingame.h"

#include "../../gfx/renderer.h"
#include "../../gfx/texture.h"
#include "../../gfx/vao.h"
#include "../../globalelements/backdrop.h"
#include "../../globalelements/text.h"
#include "../../logic/fuhtramino.h"
#include "../../logic/grid.h"
#include "../../logic/level.h"
#include "../../logic/score.h"
#include "../../sfx/sound.h"
#include "../scene.h"
#include "block.h"
#include "fallingblock.h"
#include "gridblocks.h"
#include "nextbox.h"
#include "statistics.h"
#include <stdio.h>

GLFWwindow *ingameWindow;

bool polygonMode = false;

double leftPressTime;
bool leftPressed = false;
bool leftDasActive = false;

double rightPressTime;
bool rightPressed = false;
bool rightDasActive = false;

double softDropPressTime;
bool softDropActive = false;
bool disableSoftDrop = false;

bool turnLeftPressed = false;
bool turnRightPressed = false;

double entryDelayActivationTime;
bool entryDelayActive = false;

bool updateFallingBlock = false;
bool placeBlockNext = false;

bool gameOver = false;

unsigned int lineCount = 0;
unsigned int score = 0;

unsigned int pushdownPointCount = 0;

// define vaos that are to be updated
unsigned int gridBlocksIndex;
unsigned int fallingBlockIndex;
unsigned int nextBoxIndex;
unsigned int statisticsNumbersIndex;

struct TextVAO *scoreNumberVAO;
struct TextVAO *lineNumberVAO;
struct TextVAO *levelNumberVAO;

struct Scene *scene;

void placeCurrentBlock();
void moveX(int dx);
void moveY(int dy);

void processInput();

void renderGameOverAnimation();

int initIngameScene(GLFWwindow *window) {
  ingameWindow = window;

  initGridContents();
  createFirstBlock();
  setGameLevel(18);

  loadBlockTextureAtlas();
  loadStatisticsBlockTextureAtlas();

  // create vaos

  struct VAO *backdropVAO = createBackdropVAO();

  // static text
  struct StaticTextVAO *staticTextVAO =
      createStaticTextVAO(4 + 5 + 5 + 5 + 6 + 1);

  const float nextStartX = 0.505f;
  const float nextStartY = 0.13f;
  addTextToStaticVAO(staticTextVAO, "NEXT", nextStartX, nextStartY,
                     DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT,
                     DEFAULT_CHAR_SPACING);

  const float linesStartX = -0.25f;
  const float linesStartY = 0.805f;
  addTextToStaticVAO(staticTextVAO, "LINES", linesStartX, linesStartY,
                     DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT,
                     DEFAULT_CHAR_SPACING);

  const float scoreTextStartX = 0.505f;
  const float scoreTextStartY = 0.55f;
  addTextToStaticVAO(staticTextVAO, "SCORE", scoreTextStartX, scoreTextStartY,
                     DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT,
                     DEFAULT_CHAR_SPACING);

  const float levelTextStartX = 0.505f;
  const float levelTextStartY = -0.325f;
  addTextToStaticVAO(staticTextVAO, "LEVEL", levelTextStartX, levelTextStartY,
                     DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT,
                     DEFAULT_CHAR_SPACING);

  const float typeTextStartX = -0.81f;
  const float typeTextStartY = 0.737f;
  addTextToStaticVAO(staticTextVAO, "A-TYPE", typeTextStartX, typeTextStartY,
                     DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT,
                     DEFAULT_CHAR_SPACING);

  addTextToStaticVAO(staticTextVAO, "-", 0.1f, linesStartY, DEFAULT_CHAR_WIDTH,
                     DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING);

  // dynamics
  struct VAO *fallingBlockVAO = createFallingBlockVAO();

  // dynamic text
  float scoreNumberStartY = scoreTextStartY - DEFAULT_CHAR_HEIGHT - 0.025f;
  scoreNumberVAO = createNumberVAO(6, score, scoreTextStartX, scoreNumberStartY,
                                   DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT,
                                   DEFAULT_CHAR_SPACING, true);

  float lineCountStartX = linesStartX + 0.45f;
  lineNumberVAO = createNumberVAO(3, lineCount, lineCountStartX, linesStartY,
                                  DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT,
                                  DEFAULT_CHAR_SPACING, true);

  float levelNumberStartY = levelTextStartY - DEFAULT_CHAR_HEIGHT - 0.01f;
  float levelNumberStartX =
      levelTextStartX + 2 * DEFAULT_CHAR_WIDTH + 2 * DEFAULT_CHAR_SPACING;
  levelNumberVAO = createNumberVAO(
      2, getCurrentLevel(), levelNumberStartX, levelNumberStartY,
      DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING, true);

  struct VAO *gridBlocksVAO = createGridBlocksVAO();

  struct VAO *nextBoxVAO = createNextBoxVAO();
  updateNextBoxVAO(getCurrentBlock(), nextBoxVAO);

  struct VAO *statisticsNumbersVAO =
      createStatisticsNumberVAO(getCurrentBlock()->blockType);

  struct VAO *statisticsBlockVAO = createStatisticsBlockVAO();
  updateStatisticsBlockVAO(statisticsBlockVAO, getCurrentLevel());

  scene = createScene(9, 1);
  // in the correct order so that the backdrop is rendered first

  addVAOToScene(scene, backdropVAO);
  addVAOToScene(scene, statisticsBlockVAO);
  // text
  addVAOToScene(scene, staticTextVAO->vao);
  addVAOToScene(scene, scoreNumberVAO->vao);
  addVAOToScene(scene, lineNumberVAO->vao);
  addVAOToScene(scene, levelNumberVAO->vao);

  addVAOToScene(scene, fallingBlockVAO);
  fallingBlockIndex = scene->currentVAOIndex - 1;
  addVAOToScene(scene, gridBlocksVAO);
  gridBlocksIndex = scene->currentVAOIndex - 1;
  addVAOToScene(scene, nextBoxVAO);
  nextBoxIndex = scene->currentVAOIndex - 1;
  addColoredVAOToScene(scene, statisticsNumbersVAO);
  statisticsNumbersIndex = scene->currentColoredVAOIndex - 1;

  if (glGetError() != GL_NO_ERROR) {
    return -1;
  }

  return 0;
}

void ingameRenderLoop() {

  double lastDropTime = glfwGetTime();

  while (!glfwWindowShouldClose(ingameWindow)) {

    if (glfwGetTime() - lastDropTime >= getDropTime()) {
      if (!isDownClear(getCurrentBlock()) && !placeBlockNext &&
          !entryDelayActive) {
        placeBlockNext = true;
        entryDelayActivationTime = glfwGetTime();
        entryDelayActive = true;
        updateFallingBlock = true;

      } else if (placeBlockNext && glfwGetTime() - entryDelayActivationTime >=
                                       ENTRY_DELAY_DURATION) {
        addBlockPositionsToGrid(getCurrentBlock());
        placeCurrentBlock();
        placeBlockNext = false;
        entryDelayActive = false;
        updateFallingBlock = true;
      } else if (!entryDelayActive) {
        enableFallingBlockVAO(&scene->vao[fallingBlockIndex]);
        moveY(1);
        lastDropTime = glfwGetTime();
      }
    }

    if (updateFallingBlock) {
      updateFallingBlockVAO();
      updateFallingBlock = false;
    }

    processInput();

    renderNormalSceneVAOs(scene);
    renderColoredSceneVAOs(scene);

    glfwSwapBuffers(ingameWindow);
    glfwPollEvents();

    if (gameOver) {
      renderGameOverAnimation();
      glfwSetWindowShouldClose(ingameWindow, 1);
    }
  }

  glfwTerminate();
}

void renderLineClearAnimation(unsigned int *lineIndices, unsigned int count,
                              GLFWwindow *window) {
  bool isFinished = false;

  double currentStepTime = glfwGetTime();

  unsigned int animationStep = 0;

  while (!isFinished) {

    if (glfwGetTime() - currentStepTime >= LINE_CLEAR_ANIMATION_TIME_STEP) {
      if (animationStep == 5) {
        isFinished = true;

        shiftGridDown(lineIndices, count);
        refreshGridBlocksVAO(&scene->vao[gridBlocksIndex]);
      } else {
        currentStepTime = glfwGetTime();

        updateGridLineClear(lineIndices, count, animationStep);
        animationStep++;

        refreshGridBlocksVAO(&scene->vao[gridBlocksIndex]);
      }
    }

    // make sure das can be enabled during the animation
    if (glfwGetKey(ingameWindow, GLFW_KEY_LEFT) == GLFW_PRESS) {
      leftDasActive = true;
    } else {
      leftDasActive = false;
    }

    if (glfwGetKey(ingameWindow, GLFW_KEY_RIGHT) == GLFW_PRESS) {
      rightDasActive = true;
    } else {
      rightDasActive = false;
    }

    renderNormalSceneVAOs(scene);
    renderColoredSceneVAOs(scene);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  free(lineIndices);
}

void renderGameOverAnimation() {
  bool isFinished = false;

  double currentStepTime = glfwGetTime();

  unsigned int animationStep = 0;

  float currentTimeStep = getSoundDuration(SOUND_EFFECT_GAME_OVER);

  playSfx(SOUND_EFFECT_GAME_OVER);

  while (!isFinished) {
    if (glfwGetTime() - currentStepTime >= currentTimeStep) {
      currentTimeStep = GAME_OVER_ANIMATION_TIME_STEP;
      if (animationStep == GRID_HEIGHT - 1) {
        isFinished = true;
      } else {
        coverGridLine(animationStep, 4);

        currentStepTime = glfwGetTime();

        animationStep++;

        refreshGridBlocksVAO(&scene->vao[gridBlocksIndex]);
      }
    }

    renderNormalSceneVAOs(scene);
    renderColoredSceneVAOs(scene);

    glfwSwapBuffers(ingameWindow);
    glfwPollEvents();
  }
}

void destroyIngameScene() {

  // textures
  destroyBlockTextureAtlas();

  destroyScene(scene);
  destroyRenderer();
  destroyFallingBlockBuffer();
  destroyGridBlocksVAO();
  destroyGridContents();

  // Free the current block
  if (getCurrentBlock() != NULL) {
    free(getCurrentBlock());
  }
}

void placeCurrentBlock() {
  incrementStatistic(&scene->coloredVAO[statisticsNumbersIndex],
                     getCurrentBlock()->next);
  addCurrentBlockToGridVAO(&scene->vao[gridBlocksIndex]);
  int *linesCleared = checkLines();

  createFuhtramino(getCurrentBlock()->next);
  updateNextBoxVAO(getCurrentBlock(), &scene->vao[nextBoxIndex]);

  if (!isBlockPositionValid(getCurrentBlock())) {
    // Game Over
    gameOver = true;
  }

  score += pushdownPointCount;
  pushdownPointCount = 0;

  if (linesCleared != NULL) {
    unsigned int moreLinesCleared = 0;
    for (int i = 0; i < 4; i++) {
      if (linesCleared[i] != -1) {
        moreLinesCleared++;
      }
    }

    unsigned int *lineIndices = malloc(moreLinesCleared * sizeof(unsigned int));
    unsigned int index = 0;
    for (int i = 0; i < 4; i++) {
      if (linesCleared[i] != -1) {
        lineIndices[index++] = linesCleared[i];
      }
    }

    free(linesCleared);

    score += calculateScore(moreLinesCleared, getCurrentLevel());

    lineCount += moreLinesCleared;

    playSfx(moreLinesCleared < 4 ? SOUND_EFFECT_CLEAR_LINE
                                 : SOUND_EFFECT_FUHTRIS);

    updateNumberVAO(lineNumberVAO, lineCount);
    disableFallingBlockVAO(&scene->vao[fallingBlockIndex]);
    refreshGridBlocksVAO(&scene->vao[gridBlocksIndex]);

    renderLineClearAnimation(lineIndices, moreLinesCleared, ingameWindow);
  } else {
    playSfx(SOUND_EFFECT_PLACE);
    free(linesCleared);
  }

  updateNumberVAO(scoreNumberVAO, score);
}
void moveX(int dx) {
  moveFuhtramino(getCurrentBlock(), dx, 0);
  playSfx(SOUND_EFFECT_MOVE);
  updateFallingBlock = true;
}

void moveY(int dy) {
  moveFuhtramino(getCurrentBlock(), 0, dy);
  updateFallingBlock = true;
}

void processInput() {
  if (glfwGetKey(ingameWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(ingameWindow, 1);
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_ENTER) == GLFW_PRESS) {
    polygonMode = !polygonMode;

    if (polygonMode) {
      glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    } else {
      glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_LEFT) == GLFW_PRESS) {
    if (!leftPressed && !entryDelayActive) {
      if (isLeftClear(getCurrentBlock())) {
        moveX(-1);
      }
      leftPressed = true;
      leftPressTime = glfwGetTime();
    } else if (!leftDasActive) {
      const double currentTime = glfwGetTime();
      if (currentTime - leftPressTime >= DAS_DELAY || entryDelayActive ||
          !isLeftClear(getCurrentBlock())) {
        leftDasActive = true;
        leftPressTime = currentTime;
      }
    }

    if (leftDasActive && !entryDelayActive) {
      if ((glfwGetTime() - leftPressTime >= DAS_BETWEEN) &&
          isLeftClear(getCurrentBlock())) {
        moveX(-1);
        leftPressTime = glfwGetTime();
      }
    }
  } else {
    leftPressed = false;
    leftDasActive = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    if (!rightPressed && !entryDelayActive) {
      if (isRightClear(getCurrentBlock())) {
        moveX(1);
      }
      rightPressed = true;
      rightPressTime = glfwGetTime();
    } else if (!rightDasActive) {
      const double currentTime = glfwGetTime();
      if (currentTime - rightPressTime >= DAS_DELAY || entryDelayActive ||
          !isRightClear(getCurrentBlock())) {
        rightDasActive = true;
        rightPressTime = currentTime;
      }
    }

    if (rightDasActive && !entryDelayActive) {
      if ((glfwGetTime() - rightPressTime >= DAS_BETWEEN) &&
          isRightClear(getCurrentBlock())) {
        moveX(1);
        rightPressTime = glfwGetTime(); // reset the time for the next shift
      }
    }
  } else {
    rightPressed = false;
    rightDasActive = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_DOWN) == GLFW_PRESS) {
    if (!softDropActive && !disableSoftDrop && isDownClear(getCurrentBlock())) {
      moveY(1);
      softDropActive = true;
      softDropPressTime = glfwGetTime();
      pushdownPointCount++;

    } else if (glfwGetTime() - softDropPressTime >= SOFT_DROP_DELAY &&
               isDownClear(getCurrentBlock()) && !disableSoftDrop) {
      moveY(1);
      softDropPressTime = glfwGetTime();
      pushdownPointCount++;
    } else if (!isDownClear(getCurrentBlock()) && !entryDelayActive) {
      placeBlockNext = true;
      entryDelayActivationTime = glfwGetTime();

      entryDelayActive = true;
      updateFallingBlock = true;
      disableSoftDrop = true; // disable soft drop until the block is placed
    }
  } else {
    softDropActive = false;
    disableSoftDrop = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_X) == GLFW_PRESS) {
    // Rotate the block clockwise
    if (!turnLeftPressed && canRotateRight(getCurrentBlock()) &&
        !entryDelayActive) {
      turnFuhtraminoLeft(getCurrentBlock());
      updateFallingBlock = true;
      turnLeftPressed = true;
      playSfx(SOUND_EFFECT_ROTATE);
    }
  } else {
    turnLeftPressed = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_Z) == GLFW_PRESS) {
    // Rotate the block counter-clockwise
    if (!turnRightPressed && canRotateLeft(getCurrentBlock()) &&
        !entryDelayActive) {
      turnFuhtraminoRight(getCurrentBlock());
      updateFallingBlock = true;
      turnRightPressed = true;
      playSfx(SOUND_EFFECT_ROTATE);
    }
  } else {
    turnRightPressed = false;
  }
}