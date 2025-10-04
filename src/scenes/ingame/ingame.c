#include "ingame.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>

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

struct GLFWwindow *ingameWindow;

struct GameState *gameState;
struct MovementState *movementState;

// define vaos that are to be updated
unsigned int gridBlocksIndex;
unsigned int fallingBlockIndex;
unsigned int nextBoxIndex;
unsigned int statisticsNumbersIndex;
unsigned int statisticsBlockIndex;

struct TextVAO *scoreNumberVAO;
struct TextVAO *lineNumberVAO;
struct TextVAO *levelNumberVAO;

struct Scene *ingameScene;

void placeCurrentBlock();
void moveX(int dx);
void moveY(int dy);

void processInput();

void renderGameOverAnimation();

void levelUp();

int initIngameScene(struct GLFWwindow *window, int gameLevel) {
  // initialize game/movement states
  gameState = malloc(sizeof(struct GameState));

  gameState->updateFallingBlock = false;
  gameState->placeBlockNext = false;

  gameState->gameOver = false;
  gameState->polygonMode = false;

  gameState->returnToLevelSelect = false;

  gameState->lineCount = 0;
  gameState->score = 0;

  gameState->pushdownPointCount = 0;

  movementState = malloc(sizeof(struct MovementState));

  movementState->leftPressed = false;
  movementState->leftDasActive = false;

  movementState->rightPressed = false;
  movementState->rightDasActive = false;

  movementState->softDropActive = false;
  movementState->disableSoftDrop = false;

  movementState->turnLeftPressed = false;
  movementState->turnRightPressed = false;

  movementState->entryDelayActive = false;

  ingameWindow = window;

  initGridContents();
  createFirstBlock();
  setGameLevel(gameLevel);

  movementState->currentDropTime = 1.5f;
  gameState->nextLevelIncrease = getLevelIncrease();

  selectBackdropSprite(BACKDROP_INGAME);

  loadBlockTextureAtlas();
  loadStatisticsBlockTextureAtlas();

  // create vaos

  // static text
  struct StaticTextVAO *staticTextVAO =
      createStaticTextVAO(4 + 5 + 5 + 5 + 6 + 1, false);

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
  scoreNumberVAO = createNumberVAO(
      6, gameState->score, scoreTextStartX, scoreNumberStartY,
      DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING, true);

  float lineCountStartX = linesStartX + 0.45f;
  lineNumberVAO = createNumberVAO(
      3, gameState->lineCount, lineCountStartX, linesStartY, DEFAULT_CHAR_WIDTH,
      DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING, true);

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

  ingameScene = createScene(9, 1);
  // in the correct order so that the backdrop is rendered first

  addVAOToScene(ingameScene, getBackdropVAO());
  // text
  addVAOToScene(ingameScene, staticTextVAO->vao);
  addVAOToScene(ingameScene, scoreNumberVAO->vao);
  addVAOToScene(ingameScene, lineNumberVAO->vao);
  addVAOToScene(ingameScene, levelNumberVAO->vao);

  addVAOToScene(ingameScene, fallingBlockVAO);
  fallingBlockIndex = ingameScene->currentVAOIndex - 1;
  addVAOToScene(ingameScene, gridBlocksVAO);
  gridBlocksIndex = ingameScene->currentVAOIndex - 1;
  addVAOToScene(ingameScene, nextBoxVAO);
  nextBoxIndex = ingameScene->currentVAOIndex - 1;
  addColoredVAOToScene(ingameScene, statisticsNumbersVAO);
  statisticsNumbersIndex = ingameScene->currentColoredVAOIndex - 1;
  addVAOToScene(ingameScene, statisticsBlockVAO);
  statisticsBlockIndex = ingameScene->currentVAOIndex - 1;

  if (glGetError() != GL_NO_ERROR) {
    return -1;
  }

  return 0;
}

int ingameRenderLoop() {

  double lastDropTime = glfwGetTime();

  while (!gameState->returnToLevelSelect &&
         !glfwWindowShouldClose(ingameWindow)) {

    if (glfwGetTime() - lastDropTime >= movementState->currentDropTime) {
      if (!isDownClear(getCurrentBlock()) && !gameState->placeBlockNext &&
          !movementState->entryDelayActive) {
        gameState->placeBlockNext = true;
        movementState->entryDelayActivationTime = glfwGetTime();
        movementState->entryDelayActive = true;
        gameState->updateFallingBlock = true;

      } else if (gameState->placeBlockNext &&
                 glfwGetTime() - movementState->entryDelayActivationTime >=
                     ENTRY_DELAY_DURATION) {
        addBlockPositionsToGrid(getCurrentBlock());
        placeCurrentBlock();
        gameState->placeBlockNext = false;
        movementState->entryDelayActive = false;
        gameState->updateFallingBlock = true;
      } else if (!movementState->entryDelayActive) {
        enableFallingBlockVAO(ingameScene->vao[fallingBlockIndex]);
        moveY(1);
        lastDropTime = glfwGetTime();
      }

      movementState->currentDropTime = getDropTime();
    }

    if (gameState->updateFallingBlock) {
      updateFallingBlockVAO();
      gameState->updateFallingBlock = false;
    }

    processInput();

    renderNormalSceneVAOs(ingameScene);
    renderColoredSceneVAOs(ingameScene);

    glfwSwapBuffers(ingameWindow);
    glfwPollEvents();

    if (gameState->gameOver) {
      renderGameOverAnimation();
      gameState->returnToLevelSelect = true;
    }
  }

  return gameState->score;
}

