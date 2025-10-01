#include "fallingblock.h"
#include "block.h"

#include "../../gfx/bo.h"
#include "../../gfx/texture.h"
#include "../../logic/fuhtramino.h"
#include "../../logic/grid.h"
#include "../../logic/level.h"
#include "../../logic/random.h"
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

struct BO *vertexBuffer;

void updateCurrentBlockVAO();

struct VAO *createFallingBlockVAO() {

  float *quadVertices = getCurrentBlockVertices();

  unsigned int *quadIndices = malloc(6 * 4 * sizeof(unsigned int));
  // quad 1
  quadIndices[0] = 0;
  quadIndices[1] = 1;
  quadIndices[2] = 3;

  quadIndices[3] = 1;
  quadIndices[4] = 2;
  quadIndices[5] = 3;

  // quad 2
  quadIndices[6] = 4;
  quadIndices[7] = 5;
  quadIndices[8] = 7;

  quadIndices[9] = 5;
  quadIndices[10] = 6;
  quadIndices[11] = 7;

  // quad 3
  quadIndices[12] = 8;
  quadIndices[13] = 9;
  quadIndices[14] = 11;

  quadIndices[15] = 9;
  quadIndices[16] = 10;
  quadIndices[17] = 11;

  // quad 4
  quadIndices[18] = 12;
  quadIndices[19] = 13;
  quadIndices[20] = 15;

  quadIndices[21] = 13;
  quadIndices[22] = 14;
  quadIndices[23] = 15;

  vertexBuffer = createBO(VERTEX_BUFFER, true);

  initBOData(vertexBuffer, quadVertices, FALLING_VERTEX_BUFFER_SIZE);

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);

  initBOData(indexBuffer, quadIndices, (size_t)(6 * 4 * sizeof(unsigned int)));

  struct VAO *vao = createVAO();

  // vertexattributes

  bindVAO(vao);

  glEnableVertexAttribArray(0); // Position attribute
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1); // Texture coordinate attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  initVAO(vao, vertexBuffer, indexBuffer, getBlockTextureAtlas(),
          (size_t)6 * 4);

  glBindVertexArray(0);

  free(quadIndices);
  free(quadVertices);

  return vao;
}

void updateFallingBlockVAO() {
  float *quadVertices = getCurrentBlockVertices();

  updateBOData(vertexBuffer, quadVertices, FALLING_VERTEX_BUFFER_SIZE);

  free(quadVertices);
}

void destroyFallingBlockBuffer() {
  if (vertexBuffer != NULL) {
    destroyBO(vertexBuffer);
    vertexBuffer = NULL;
  }
}

void disableFallingBlockVAO(struct VAO *vao) {
  vao->indexCount = 0;
}

void enableFallingBlockVAO(struct VAO *vao) {
  vao->indexCount = 6 * 4; // 6 indices per quad, 4 quads
}