#include "gridblocks.h"
#include "../../gfx/bo.h"
#include "../../gfx/texture.h"
#include "../../gfx/vao.h"
#include "../../logic/grid.h"
#include "../../logic/level.h"
#include "block.h"
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

size_t vertexMemoryInUse;
size_t indexMemoryInUse;
size_t blocksPlaced;

struct BO *gridVertexBuffer;
struct BO *gridIndexBuffer;

struct VAO *createGridBlocksVAO() {

  vertexMemoryInUse = 0;
  indexMemoryInUse = 0;
  blocksPlaced = 0;

  struct VAO *vao = createVAO();

  float *dummyVertices = malloc(MAX_VERTEX_BUFFER_SIZE);
  unsigned int *dummyIndices = malloc(MAX_INDEX_BUFFER_SIZE);

  gridVertexBuffer = createBO(VERTEX_BUFFER, true);
  initBOData(gridVertexBuffer, dummyVertices, MAX_VERTEX_BUFFER_SIZE);

  gridIndexBuffer = createBO(INDEX_BUFFER, true);
  initBOData(gridIndexBuffer, dummyIndices, MAX_INDEX_BUFFER_SIZE);

  initVAO(vao, gridVertexBuffer, gridIndexBuffer, getBlockTextureAtlas(), 0);

  bindVAO(vao);

  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  glBindVertexArray(0);

  free(dummyVertices);
  free(dummyIndices);

  return vao;
}

void destroyGridBlocksVAO() {
  destroyBO(gridVertexBuffer);
  gridVertexBuffer = NULL;

  destroyBO(gridIndexBuffer);
  gridIndexBuffer = NULL;
}

void addCurrentBlockToGridVAO(struct VAO *vao) {
  float *quadVertices = getCurrentBlockVertices();

  unsigned int *quadIndices = malloc(6 * 4 * sizeof(unsigned int));

  for (int i = 0; i < 4; i++) {
    // Calculate base vertex index for this quad
    unsigned int baseVertex = blocksPlaced * 4;

    // First triangle
    quadIndices[0 + i * 6] = baseVertex + 0;
    quadIndices[1 + i * 6] = baseVertex + 1;
    quadIndices[2 + i * 6] = baseVertex + 3;

    // Second triangle
    quadIndices[3 + i * 6] = baseVertex + 1;
    quadIndices[4 + i * 6] = baseVertex + 2;
    quadIndices[5 + i * 6] = baseVertex + 3;

    blocksPlaced++;

    printf("ADDAD\n");
  }

  bindVAO(vao);

  updateBODataFromOffset(gridVertexBuffer, quadVertices,
                         4 * 4 * 4 * sizeof(float), vertexMemoryInUse);

  updateBODataFromOffset(gridIndexBuffer, quadIndices,
                         6 * 4 * sizeof(unsigned int), indexMemoryInUse);

  vertexMemoryInUse += 4 * 4 * 4 * sizeof(float);
  indexMemoryInUse += 6 * 4 * sizeof(unsigned int);

  free(quadIndices);
  free(quadVertices);

  incrementVAOIndexCount(vao, 6 * 4);

  glBindVertexArray(0);
}

void refreshGridBlocksVAO(struct VAO *vao) {
  vertexMemoryInUse = 0;
  indexMemoryInUse = 0;
  blocksPlaced = 0;

  unsigned int *gridContents = getGridContents();

  int blockCount = 0;

  for (int i = 0; i < GRID_BYTE_SIZE / sizeof(unsigned int); i++) {
    if (gridContents[i] > 0) {
      blockCount++;
    }
  }

  int *blockPositions = malloc(blockCount * sizeof(int));

  for (int i = 0; i < GRID_BYTE_SIZE / sizeof(unsigned int); i++) {
    if (gridContents[i] > 0) {
      blockPositions[blocksPlaced] = i;
      blocksPlaced++;
    }
  }

  float *quadVertices = malloc(blockCount * 4 * 4 * sizeof(float));

  unsigned int *quadIndices = malloc(blockCount * 6 * sizeof(unsigned int));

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

    int textureStartPos = (getCurrentLevel() % 10) * 4;

    float *textureCoords = calculateTextureCoords(getBlockTextureAtlas(),
                                                  gridContents[blockPosition] -
                                                      1 + textureStartPos);

    // Define quad vertices with texture coordinates for each block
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

    baseIndicesIndex = i * 4;

    quadIndices[i * 6] = baseIndicesIndex;
    quadIndices[i * 6 + 1] = baseIndicesIndex + 1;
    quadIndices[i * 6 + 2] = baseIndicesIndex + 3;

    quadIndices[i * 6 + 3] = baseIndicesIndex + 1;
    quadIndices[i * 6 + 4] = baseIndicesIndex + 2;
    quadIndices[i * 6 + 5] = baseIndicesIndex + 3;

    indicesIndex += 6;

    free(textureCoords);
  }

  size_t quadSize = sizeof(float) * index;
  size_t indicesSize = sizeof(unsigned int) * indicesIndex;

  bindVAO(vao);

  // set the bo data
  updateBOData(gridVertexBuffer, quadVertices, quadSize);
  updateBOData(gridIndexBuffer, quadIndices, indicesSize);

  setVAOIndexCount(vao, blockCount * 6);
  vertexMemoryInUse = quadSize;
  indexMemoryInUse = indicesSize;
  blocksPlaced = blockCount;

  free(blockPositions);
  free(quadVertices);
  free(quadIndices);
}