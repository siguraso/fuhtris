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
#include "../scene.h"
#include "block.h"
#include "fallingblock.h"
#include "gridblocks.h"
#include "nextbox.h"
#include "statistics.h"
#include <stdio.h>

#define DAS_BETWEEN (6.0f / 60.0f)
#define DAS_DELAY (16.0f / 60.0f)
#define SOFT_DROP_DELAY (2.0f / 60.0f)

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

void processInput(GLFWwindow *window);

int initIngameScene() {
  initGridContents();
  createFirstBlock();
  setGameLevel(5);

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

  struct VAO *statisticsNumbersVAO = createStatisticsNumberVAO();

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

void ingameRenderLoop(GLFWwindow *window) {

  double lastDropTime = glfwGetTime();

  while (!glfwWindowShouldClose(window)) {
    updateFallingBlockVAO();

    if (glfwGetTime() - lastDropTime >= getDropTime()) {
      if (!isDownClear(getCurrentBlock())) {
        placeCurrentBlock();
      } else {
        enableFallingBlockVAO(&scene->vao[fallingBlockIndex]);
        moveFuhtramino(getCurrentBlock(), 0, 1);
      }
      lastDropTime = glfwGetTime();
    }

    processInput(window);

    renderNormalSceneVAOs(scene);
    renderColoredSceneVAOs(scene);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
}

void destroyIngameScene() {

  // textures
  destroyBackdrop();
  destroyTextAtlas();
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
                     getCurrentBlock()->blockType);

  addBlockPositionsToGrid(getCurrentBlock());

  // gridblockvao is the sixth one
  addCurrentBlockToGridVAO(&scene->vao[gridBlocksIndex]);
  createFuhtramino(getCurrentBlock()->next);
  updateNextBoxVAO(getCurrentBlock(), &scene->vao[nextBoxIndex]);

  int linesCleared = checkLines();

  score += calculateScore(linesCleared, getCurrentLevel()) + pushdownPointCount;
  updateNumberVAO(scoreNumberVAO, score);
  pushdownPointCount = 0;

  if (linesCleared > 0) {
    lineCount += linesCleared;
    updateNumberVAO(lineNumberVAO, lineCount);
    // falling block vao is the fifth one
    disableFallingBlockVAO(&scene->vao[fallingBlockIndex]);
    refreshGridBlocksVAO(&scene->vao[gridBlocksIndex]);
  }
}

void moveCurrentBlock(int dx, int dy) {
  moveFuhtramino(getCurrentBlock(), dx, dy);
  updateFallingBlockVAO();
}

void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, 1);
  }

  if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS) {
    polygonMode = !polygonMode;

    if (polygonMode) {
      glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    } else {
      glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
  }

  if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
    if (!leftPressed) {
      if (isLeftClear(getCurrentBlock())) {
        // Only move left if the left position is clear
        moveCurrentBlock(-1, 0);
      }
      leftPressed = true;
      leftPressTime = glfwGetTime();
    } else if (!leftDasActive) {
      const double currentTime = glfwGetTime();
      if (currentTime - leftPressTime >= DAS_DELAY) {
        // 200 ms delay to activate the delayed auto shift
        leftDasActive = true;
        leftPressTime = currentTime;
      }
    }

    if (leftDasActive) {
      if ((glfwGetTime() - leftPressTime >= DAS_BETWEEN) &&
          isLeftClear(getCurrentBlock())) {
        moveCurrentBlock(-1, 0);
        leftPressTime = glfwGetTime(); // reset the time for the next shift
      }
    }
  } else {
    leftPressed = false;
    leftDasActive = false;
  }

  if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    if (!rightPressed) {
      if (isRightClear(getCurrentBlock())) {
        // Only move right if the right position is clear
        moveCurrentBlock(1, 0);
      }
      rightPressed = true;
      rightPressTime = glfwGetTime();
    } else if (!rightDasActive) {
      const double currentTime = glfwGetTime();
      if (currentTime - rightPressTime >= DAS_DELAY) {
        // 200 ms delay to activate the delayed auto shift
        rightDasActive = true;
        rightPressTime = currentTime;
      }
    }

    if (rightDasActive) {
      if ((glfwGetTime() - rightPressTime >= DAS_BETWEEN) &&
          isRightClear(getCurrentBlock())) {
        moveCurrentBlock(1, 0);
        rightPressTime = glfwGetTime(); // reset the time for the next shift
      }
    }
  } else {
    rightPressed = false;
    rightDasActive = false;
  }

  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    if (!softDropActive && !disableSoftDrop && isDownClear(getCurrentBlock())) {
      moveCurrentBlock(0, 1);
      softDropActive = true;
      softDropPressTime = glfwGetTime();
      pushdownPointCount++;

    } else if (glfwGetTime() - softDropPressTime >= SOFT_DROP_DELAY &&
               isDownClear(getCurrentBlock()) && !disableSoftDrop) {
      moveCurrentBlock(0, 1);
      softDropPressTime = glfwGetTime();
      pushdownPointCount++;
    } else if (!isDownClear(getCurrentBlock())) {
      disableSoftDrop = true;
      placeCurrentBlock();
    }
  } else {
    softDropActive = false;
    disableSoftDrop = false; // Reset the disable soft drop flag
  }

  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
    moveCurrentBlock(0, -1);
  }

  if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
    // Rotate the block clockwise
    if (!turnLeftPressed && canRotateRight(getCurrentBlock())) {
      turnFuhtraminoLeft(getCurrentBlock());
      updateFallingBlockVAO();
      turnLeftPressed = true;
    }
  } else {
    turnLeftPressed = false;
  }

  if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
    // Rotate the block counter-clockwise
    if (!turnRightPressed && canRotateLeft(getCurrentBlock())) {
      turnFuhtraminoRight(getCurrentBlock());
      updateFallingBlockVAO();
      turnRightPressed = true;
    }
  } else {
    turnRightPressed = false;
  }
}