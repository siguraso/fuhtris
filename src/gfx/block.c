#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <glad/glad.h>
#include "../logic/grid.c"
#include "../logic/fuhtramino.c"

#define startPosX -0.36f
#define startPosY 0.75f


unsigned int textureId;
unsigned int blockShaderProgram;

fuhtramino* currentBlock;

const char* blockVertexShaderSource = "#version 330 core\n"
  "layout (location = 0) in vec3 Pos;\n"
  "layout (location = 1) in vec2 aTexCoord;\n"
  "out vec2 TexCoord;\n"
  "void main() { \n"
  " gl_Position = vec4(Pos, 1.0); \n"
  " TexCoord = aTexCoord;\n"
  "}\0\n";

const char* blockFragmentShaderSource = "#version 330 core\n"
  "out vec4 AssColor;\n"
  "in vec2 TexCoord;\n"
  "uniform sampler2D ourTexture;\n"
  "void main() {\n"
  " AssColor = texture(ourTexture, TexCoord);\n"
  "}\0\n";

void loadTexture() {
  glGenTextures(1, &textureId);
  glBindTexture(GL_TEXTURE_2D, textureId);

  // Set texture parameters
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  // Load image
  int width, height, nrChannels;
  unsigned char* data = stbi_load(
    "/Users/sigurdandris/dev/CLionProjects/fuhtris/src/resources/textures/placeholder.jpg",
    &width, &height, &nrChannels, 0);
  if (data) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  }
  stbi_image_free(data);

  glUseProgram(blockShaderProgram);
  glUniform1i(glGetUniformLocation(blockShaderProgram, "ourTexture"), 0);
}

void initFuhtramino() {
  currentBlock = createFuhtramino();
}

void newFuhtramino() {
  free(currentBlock);

  currentBlock = createFuhtramino();
}


void initTextureShaderProgram() {
  const unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &blockVertexShaderSource, NULL);
  glCompileShader(vertexShader);

  const unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &blockFragmentShaderSource, NULL);
  glCompileShader(fragmentShader);

  blockShaderProgram = glCreateProgram();
  glAttachShader(blockShaderProgram, vertexShader);
  glAttachShader(blockShaderProgram, fragmentShader);

  glLinkProgram(blockShaderProgram);

  // Clean up shaders after linking
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  // Load texture
  loadTexture();
}

