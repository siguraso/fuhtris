#include "block.h"

#include "../logic/fuhtramino.h"
#include "../logic/grid.h"
#include "../logic/level.h"
#include <stdio.h>
#include <stdlib.h>

struct TextureAtlas *textureAtlas;

void loadBlockTextureAtlas() {
  int rows = 10;
  int cols = 3;
  int spriteWidth = 16;
  int spriteHeight = 16;

  textureAtlas =
      createTextureAtlas("src/resources/textures/block_atlas.png", cols, rows,
                         spriteWidth, spriteHeight, 0, 0);
}

struct TextureAtlas *getBlockTextureAtlas() {
  return textureAtlas;
}

void createFirstBlock() {
  createFirstFuhtramino();
}

float *getCurrentBlockVertices() {
  fuhtramino *currentBlock = getCurrentBlock();
  if (currentBlock == NULL) {
    printf("Error: getCurrentBlock returned NULL in getCurrentBlockVertices\n");
    return NULL;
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

  printf("currentblock x1: %d, y1: %d\n", currentBlock->x1, currentBlock->y1);

  float *textureCoords = calculateTextureCoords(getBlockTextureAtlas(),
                                                currentBlock->textureType - 1 +
                                                    getCurrentLevel() % 10);

  if (textureCoords == NULL) {
    printf("Error: calculateTextureCoords returned NULL in "
           "getCurrentBlockVertices\n");
    free(fallingBlockPositions);
    return NULL;
  }

  unsigned int index = 0;

  float *quadVertices = malloc(
      4 * 4 * 4 *
      sizeof(float)); // 4 vertices per block, 4 floats per vertex (x, y, u, v)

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

    printf("quad pos x: %f, y: %f, u: %f, v: %f\n", blockXPos, blockYPos,
           textureCoords[0], textureCoords[1]);
  }

  free(fallingBlockPositions);
  free(textureCoords);

  return quadVertices;
}

void destroyBlockTextureAtlas() {
  destroyTextureAtlas(textureAtlas);
  textureAtlas = NULL;
}