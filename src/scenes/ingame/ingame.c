#include <glad/glad.h>

#include "../../elements/backdrop.h"
#include "../../elements/text.h"
#include "../../gfx/renderer.h"
#include "../../gfx/texture.h"
#include "../../gfx/vao.h"
#include "../../logic/fuhtramino.h"
#include "../../logic/grid.h"
#include "../../logic/level.h"
#include "../../logic/score.h"
#include "../scene.h"
#include "block.h"
#include "fallingblock.h"
#include "gridblocks.h"
#include "nextbox.h"
#include <GLFW/glfw3.h>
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

struct textVAO *scoreNumberVAO;
struct textVAO *lineNumberVAO;
struct textVAO *levelNumberVAO;

struct Scene *scene;

void placeCurrentBlock();

void processInput(GLFWwindow *window);

int initIngameScene() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window = glfwCreateWindow(1024, 768, "fuhtris", NULL, NULL);

  if (!window) {
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    printf("did NOT initialize glad");
    return -1;
  }

  // fix the framebuffer so that the app does not render in the bottom left
  // corner
  int framebufferWidth, framebufferHeight;
  glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
  glViewport(0, 0, framebufferWidth, framebufferHeight);

  // initiatizations
  initRenderer();
  initGridContents();
  createFirstBlock();
  setGameLevel(5);

  // load needed textures
  loadTextAtlas();
  loadBackdrop();
  loadBlockTextureAtlas();

  // create vaos

  struct VAO *backdropVAO = createBackdropVAO();

  // text vaos
  float width = 0.051f;
  float height = 0.07f;
  float charSpacing = 0.01f;

  float nextStartX = 0.505f;
  float nextStartY = 0.13f;
  struct textVAO *nextVAO = createTextVAO("NEXT", nextStartX, nextStartY, width,
                                          height, charSpacing, false);

  float linesStartX = -0.25f;
  float linesStartY = 0.805f;
  struct textVAO *linesVAO = createTextVAO("LINES", linesStartX, linesStartY,
                                           width, height, charSpacing, false);

  float scoreTextStartX = 0.505f;
  float scoreTextStartY = 0.55f;
  struct textVAO *scoreTextVAO =
      createTextVAO("SCORE", scoreTextStartX, scoreTextStartY, width, height,
                    charSpacing, false);

  float levelTextStartX = 0.505f;
  float levelTextStartY = -0.325f;
  struct textVAO *levelTextVAO =
      createTextVAO("LEVEL", levelTextStartX, levelTextStartY, width, height,
                    charSpacing, false);

  float typeTextStartX = -0.81f;
  float typeTextStartY = 0.737f;
  struct textVAO *typeTextVAO =
      createTextVAO("A-TYPE", typeTextStartX, typeTextStartY, width, height,
                    charSpacing, false);

  // dynamics
  struct VAO *fallingBlockVAO = createFallingBlockVAO();

  // dynamic text
  float scoreNumberStartY = scoreTextStartY - height - 0.025f;
  scoreNumberVAO = createNumberVAO(6, score, scoreTextStartX, scoreNumberStartY,
                                   width, height, charSpacing, true);

  float lineCountStartX = linesStartX + 0.45f;
  lineNumberVAO = createNumberVAO(3, lineCount, lineCountStartX, linesStartY,
                                  width, height, charSpacing, true);

  float levelNumberStartY = levelTextStartY - height - 0.01f;
  float levelNumberStartX = levelTextStartX + 2 * width + 2 * charSpacing;
  levelNumberVAO =
      createNumberVAO(2, getCurrentLevel(), levelNumberStartX,
                      levelNumberStartY, width, height, charSpacing, true);

  struct VAO *gridBlocksVAO = createGridBlocksVAO();

  struct VAO *nextBoxVAO = createNextBoxVAO();
  updateNextBoxVAO(getCurrentBlock(), nextBoxVAO);

  scene = createScene(12);
  // in the correct order so that the backdrop is rendered first

  addVAOToScene(scene, backdropVAO);
  // text
  addVAOToScene(scene, nextVAO->vao);
  addVAOToScene(scene, linesVAO->vao);
  addVAOToScene(scene, scoreTextVAO->vao);
  addVAOToScene(scene, levelTextVAO->vao);
  addVAOToScene(scene, scoreNumberVAO->vao);
  addVAOToScene(scene, lineNumberVAO->vao);
  addVAOToScene(scene, levelNumberVAO->vao);
  addVAOToScene(scene, typeTextVAO->vao);
  //   block
  addVAOToScene(scene, fallingBlockVAO);
  fallingBlockIndex = scene->currentVAOIndex - 1;
  addVAOToScene(scene, gridBlocksVAO);
  gridBlocksIndex = scene->currentVAOIndex - 1;
  addVAOToScene(scene, nextBoxVAO);
  nextBoxIndex = scene->currentVAOIndex - 1;
  // test if this shit works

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

    renderScene(scene);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();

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

  return 0;
}

void placeCurrentBlock() {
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
    if (!turnLeftPressed) {
      turnFuhtraminoLeft(getCurrentBlock());
      updateFallingBlockVAO();
      turnLeftPressed = true;
    }
  } else {
    turnLeftPressed = false;
  }

  if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
    // Rotate the block counter-clockwise
    if (!turnRightPressed) {
      turnFuhtraminoRight(getCurrentBlock());
      updateFallingBlockVAO();
      turnRightPressed = true;
    }
  } else {
    turnRightPressed = false;
  }
}