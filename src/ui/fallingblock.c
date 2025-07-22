#include "fallingblock.h"
#include "block.h"

#include "../gfx/bo.h"
#include "../gfx/texture.h"
#include "../logic/fuhtramino.h"
#include "../logic/grid.h"
#include "../logic/level.h"
#include "../logic/random.h"
#include <glad/glad.h>
#include <stdlib.h>

struct BO *vertexBuffer;
struct TextureAtlas *textureAtlas;

float *getBlockCurrentBlockVertices();

struct VAO *createFallingBlockVAO() {

  float *quadVertices = getBlockCurrentBlockVertices();

  unsigned int *quadIndices = malloc(6 * sizeof(unsigned int));
  quadIndices[0] = 0;
  quadIndices[1] = 1;
  quadIndices[2] = 3;

  quadIndices[3] = 1;
  quadIndices[4] = 2;
  quadIndices[5] = 3;

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  initBOData(indexBuffer, quadIndices, 6 * sizeof(unsigned int));

  vertexBuffer = createBO(VERTEX_BUFFER, true);
  initBOData(vertexBuffer, quadVertices, FALLING_VERTEX_BUFFER_SIZE);

  struct VAO *vao = createVAO();

  initVAO(vao, vertexBuffer, indexBuffer, textureAtlas, (size_t)6);

  // vertexattributes

  bindVAO(vao);

  glEnableVertexAttribArray(0); // Position attribute
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1); // Texture coordinate attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  free(quadIndices);
  free(quadVertices);
  free(indexBuffer);

  return vao;
}

void updateFallingBlockVAO(struct VAO *vao) {
  updateBOData(vertexBuffer, getBlockCurrentBlockVertices(),
               FALLING_VERTEX_BUFFER_SIZE);
}

float *getBlockCurrentBlockVertices() {
  float *fallingBlockPositions = malloc(8 * sizeof(float));

  float *quadVertices = malloc(FALLING_VERTEX_BUFFER_SIZE);

  fallingBlockPositions[0] = getCurrentBlock()->x1;
  fallingBlockPositions[1] = getCurrentBlock()->y1;

  fallingBlockPositions[2] = getCurrentBlock()->x2;
  fallingBlockPositions[3] = getCurrentBlock()->y2;

  fallingBlockPositions[4] = getCurrentBlock()->x3;
  fallingBlockPositions[5] = getCurrentBlock()->y3;

  fallingBlockPositions[6] = getCurrentBlock()->x4;
  fallingBlockPositions[7] = getCurrentBlock()->y4;

  float *textureCoords = calculateTextureCoords(getBlockTextureAtlas(),
                                                getCurrentBlock()->textureType +
                                                    getCurrentLevel() % 10);

  unsigned int index = 0;

  for (int i = 0; i < 8; i += 2) {
    const float blockXPos =
        GRID_START_X + fallingBlockPositions[i] * TILE_WIDTH;
    const float blockYPos =
        GRID_START_Y - fallingBlockPositions[i + 1] * TILE_HEIGHT;

    quadVertices[index++] = blockXPos + TILE_WIDTH;
    quadVertices[index++] = blockYPos;
    quadVertices[index++] = textureCoords[2];
    quadVertices[index++] = textureCoords[1];

    quadVertices[index++] = blockXPos + TILE_WIDTH;
    quadVertices[index++] = blockYPos - TILE_HEIGHT;
    quadVertices[index++] = textureCoords[2];
    quadVertices[index++] = textureCoords[3];

    quadVertices[index++] = blockXPos;
    quadVertices[index++] = blockYPos - TILE_HEIGHT;
    quadVertices[index++] = textureCoords[0];
    quadVertices[index++] = textureCoords[3];

    quadVertices[index++] = blockXPos;
    quadVertices[index++] = blockYPos;
    quadVertices[index++] = textureCoords[0];
    quadVertices[index++] = textureCoords[1];
  }

  free(fallingBlockPositions);

  return quadVertices;
}

void destroyFallingBlockBuffer() {
  free(vertexBuffer);
  vertexBuffer = NULL;
}