void renderLineClearAnimation(unsigned int *lineIndices, unsigned int count,
                              struct GLFWwindow *window) {
  bool isFinished = false;

  double currentStepTime = glfwGetTime();

  unsigned int animationStep = 0;

  while (!isFinished) {

    if (glfwGetTime() - currentStepTime >= LINE_CLEAR_ANIMATION_TIME_STEP) {
      if (animationStep == 5) {
        isFinished = true;

        shiftGridDown(lineIndices, count);
        refreshGridBlocksVAO(ingameScene->vao[gridBlocksIndex]);
      } else {
        currentStepTime = glfwGetTime();

        updateGridLineClear(lineIndices, count, animationStep);
        animationStep++;

        refreshGridBlocksVAO(ingameScene->vao[gridBlocksIndex]);
      }
    }

    // make sure das can be enabled during the animation
    if (glfwGetKey(ingameWindow, GLFW_KEY_LEFT) == GLFW_PRESS) {
      movementState->leftDasActive = true;
    } else {
      movementState->leftDasActive = false;
    }

    if (glfwGetKey(ingameWindow, GLFW_KEY_RIGHT) == GLFW_PRESS) {
      movementState->rightDasActive = true;
    } else {
      movementState->rightDasActive = false;
    }

    renderNormalSceneVAOs(ingameScene);
    renderColoredSceneVAOs(ingameScene);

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

        refreshGridBlocksVAO(ingameScene->vao[gridBlocksIndex]);
      }
    }

    renderNormalSceneVAOs(ingameScene);
    renderColoredSceneVAOs(ingameScene);

    glfwSwapBuffers(ingameWindow);
    glfwPollEvents();
  }
}

void destroyIngameScene() {

  // textures
  destroyBlockTextureAtlas();

  removeVAOFromScene(ingameScene, 0); // remove backdrop vao from ingameScene

  destroyScene(ingameScene);
  destroyGridContents();

  // Free the current block
  if (getCurrentBlock() != NULL) {
    free(getCurrentBlock());
    setCurrentBlock(NULL);
  }

  free(gameState);
  free(movementState);
}

void levelUp() {
  // increase the level
  incrementGameLevel();
  gameState->level = getCurrentLevel();

  // increase the speed
  movementState->currentDropTime = getDropTime();

  // update the level number VAO
  updateNumberVAO(levelNumberVAO, gameState->level);

  // update all sprite VAOS to match the new level color
  updateStatisticsBlockVAO(ingameScene->vao[statisticsBlockIndex],
                           getCurrentLevel());
  updateNextBoxVAO(getCurrentBlock(), ingameScene->vao[nextBoxIndex]);
  refreshGridBlocksVAO(ingameScene->vao[gridBlocksIndex]);

  // (play the sound)
  playSfx(SOUND_EFFECT_LEVEL_UP);
}

void placeCurrentBlock() {
  incrementStatistic(ingameScene->coloredVAO[statisticsNumbersIndex],
                     getCurrentBlock()->next);
  addCurrentBlockToGridVAO(ingameScene->vao[gridBlocksIndex]);
  int *linesCleared = checkLines();

  createFuhtramino(getCurrentBlock()->next);
  updateNextBoxVAO(getCurrentBlock(), ingameScene->vao[nextBoxIndex]);

  if (!isBlockPositionValid(getCurrentBlock())) {
    // Game Over
    gameState->gameOver = true;
  }

  gameState->score += gameState->pushdownPointCount;
  gameState->pushdownPointCount = 0;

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

    gameState->score += calculateScore(moreLinesCleared, getCurrentLevel());

    gameState->lineCount += moreLinesCleared;

    playSfx(moreLinesCleared < 4 ? SOUND_EFFECT_CLEAR_LINE
                                 : SOUND_EFFECT_FUHTRIS);

    updateNumberVAO(lineNumberVAO, gameState->lineCount);
    disableFallingBlockVAO(ingameScene->vao[fallingBlockIndex]);
    refreshGridBlocksVAO(ingameScene->vao[gridBlocksIndex]);

    renderLineClearAnimation(lineIndices, moreLinesCleared, ingameWindow);

    if (gameState->lineCount >= gameState->nextLevelIncrease) {
      levelUp();
      gameState->nextLevelIncrease += 10;
    }
  } else {
    playSfx(SOUND_EFFECT_PLACE);
    free(linesCleared);
  }

  updateNumberVAO(scoreNumberVAO, gameState->score);
}
void moveX(int dx) {
  moveFuhtramino(getCurrentBlock(), dx, 0);
  playSfx(SOUND_EFFECT_MOVE);
  gameState->updateFallingBlock = true;
}

