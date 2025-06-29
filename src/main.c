#include <stdio.h>
#include <stdbool.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "grid.c"
#include "block.c"

const char* vertexShaderSource = "#version 330 core\n"
  "layout (location = 0) in vec3 aPos;\n"
  "void main()\n"
  "{\n"
  "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
  "}\0";

const char* fragmentShaderSource = "#version 330 core\n"
  "out vec4 FragColor;\n"
  "void main()\n"
  "{\n"
  "   FragColor = vec4(0.5f, 0.5f, 0.5f, 1.0f);\n"
  "}\n\0";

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

void framebuffer_size_callback(GLFWwindow* window, int width, int height);

void processInput(GLFWwindow* window);

void checkShaderCompilation(unsigned int shader, const char* type);

int main(void) {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow* window = glfwCreateWindow(800, 600, "fuhtris", NULL, NULL);

  if (!window) {
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    printf("did NOT initialize glad");
    return -1;
  }

  glViewport(0, 0, 800, 600);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);


  const unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
  glCompileShader(vertexShader);

  // fragment shader
  const unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
  glCompileShader(fragmentShader);


  // link shaders
  const unsigned int shaderProgram = glCreateProgram();
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);

  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  initiateGridVertices();
  initiateGridIndices();

  initGridContents();

  initTextureShaderProgram();

  checkShaderCompilation(shaderProgram, "PROGRAM");
  checkShaderCompilation(blockShaderProgram, "PROGRAM");

  double fallTime = glfwGetTime();

  while (!glfwWindowShouldClose(window)) {
    if (glfwGetTime() - fallTime >= 0.5f) {
      // every 0.5 seconds, move the block down
      if (currentY < GRID_HEIGHT - 2) {
        currentY++;
      }

      fallTime = glfwGetTime();
    }

    processInput(window);

    if (!isDownClear(currentX, currentY)) {
      addBlockPositionToGrid(currentX, currentY);
      newBlock();
    }

    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    checkLines();

    drawGrid(shaderProgram);
    drawBlocks();

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();

  free(gridContents);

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
      if (isLeftClear(currentX, currentY)) {
        // Only move left if the left position is clear
        currentX--;
      }
      leftPressed = true;
      leftPressTime = glfwGetTime();
    } else if (!leftDasActive) {
      const double currentTime = glfwGetTime();
      if (currentTime - leftPressTime >= 0.267f) {
        // 200 ms delay to activate the delayed auto shift
        leftDasActive = true;
        leftPressTime = currentTime;
      }
    }

    if (leftDasActive) {
      if ((glfwGetTime() - leftPressTime >= 0.133f) && isLeftClear(currentX, currentY)) {
        currentX--;
        leftPressTime = glfwGetTime(); // reset the time for the next shift
      }
    }
  } else {
    leftPressed = false;
    leftDasActive = false;
  }

  if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    if (!rightPressed) {
      if (isRightClear(currentX, currentY)) {
        // Only move right if the right position is clear
        currentX++;
      }
      rightPressed = true;
      rightPressTime = glfwGetTime();
    } else if (!rightDasActive) {
      const double currentTime = glfwGetTime();
      if (currentTime - rightPressTime >= 0.267f) {
        // 200 ms delay to activate the delayed auto shift
        rightDasActive = true;
        rightPressTime = currentTime;
      }
    }

    if (rightDasActive) {
      if ((glfwGetTime() - rightPressTime >= 0.133f) && isRightClear(currentX, currentY)) {
        currentX++;
        rightPressTime = glfwGetTime(); // reset the time for the next shift
      }
    }
  } else {
    rightPressed = false;
    rightDasActive = false;
  }

  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    if (!softDropActive) {
      currentY++;
      softDropActive = true;
      softDropPressTime = glfwGetTime();
    } else if (glfwGetTime() - softDropPressTime >= softDropDelay) {
      // If the soft drop is active and the delay has passed, move down
      currentY++;
      softDropPressTime = glfwGetTime(); // reset the time for the next drop
    }
  } else {
    softDropActive = false;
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