void drawBlocks() {
  int blockCount = 0;

  for (int i = 0; i < GRID_BYTE_SIZE / sizeof(unsigned int); i++) {
    if (gridContents[i] == 1) {
      blockCount++;
    }
  }


  int* blockPositions = malloc(blockCount * sizeof(int));

  int added = 0;

  for (int i = 0; i < GRID_BYTE_SIZE / sizeof(unsigned int); i++) {
    if (gridContents[i] == 1) {
      blockPositions[added] = i;
      added++;
    }
  }

  // Allocate memory for quad vertices
  // Each block will have 4 vertices, and each vertex has 3 position coordinates and 2 texture
  // coordinates, as well as 20 vertices for the quad that is the block that is falling :)
  float* quadVertices = malloc((blockCount * 20 + 20 * 4) * sizeof(float));

  // Allocate memory for quad indices
  // Each block will have 6 indices (2 triangles * 3 vertices), and we add 6 for the quad that
  // is the block that is falling :)
  unsigned int* quadIndices = malloc((blockCount * 6 + 6 * 4) * sizeof(int));

  int index = 0;
  int indicesIndex = 0;

  int baseIndicesIndex = 0;

  for (int i = 0; i < blockCount; i++) {
    const int blockPosition = blockPositions[i];
    const int blockX = blockPosition % (GRID_WIDTH - 1);
    const int blockY = blockPosition / (GRID_WIDTH - 1);


    // Calculate the position of the block
    const float blockXPos = startPosX + blockX * TILE_WIDTH;
    const float blockYPos = startPosY - blockY * TILE_HEIGHT;

    // Define quad vertices with texture coordinates for each block
    quadVertices[index++] = blockXPos + TILE_WIDTH; // top right x
    quadVertices[index++] = blockYPos; // top right y
    quadVertices[index++] = 0.0f; // z
    quadVertices[index++] = 1.0f; // texture coord u
    quadVertices[index++] = 1.0f; // texture coord v

    quadVertices[index++] = blockXPos + TILE_WIDTH; // bottom right x
    quadVertices[index++] = blockYPos - TILE_HEIGHT; // bottom right y
    quadVertices[index++] = 0.0f; // z
    quadVertices[index++] = 1.0f; // texture coords
    quadVertices[index++] = 0.0f;

    quadVertices[index++] = blockXPos; // bottom left x
    quadVertices[index++] = blockYPos - TILE_HEIGHT; // bottom left y
    quadVertices[index++] = 0.0f; // z
    quadVertices[index++] = 0.0f; // texture coords
    quadVertices[index++] = 0.0f;

    quadVertices[index++] = blockXPos; // top left x
    quadVertices[index++] = blockYPos; // top left y
    quadVertices[index++] = 0.0f; // z
    quadVertices[index++] = 0.0f; // texture coords
    quadVertices[index++] = 1.0f;

    // Define indices for the two triangles of the current block's quad
    baseIndicesIndex = i * 4;

    quadIndices[i * 6] = baseIndicesIndex;
    quadIndices[i * 6 + 1] = baseIndicesIndex + 1;
    quadIndices[i * 6 + 2] = baseIndicesIndex + 3; // First triangle

    quadIndices[i * 6 + 3] = baseIndicesIndex + 1;
    quadIndices[i * 6 + 4] = baseIndicesIndex + 2;
    quadIndices[i * 6 + 5] = baseIndicesIndex + 3; // Second triangle

    indicesIndex += 6; // Update indices index for later use
  }

  int* fallingBlockPositions = malloc(8 * sizeof(int));

  fallingBlockPositions[0] = currentBlock->x1;
  fallingBlockPositions[1] = currentBlock->y1;

  fallingBlockPositions[2] = currentBlock->x2;
  fallingBlockPositions[3] = currentBlock->y2;

  fallingBlockPositions[4] = currentBlock->x3;
  fallingBlockPositions[5] = currentBlock->y3;

  fallingBlockPositions[6] = currentBlock->x4;
  fallingBlockPositions[7] = currentBlock->y4;

  for (int i = 0; i < 8; i += 2) {
    // Calculate the position of the falling block
    const float blockXPos = startPosX + fallingBlockPositions[i] * TILE_WIDTH;
    const float blockYPos = startPosY - fallingBlockPositions[i + 1] * TILE_HEIGHT;

    // Define quad vertices with texture coordinates for the falling block
    quadVertices[index++] = blockXPos + TILE_WIDTH; // top right x
    quadVertices[index++] = blockYPos; // top right y
    quadVertices[index++] = 0.0f; // z
    quadVertices[index++] = 1.0f; // texture coord u
    quadVertices[index++] = 1.0f; // texture coord v

    quadVertices[index++] = blockXPos + TILE_WIDTH; // bottom right x
    quadVertices[index++] = blockYPos - TILE_HEIGHT; // bottom right y
    quadVertices[index++] = 0.0f; // z
    quadVertices[index++] = 1.0f; // texture coord u
    quadVertices[index++] = 0.0f; // texture coord v

    quadVertices[index++] = blockXPos; // bottom left x
    quadVertices[index++] = blockYPos - TILE_HEIGHT; // bottom left y
    quadVertices[index++] = 0.0f; // z
    quadVertices[index++] = 0.0f; // texture coord u
    quadVertices[index++] = 0.0f; // texture coord v

    quadVertices[index++] = blockXPos; // top left x
    quadVertices[index++] = blockYPos; // top left y
    quadVertices[index++] = 0.0f; // z
    quadVertices[index++] = 0.0f; // texture coord u
    quadVertices[index++] = 1.0f; // texture coord v

    // Define indices for the two triangles of the falling block's quad
    baseIndicesIndex = blockCount * 4 + (i / 2) * 4; // Calculate base index for the falling block

    // first triangle
    quadIndices[indicesIndex++] = baseIndicesIndex; // top right
    quadIndices[indicesIndex++] = baseIndicesIndex + 1; // bottom right
    quadIndices[indicesIndex++] = baseIndicesIndex + 3; // top left

    // second triangle
    quadIndices[indicesIndex++] = baseIndicesIndex + 1; // bottom right
    quadIndices[indicesIndex++] = baseIndicesIndex + 2; // bottom left
    quadIndices[indicesIndex++] = baseIndicesIndex + 3; // top
  }

  // calculate the size of the
  const size_t quadSize = sizeof(float) * index; // total size of quad vertices
  const size_t indicesSize = sizeof(unsigned int) * indicesIndex; // total size of quad indices

  // Generate and bind VAO, VBO, and EBO
  unsigned int VAO, VBO, EBO;
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);

  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, quadSize, quadVertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesSize, quadIndices, GL_STATIC_DRAW);

  // Set vertex attribute pointers
  // position attribute
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);
  // texture coord attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);
  // Bind the texture
  glUseProgram(blockShaderProgram);
  glBindTexture(GL_TEXTURE_2D, textureId);
  glBindVertexArray(VAO);

  // Draw the quad
  glDrawElements(GL_TRIANGLES, blockCount * 6 + 36, GL_UNSIGNED_INT, 0);

  // Unbind VAO
  glBindVertexArray(0);

  // Clean up (optional, if not reused)
  glDeleteBuffers(1, &VBO);
  glDeleteBuffers(1, &EBO);
  glDeleteVertexArrays(1, &VAO);

  free(blockPositions);
  free(quadIndices);
  free(quadVertices);
  free(fallingBlockPositions);
}