void moveY(int dy) {
  moveFuhtramino(getCurrentBlock(), 0, dy);
  gameState->updateFallingBlock = true;
}

void processInput() {
  if (glfwGetKey(ingameWindow, GLFW_KEY_LEFT) == GLFW_PRESS) {
    if (!movementState->leftPressed && !movementState->entryDelayActive) {
      if (isLeftClear(getCurrentBlock())) {
        moveX(-1);
      }
      movementState->leftPressed = true;
      movementState->leftPressTime = glfwGetTime();
    } else if (!movementState->leftDasActive) {
      const double currentTime = glfwGetTime();
      if (currentTime - movementState->leftPressTime >= DAS_DELAY ||
          movementState->entryDelayActive || !isLeftClear(getCurrentBlock())) {
        movementState->leftDasActive = true;
        movementState->leftPressTime = currentTime;
      }
    }

    if (movementState->leftDasActive && !movementState->entryDelayActive) {
      if ((glfwGetTime() - movementState->leftPressTime >= DAS_BETWEEN) &&
          isLeftClear(getCurrentBlock())) {
        moveX(-1);
        movementState->leftPressTime = glfwGetTime();
      }
    }
  } else {
    movementState->leftPressed = false;
    movementState->leftDasActive = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    if (!movementState->rightPressed && !movementState->entryDelayActive) {
      if (isRightClear(getCurrentBlock())) {
        moveX(1);
      }
      movementState->rightPressed = true;
      movementState->rightPressTime = glfwGetTime();
    } else if (!movementState->rightDasActive) {
      const double currentTime = glfwGetTime();
      if (currentTime - movementState->rightPressTime >= DAS_DELAY ||
          movementState->entryDelayActive || !isRightClear(getCurrentBlock())) {
        movementState->rightDasActive = true;
        movementState->rightPressTime = currentTime;
      }
    }

    if (movementState->rightDasActive && !movementState->entryDelayActive) {
      if ((glfwGetTime() - movementState->rightPressTime >= DAS_BETWEEN) &&
          isRightClear(getCurrentBlock())) {
        moveX(1);
        movementState->rightPressTime =
            glfwGetTime(); // reset the time for the next shift
      }
    }
  } else {
    movementState->rightPressed = false;
    movementState->rightDasActive = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_DOWN) == GLFW_PRESS) {
    if (!movementState->softDropActive && !movementState->disableSoftDrop &&
        isDownClear(getCurrentBlock())) {
      moveY(1);
      movementState->softDropActive = true;
      movementState->softDropPressTime = glfwGetTime();
      gameState->pushdownPointCount++;

    } else if (glfwGetTime() - movementState->softDropPressTime >=
                   SOFT_DROP_DELAY &&
               isDownClear(getCurrentBlock()) &&
               !movementState->disableSoftDrop) {
      moveY(1);
      movementState->softDropPressTime = glfwGetTime();
      gameState->pushdownPointCount++;
    } else if (!isDownClear(getCurrentBlock()) &&
               !movementState->entryDelayActive) {
      gameState->placeBlockNext = true;
      movementState->entryDelayActivationTime = glfwGetTime();

      movementState->entryDelayActive = true;
      gameState->updateFallingBlock = true;
      movementState->disableSoftDrop =
          true; // disable soft drop until the block is placed
    }
  } else {
    movementState->softDropActive = false;
    movementState->disableSoftDrop = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_X) == GLFW_PRESS) {
    // Rotate the block clockwise
    if (!movementState->turnLeftPressed && canRotateRight(getCurrentBlock()) &&
        !movementState->entryDelayActive) {
      turnFuhtraminoLeft(getCurrentBlock());
      gameState->updateFallingBlock = true;
      movementState->turnLeftPressed = true;
      playSfx(SOUND_EFFECT_ROTATE);
    }
  } else {
    movementState->turnLeftPressed = false;
  }

  if (glfwGetKey(ingameWindow, GLFW_KEY_Z) == GLFW_PRESS) {
    // Rotate the block counter-clockwise
    if (!movementState->turnRightPressed && canRotateLeft(getCurrentBlock()) &&
        !movementState->entryDelayActive) {
      turnFuhtraminoRight(getCurrentBlock());
      gameState->updateFallingBlock = true;
      movementState->turnRightPressed = true;
      playSfx(SOUND_EFFECT_ROTATE);
    }
  } else {
    movementState->turnRightPressed = false;
  }
}