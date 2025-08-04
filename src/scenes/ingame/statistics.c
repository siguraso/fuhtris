#include "statistics.h"

#include "../../gfx/texture.h"
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

int counts[7] = {0, 0, 0, 0, 0, 0, 0}; // corresponding to their enum values

struct TextureAtlas *statisticsBlockTexture = NULL;

// the red color of the stat numbers
float redCharColor[] = {181.0f / 255.0f, 48.0f / 255.0f, 32.0f / 255.0f};

struct VAO *createStatisticsNumberVAO(unsigned int firstBlockType) {
  struct VAO *vao = createVAO();

  counts[firstBlockType]++;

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
    snprintf(text, sizeof(text), "%0*d", 3, counts[i]);

    float *vertices = getColoredTextVertices(
        text, startX, startY, DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT,
        DEFAULT_CHAR_SPACING, redCharColor[0], redCharColor[1],
        redCharColor[2]);

    updateBODataFromOffset(vao->vertexBuffer, vertices, PIECE_NUMBER_STRIDE,
                           offset);

    free(vertices);
  }

  // add header
  const float *headerVertices = getColoredTextVertices(
      "STATISTICS", X_STATS_START, Y_STATS_START, STATS_HEADER_WIDTH,
      STATS_HEADER_HEIGHT, 0.0015f, 1.0f, 1.0f, 1.0f);

  updateBODataFromOffset(vao->vertexBuffer, headerVertices,
                         STATISTICS_HEADER_SIZE, 7 * (PIECE_NUMBER_STRIDE));

  bindVAO(vao);

  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float),
                        (void *)(4 * sizeof(float)));

  glBindVertexArray(0);

  return vao;
}

void incrementStatistic(struct VAO *vao, FuhType type) {
  int currentType;

  switch (type) {
  case BLOCK_TYPE_T:
    counts[BLOCK_TYPE_T]++;
    currentType = counts[BLOCK_TYPE_T];
    break;
  case BLOCK_TYPE_J:
    counts[BLOCK_TYPE_J]++;
    currentType = counts[BLOCK_TYPE_J];
    break;
  case BLOCK_TYPE_Z:
    counts[BLOCK_TYPE_Z]++;
    currentType = counts[BLOCK_TYPE_Z];
    break;
  case BLOCK_TYPE_O:
    counts[BLOCK_TYPE_O]++;
    currentType = counts[BLOCK_TYPE_O];
    break;
  case BLOCK_TYPE_S:
    counts[BLOCK_TYPE_S]++;
    currentType = counts[BLOCK_TYPE_S];
    break;
  case BLOCK_TYPE_L:
    counts[BLOCK_TYPE_L]++;
    currentType = counts[BLOCK_TYPE_L];
    break;
  case BLOCK_TYPE_I:
    counts[BLOCK_TYPE_I]++;
    currentType = counts[BLOCK_TYPE_I];
    break;
  }

  char text[4];
  snprintf(text, sizeof(text), "%0*d", 3, currentType);

  const float startX = NUMBER_X_START;
  const float startY = NUMBER_Y_START - type * Y_STRIDE;

  float *vertices = getColoredTextVertices(
      text, startX, startY, DEFAULT_CHAR_WIDTH, DEFAULT_CHAR_HEIGHT,
      DEFAULT_CHAR_SPACING, redCharColor[0], redCharColor[1], redCharColor[2]);

  const size_t offset = type * (PIECE_NUMBER_STRIDE);

  updateBODataFromOffset(vao->vertexBuffer, vertices, PIECE_NUMBER_STRIDE,
                         offset);

  free(vertices);
}

void loadStatisticsBlockTextureAtlas() {
  if (statisticsBlockTexture == NULL) {
    int rows = 1;
    int cols = 10;
    int spriteWidth = 23;
    int spriteHeight = 104;

    statisticsBlockTexture =
        createTextureAtlas("src/resources/textures/statistics.png", rows, cols,
                           spriteWidth, spriteHeight, 0, 0);
  }
}

float *getStatisticsBlockVertices(unsigned int level) {
  float *vertices = malloc(16 * sizeof(float));

  float *textureCoords =
      calculateTextureCoords(statisticsBlockTexture, level % 10);

  vertices[0] = STATS_BLOCK_START_X;
  vertices[1] = STATS_BLOCK_START_Y;
  vertices[2] = textureCoords[0];
  vertices[3] = textureCoords[1];

  vertices[4] = STATS_BLOCK_START_X + STATS_BLOCK_WIDTH;
  vertices[5] = STATS_BLOCK_START_Y;
  vertices[6] = textureCoords[2];
  vertices[7] = textureCoords[1];

  vertices[8] = STATS_BLOCK_START_X + STATS_BLOCK_WIDTH;
  vertices[9] = STATS_BLOCK_START_Y - STATS_BLOCK_HEIGHT;
  vertices[10] = textureCoords[2];
  vertices[11] = textureCoords[3];

  vertices[12] = STATS_BLOCK_START_X;
  vertices[13] = STATS_BLOCK_START_Y - STATS_BLOCK_HEIGHT;
  vertices[14] = textureCoords[0];
  vertices[15] = textureCoords[3];

  free(textureCoords);

  return vertices;
}

struct VAO *createStatisticsBlockVAO() {
  struct VAO *vao = createVAO();
  struct BO *vertexBuffer = createBO(VERTEX_BUFFER, true);
  initBOData(vertexBuffer, NULL, 16 * sizeof(float));

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  unsigned int indices[] = {0, 1, 2, 0, 2, 3};
  initBOData(indexBuffer, indices, sizeof(indices));

  initVAO(vao, vertexBuffer, indexBuffer, statisticsBlockTexture, 6);

  bindVAO(vao);

  glEnableVertexAttribArray(0); // Position attribute
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1); // Texture coordinate attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  glBindVertexArray(0);

  return vao;
}

void updateStatisticsBlockVAO(struct VAO *vao, unsigned int level) {
  float *vertices = getStatisticsBlockVertices(level);

  updateBOData(vao->vertexBuffer, vertices, 16 * sizeof(float));

  free(vertices);
}

void destroyStatisticsBlockTextureAtlas() {
  destroyTextureAtlas(statisticsBlockTexture);
}