/*
#define STB_IMAGE_IMPLEMENTATION

#include "../logic/fuhtramino.h"
#include "../logic/grid.h"
#include "fallingblock.h"
#include "nextbox.h"
#include <glad/glad.h>
#include <stdlib.h>

fuhtramino *currentBlock;

void initFuhtramino() {
  currentBlock = createFirstFuhtramino();
}

void newFuhtramino() {
  const int next = currentBlock->next;

  free(currentBlock);

  currentBlock = createFuhtramino(next);
  assignNextBoxVertices(currentBlock);
}

void drawBlocks(const int shaderProgram, const unsigned int blockTexture) {
  int blockCount = 0;

  for (int i = 0; i < GRID_BYTE_SIZE / sizeof(unsigned int); i++) {
    if (gridContents[i] == 1) {
      blockCount++;
    }
  }

  int *blockPositions = malloc(blockCount * sizeof(int));

  int added = 0;

  for (int i = 0; i < GRID_BYTE_SIZE / sizeof(unsigned int); i++) {
    if (gridContents[i] == 1) {
      blockPositions[added] = i;
      added++;
    }
  }

  // Allocate memory for quad vertices
  // Each block will have 4 vertices, and each vertex has 3 position coordinates
  // and 2 texture coordinates, as well as 20 vertices for the quad that is the
  // block that is falling :)
  float *quadVertices = malloc((blockCount * 16 + 16 * 4) * sizeof(float));

  // Allocate memory for quad indices
  // Each block will have 6 indices (2 triangles * 3 vertices), and we add 6 for
  // the quad that is the block that is falling :)
  unsigned int *quadIndices = malloc((blockCount * 6 + 6 * 4) * sizeof(int));

  int index = 0;
  int indicesIndex = 0;

  int baseIndicesIndex = 0;

  for (int i = 0; i < blockCount; i++) {
    const int blockPosition = blockPositions[i];
    const int blockX = blockPosition % (GRID_WIDTH - 1);
    const int blockY = blockPosition / (GRID_WIDTH - 1);

    // Calculate the position of the block
    const float blockXPos = GRID_START_X + blockX * TILE_WIDTH;
    const float blockYPos = GRID_START_Y - blockY * TILE_HEIGHT;

    // Define quad vertices with texture coordinates for each block
    quadVertices[index++] = blockXPos + TILE_WIDTH; // top right x
    quadVertices[index++] = blockYPos;              // top right y
    quadVertices[index++] = 1.0f;                   // texture coord u
    quadVertices[index++] = 0.0f;                   // texture coord v

    quadVertices[index++] = blockXPos + TILE_WIDTH;  // bottom right x
    quadVertices[index++] = blockYPos - TILE_HEIGHT; // bottom right y
    quadVertices[index++] = 1.0f;                    // texture coords
    quadVertices[index++] = 1.0f;

    quadVertices[index++] = blockXPos;               // bottom left x
    quadVertices[index++] = blockYPos - TILE_HEIGHT; // bottom left y
    quadVertices[index++] = 0.0f;                    // texture coords
    quadVertices[index++] = 1.0f;

    quadVertices[index++] = blockXPos; // top left x
    quadVertices[index++] = blockYPos; // top left y
    quadVertices[index++] = 0.0f;      // texture coords
    quadVertices[index++] = 0.0f;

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

  int *fallingBlockPositions = malloc(8 * sizeof(int));

  fallingBlockPositions[0] = currentBlock->x1;
  fallingBlockPositions[1] = currentBlock->y1;

  fallingBlockPositions[2] = currentBlock->x2;
  fallingBlockPositions[3] = currentBlock->y2;

  fallingBlockPositions[4] = currentBlock->x3;
  fallingBlockPositions[5] = currentBlock->y3;

  fallingBlockPositions[6] = currentBlock->x4;
  fallingBlockPositions[7] = currentBlock->y4;

  for (int i = 0; i < 8; i += 2) {
    const float blockXPos =
        GRID_START_X + fallingBlockPositions[i] * TILE_WIDTH;
    const float blockYPos =
        GRID_START_Y - fallingBlockPositions[i + 1] * TILE_HEIGHT;

    // Define quad vertices with texture coordinates for the falling block
    quadVertices[index++] = blockXPos + TILE_WIDTH; // top right x
    quadVertices[index++] = blockYPos;              // top right y
    quadVertices[index++] = 1.0f;                   // texture coord u - FIXED
    quadVertices[index++] = 0.0f;                   // texture coord v - FIXED

    quadVertices[index++] = blockXPos + TILE_WIDTH;  // bottom right x
    quadVertices[index++] = blockYPos - TILE_HEIGHT; // bottom right y
    quadVertices[index++] = 1.0f;                    // texture coord u
    quadVertices[index++] = 1.0f;                    // texture coord v

    quadVertices[index++] = blockXPos;               // bottom left x
    quadVertices[index++] = blockYPos - TILE_HEIGHT; // bottom left y
    quadVertices[index++] = 0.0f;                    // texture coord u - FIXED
    quadVertices[index++] = 1.0f;                    // texture coord v - FIXED

    quadVertices[index++] = blockXPos; // top left x
    quadVertices[index++] = blockYPos; // top left y
    quadVertices[index++] = 0.0f;      // texture coord u
    quadVertices[index++] = 0.0f;      // texture coord v

    // Define indices for the two triangles of the falling block's quad
    baseIndicesIndex =
        blockCount * 4 +
        (i / 2) * 4; // Calculate base index for the falling block

    // first triangle
    quadIndices[indicesIndex++] = baseIndicesIndex;     // top right
    quadIndices[indicesIndex++] = baseIndicesIndex + 1; // bottom right
    quadIndices[indicesIndex++] = baseIndicesIndex + 3; // top left

    // second triangle
    quadIndices[indicesIndex++] = baseIndicesIndex + 1; // bottom right
    quadIndices[indicesIndex++] = baseIndicesIndex + 2; // bottom left
    quadIndices[indicesIndex++] = baseIndicesIndex + 3; // top
  }
  // calculate the size of the
  const size_t quadSize = sizeof(float) * index; // total size of quad vertices
  const size_t indicesSize =
      sizeof(unsigned int) * indicesIndex; // total size of quad indices

  // Generate and bind VAO, VBO, and EBO
  unsigned int VAO, VBO, EBO;
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);

  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, quadSize, quadVertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesSize, quadIndices,
               GL_STATIC_DRAW);

  // Set vertex attribute pointers
  // position attribute
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  // texture coord attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);
  // Bind the texture
  glUseProgram(shaderProgram);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, blockTexture);
  glUniform1i(glGetUniformLocation(shaderProgram, "ourTexture"), 0);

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
*/