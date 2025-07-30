// test if this shit works
#include <glad/glad.h>

#include "gfx/renderer.h"
#include "gfx/scene.h"
#include "gfx/texture.h"
#include "gfx/vao.h"
#include "logic/fuhtramino.h"
#include "logic/grid.h"
#include "logic/level.h"
#include "logic/score.h"
#include "ui/backdrop.h"
#include "ui/block.h"
#include "ui/fallingblock.h"
#include "ui/gridblocks.h"
#include "ui/nextbox.h"
#include "ui/text.h"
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

int main(void) {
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

  scene = createScene(11);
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
  //   block
  addVAOToScene(scene, fallingBlockVAO);
  fallingBlockIndex = scene->currentVAOIndex - 1;
  addVAOToScene(scene, gridBlocksVAO);
  gridBlocksIndex = scene->currentVAOIndex - 1;
  addVAOToScene(scene, nextBoxVAO);
  nextBoxIndex = scene->currentVAOIndex - 1;

  double lastDropTime = glfwGetTime();

  while (!glfwWindowShouldClose(window)) {
    if (glfwGetTime() - lastDropTime >= getDropTime()) {
      if (!isDownClear(getCurrentBlock())) {
        placeCurrentBlock();
      } else {
        enableFallingBlockVAO(&scene->vao[fallingBlockIndex]);
        moveFuhtramino(getCurrentBlock(), 0, 1);
      }
      updateFallingBlockVAO();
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

  if (linesCleared > 0) {
    score += calculateScore(linesCleared, getCurrentLevel());
    lineCount += linesCleared;
    updateNumberVAO(scoreNumberVAO, score);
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
    } else if (glfwGetTime() - softDropPressTime >= SOFT_DROP_DELAY &&
               isDownClear(getCurrentBlock()) && !disableSoftDrop) {
      // If the soft drop is active and the delay has passed, move down, reset
      // the time for the next drop, and check if the block can still move down
      moveCurrentBlock(0, 1);
      softDropPressTime = glfwGetTime();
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

/*
#include <glad/glad.h>

#include "logic/fuhtramino.h"
#include "logic/grid.h"
#include "logic/level.h"
#include "logic/random.h"
#include "logic/score.h"
#include "ui/backdrop.h"
#include "ui/block.h"
#include "ui/nextbox.h"
#include "ui/shaders/shader.h"
#include "ui/text.h"
#include "ui/texture.h"
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DAS_BETWEEN (6.0f / 60.0f)     // 6 frames at 60 FPS
#define DAS_DELAY (16.0f / 60.0f)      // 16 frames at 60 FPS
#define SOFT_DROP_DELAY (2.0f / 60.0f) // 1 frame at 60 FPS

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

int lineCount = 0;
int score = 0;

unsigned int scoreVAO, lineCountVAO;

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

void processInput(GLFWwindow *window);

void checkShaderCompilation(unsigned int shader, const char *type);

void placeCurrentBlock();

int main(void) {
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

  glViewport(0, 0, 1200, 995);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  const int blockShaderProgram = createShaderProgram(
      "src/ui/shaders/block.vert", "src/ui/shaders/block.frag");

  // initialize textures
  const unsigned int backgroundTexture = getTexture(
      blockShaderProgram, "src/ui/resources/textures/ingame_backdrop.jpg");

  const unsigned int blockTexture =
      getTexture(blockShaderProgram, "src/ui/resources/textures/block.jpg");

  const unsigned int textTexture =
      getTexture(blockShaderProgram, "src/ui/resources/textures/font_map.png");

  // initialization
  initGridContents();
  initRandom();
  initFuhtramino();
  initBackdropVertices();

  // constant text VAOs
  const unsigned int nextVAO =
      createTextVAO("NEXT", 0.505f, 0.13f, 0.051f, 0.07f, 0.01f);
  const unsigned int linesVAO =
      createTextVAO("LINES", -0.25f, 0.805f, 0.051f, 0.07f, 0.01f);
  const unsigned int scoreTextVAO =
      createTextVAO("SCORE", 0.5f, 0.55f, 0.051f, 0.07f, 0.01f);

  // non constant text VAOs
  lineCountVAO =
      createNumberVAO(3, lineCount, 0.2f, 0.805f, 0.051f, 0.07f, 0.01f);

  scoreVAO = createNumberVAO(6, score, 0.5f, 0.47f, 0.051f, 0.07f, 0.01f);

  assignNextBoxVertices(currentBlock);

  setDropTime(0);

  checkShaderCompilation(blockShaderProgram, "PROGRAM");

  // set the blend function for transparency
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  double fallTime = glfwGetTime();

  while (!glfwWindowShouldClose(window)) {
    if (glfwGetTime() - fallTime >= dropTime) {
      // check id the current block can move down, if not add it to the grid and
      // spawn a new block
      if (!isDownClear(currentBlock)) {
        placeCurrentBlock();
      } else {
        moveFuhtramino(currentBlock, 0, 1);
      }

      fallTime = glfwGetTime();
    }

    processInput(window);

    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    drawBackdrop(blockShaderProgram, backgroundTexture);

    drawBlocks(blockShaderProgram, blockTexture);

    drawNextBoxBlock(blockShaderProgram, blockTexture);

    drawText(blockShaderProgram, textTexture, nextVAO, 4);
    drawText(blockShaderProgram, textTexture, linesVAO, 5);
    drawText(blockShaderProgram, textTexture, lineCountVAO, 3);
    drawText(blockShaderProgram, textTexture, scoreTextVAO, 5);
    drawText(blockShaderProgram, textTexture, scoreVAO, 6);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();

  free(gridContents);
  free(currentBlock);

  return 0;
}

void framebuffer_size_callback(GLFWwindow *window, const int width,
                               const int height) {
  glViewport(0, 0, width, height);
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
      if (isLeftClear(currentBlock)) {
        // Only move left if the left position is clear
        moveFuhtramino(currentBlock, -1, 0);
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
          isLeftClear(currentBlock)) {
        moveFuhtramino(currentBlock, -1, 0);
        leftPressTime = glfwGetTime(); // reset the time for the next shift
      }
    }
  } else {
    leftPressed = false;
    leftDasActive = false;
  }

  if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    if (!rightPressed) {
      if (isRightClear(currentBlock)) {
        // Only move right if the right position is clear
        moveFuhtramino(currentBlock, 1, 0);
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
          isRightClear(currentBlock)) {
        moveFuhtramino(currentBlock, 1, 0);
        rightPressTime = glfwGetTime(); // reset the time for the next shift
      }
    }
  } else {
    rightPressed = false;
    rightDasActive = false;
  }

  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    if (!softDropActive && !disableSoftDrop && isDownClear(currentBlock)) {
      moveFuhtramino(currentBlock, 0, 1);
      softDropActive = true;
      softDropPressTime = glfwGetTime();
    } else if (glfwGetTime() - softDropPressTime >= SOFT_DROP_DELAY &&
               isDownClear(currentBlock) && !disableSoftDrop) {
      // If the soft drop is active and the delay has passed, move down, reset
      // the time for the next drop, and check if the block can still move down
      moveFuhtramino(currentBlock, 0, 1);
      softDropPressTime = glfwGetTime();
    } else if (!isDownClear(currentBlock)) {
      disableSoftDrop = true;
      placeCurrentBlock();
    }
  } else {
    softDropActive = false;
    disableSoftDrop = false; // Reset the disable soft drop flag
  }

  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
    moveFuhtramino(currentBlock, 0, -1);
  }

  if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
    // Rotate the block clockwise
    if (!turnLeftPressed) {
      turnFuhtraminoLeft(currentBlock);
      turnLeftPressed = true;
    }
  } else {
    turnLeftPressed = false;
  }

  if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
    // Rotate the block counter-clockwise
    if (!turnRightPressed) {
      turnFuhtraminoRight(currentBlock);
      turnRightPressed = true;
    }
  } else {
    turnRightPressed = false;
  }
}

void placeCurrentBlock() {
  addBlockPositionsToGrid(currentBlock);
  lineCount += checkLines(&score, currentLevel);
  lineCountVAO =
      createNumberVAO(3, lineCount, 0.2f, 0.805f, 0.051f, 0.07f, 0.01f);
  scoreVAO = createNumberVAO(6, score, 0.5f, 0.47f, 0.051f, 0.07f, 0.01f);
  setDropTime(lineCount / 10); // decrease drop time every 10
  newFuhtramino();
}

void updateScore(int linesCleared) {
  calculateScore(linesCleared, &score, currentLevel);
}
  */