#include "gridblocks.h"
#include "../gfx/bo.h"
#include "../logic/grid.h"
#include "block.h"
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

size_t vertexMemoryInUse = 0;
size_t indexMemoryInUse = 0;
size_t blocksPlaced = 0;

struct BO *gridVertexBuffer;
struct BO *gridIndexBuffer;

struct VAO *createGridBlocksVAO() {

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
  destroyBO(gridIndexBuffer);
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