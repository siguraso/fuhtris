#include "statistics.h"

#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

int tCount = 0;
int jCount = 0;
int zCount = 0;
int oCount = 0;
int sCount = 0;
int lCount = 0;
int iCount = 0;

struct VAO *createStatisticsNumberVAO() {
  struct VAO *vao = createVAO();

  float *dummyVertices = calloc(
      (PIECE_NUMBER_STRIDE) * 7 + (STATISTICS_HEADER_SIZE), sizeof(float));

  unsigned int *indices = malloc((TOTAL_CHARS) * 6 * sizeof(unsigned int));

  for (int i = 0; i < (TOTAL_CHARS); i++) {
    indices[i * 6 + 0] = i * 4 + 0;
    indices[i * 6 + 1] = i * 4 + 1;
    indices[i * 6 + 2] = i * 4 + 2;
    indices[i * 6 + 3] = i * 4 + 0;
    indices[i * 6 + 4] = i * 4 + 2;
    indices[i * 6 + 5] = i * 4 + 3;
  }

  struct BO *vertexBuffer = createBO(VERTEX_BUFFER, true);
  initBOData(vertexBuffer, dummyVertices,
             (PIECE_NUMBER_STRIDE) * 7 + (STATISTICS_HEADER_SIZE));

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  initBOData(indexBuffer, indices, (TOTAL_CHARS) * 6 * sizeof(unsigned int));

  initVAO(vao, vertexBuffer, indexBuffer, getTextAtlas(), (TOTAL_CHARS) * 6);

  free(dummyVertices);
  free(indices);

  // create the text vertices

  for (int i = 0; i < 7; i++) {
    const size_t offset = i * (PIECE_NUMBER_STRIDE);
    const float startX = NUMBER_X_START;
    const float startY = NUMBER_Y_START - i * Y_STRIDE;

    char text[4];
    snprintf(text, sizeof(text), "%0*d", 3, 0);

    float *vertices =
        getTextVertices(text, startX, startY, DEFAULT_CHAR_WIDTH,
                        DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING);

    updateBODataFromOffset(vao->vertexBuffer, vertices, PIECE_NUMBER_STRIDE,
                           offset);

    free(vertices);
  }

  // add header
  const float *headerVertices =
      getTextVertices("STATISTICS", X_STATS_START, Y_STATS_START,
                      STATS_HEADER_WIDTH, STATS_HEADER_HEIGHT, 0.0015f);

  updateBODataFromOffset(vao->vertexBuffer, headerVertices,
                         STATISTICS_HEADER_SIZE, 7 * (PIECE_NUMBER_STRIDE));

  bindVAO(vao);

  glEnableVertexAttribArray(0); // Position attribute
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1); // Texture coordinate attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  glBindVertexArray(0);

  return vao;
}

void incrementStatistic(struct VAO *vao, FuhType type) {
  int currentType;

  switch (type) {
  case BLOCK_TYPE_T:
    tCount++;
    currentType = tCount;
    break;
  case BLOCK_TYPE_J:
    jCount++;
    currentType = jCount;
    break;
  case BLOCK_TYPE_Z:
    zCount++;
    currentType = zCount;
    break;
  case BLOCK_TYPE_O:
    oCount++;
    currentType = oCount;
    break;
  case BLOCK_TYPE_S:
    sCount++;
    currentType = sCount;
    break;
  case BLOCK_TYPE_L:
    lCount++;
    currentType = lCount;
    break;
  case BLOCK_TYPE_I:
    iCount++;
    currentType = iCount;
    break;
  }

  char text[4];
  snprintf(text, sizeof(text), "%0*d", 3, currentType);

  const float startX = NUMBER_X_START;
  const float startY = NUMBER_Y_START - type * Y_STRIDE;

  float *vertices = getTextVertices(text, startX, startY, DEFAULT_CHAR_WIDTH,
                                    DEFAULT_CHAR_HEIGHT, DEFAULT_CHAR_SPACING);

  const size_t offset = type * (PIECE_NUMBER_STRIDE);

  updateBODataFromOffset(vao->vertexBuffer, vertices, PIECE_NUMBER_STRIDE,
                         offset);

  free(vertices);
}