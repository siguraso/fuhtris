#include <stdio.h>
#include <stdbool.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "gfx/block.c"
#include "gfx/shaders/shader.c"
#include "gfx/texture.c"
#include "gfx/backdrop.c"
#include "gfx/text.c"
#include "logic/level.c"

#define DAS_BETWEEN (6.0f / 60.0f) // 6 frames at 60 FPS
#define DAS_DELAY (16.0f / 60.0f) // 16 frames at 60 FPS

bool polygonMode = false;

double leftPressTime;
bool leftPressed = false;
bool leftDasActive = false;

double rightPressTime;
bool rightPressed = false;
bool rightDasActive = false;

float softDropDelay = 0.033f;
double softDropPressTime;
bool softDropActive = false;

bool turnLeftPressed = false;
bool turnRightPressed = false;

int lineCount;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);

void processInput(GLFWwindow* window);


void checkShaderCompilation(unsigned int shader, const char* type);

int main(void) {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow* window = glfwCreateWindow(1024, 768, "fuhtris", NULL, NULL);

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
    "/Users/sigurdandris/dev/CLionProjects/fuhtris/src/gfx/shaders/block.vert",
    "/Users/sigurdandris/dev/CLionProjects/fuhtris/src/gfx/shaders/block.frag");

  // initialize textures
  const unsigned int backgroundTexture = getTexture(blockShaderProgram,
                                                    "/Users/sigurdandris/dev/CLionProjects/fuhtris/src/gfx/resources/textures/ingame_backdrop.jpg");

  const unsigned int blockTexture = getTexture(blockShaderProgram,
                                               "/Users/sigurdandris/dev/CLionProjects/fuhtris/src/gfx/resources/textures/block.jpg");

  const unsigned int textTexture = getTexture(blockShaderProgram,
                                              "/Users/sigurdandris/dev/CLionProjects/fuhtris/src/gfx/resources/textures/font_map.png");

  // initialization
  initGridContents();
  initRandom();
  initFuhtramino();
  initBackdropVertices();
  createTextVAO("NEXT", 0.505f, 0.13f, 0.051f, 0.07f, 0.01f);
  assignNextBoxVertices(currentBlock);

  setDropTime(0);

  checkShaderCompilation(blockShaderProgram, "PROGRAM");


  // set the blend function for transparency
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


  double fallTime = glfwGetTime();

  while (!glfwWindowShouldClose(window)) {
    if (glfwGetTime() - fallTime >= dropTime) {
      // check id the current block can move down, if not add it to the grid and spawn a new block
      if (!isDownClear(currentBlock)) {
        addBlockPositionsToGrid(currentBlock);
        lineCount += checkLines();
        newFuhtramino();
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

    drawText(blockShaderProgram, textTexture);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();

  free(gridContents);
  free(currentBlock);

  return 0;
}

void framebuffer_size_callback(GLFWwindow* window, const int width, const int height) {
  glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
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
      if ((glfwGetTime() - leftPressTime >= DAS_BETWEEN) && isLeftClear(currentBlock)) {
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
      if ((glfwGetTime() - rightPressTime >= DAS_BETWEEN) && isRightClear(currentBlock)) {
        moveFuhtramino(currentBlock, 1, 0);
        rightPressTime = glfwGetTime(); // reset the time for the next shift
      }
    }
  } else {
    rightPressed = false;
    rightDasActive = false;
  }

  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    if (!softDropActive && isDownClear(currentBlock)) {
      moveFuhtramino(currentBlock, 0, 1);
      softDropActive = true;
      softDropPressTime = glfwGetTime();
    } else if (glfwGetTime() - softDropPressTime >= softDropDelay && isDownClear(currentBlock)) {
      // If the soft drop is active and the delay has passed, move down, reset the time for the
      // next drop, and check if the block can still move down
      moveFuhtramino(currentBlock, 0, 1);
      softDropPressTime = glfwGetTime();

      if (!isDownClear(currentBlock)) {
        addBlockPositionsToGrid(currentBlock);
        checkLines();
        newFuhtramino();
      }
    }
  } else {
    softDropActive = false;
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

void checkShaderCompilation(const unsigned int shader, const char* type) {
  int success;
  char infoLog[512];
  if (strcmp(type, "PROGRAM") == 0) {
    glGetProgramiv(shader, GL_LINK_STATUS, &success);
    if (!success) {
      glGetProgramInfoLog(shader, 512, NULL, infoLog);
    }
  } else {
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
      glGetShaderInfoLog(shader, 512, NULL, infoLog);
    }
  }
}
