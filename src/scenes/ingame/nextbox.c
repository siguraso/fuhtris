#include "nextbox.h"

#include "../../gfx/bo.h"
#include "../../gfx/texture.h"
#include "../../logic/grid.h"
#include "../../logic/level.h"
#include "block.h"
#include <glad/glad.h>
#include <stdlib.h>

#define NEXT_BOX_START_X_I 0.495f

#define NEXT_BOX_START_X (0.495f + (1.0f / 2.0f * TILE_WIDTH))
#define NEXT_BOX_START_Y 0.0f

struct VAO *createNextBoxVAO() {
  struct VAO *vao = createVAO();

  struct BO *vertexBuffer = createBO(INDEX_BUFFER, true);
  float *dummyVertices = malloc(16 * 4 * sizeof(float));
  initBOData(vertexBuffer, dummyVertices, 16 * 4 * sizeof(float));

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  unsigned int *indices = malloc(6 * 4 * sizeof(unsigned int));

  for (int i = 0; i < 4; i++) {
    indices[i * 6 + 0] = i * 4 + 0;
    indices[i * 6 + 1] = i * 4 + 1;
    indices[i * 6 + 2] = i * 4 + 2;
    indices[i * 6 + 3] = i * 4 + 2;
    indices[i * 6 + 4] = i * 4 + 3;
    indices[i * 6 + 5] = i * 4 + 0;
  }

  initBOData(indexBuffer, indices, 6 * 4 * sizeof(unsigned int));

  initVAO(vao, vertexBuffer, indexBuffer, getBlockTextureAtlas(), 6 * 4);

  bindVAO(vao);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  glBindVertexArray(0);

  free(dummyVertices);
  free(indices);

  return vao;
}

void updateNextBoxVAO(const fuhtramino *block, struct VAO *vao) {

  // all positions of the block in the next box and the texture type
  unsigned int *blockPositions = malloc(5 * sizeof(unsigned int));

  switch (block->next) {
  case BLOCK_TYPE_I:
    blockPositions[0] = 0;
    blockPositions[1] = 1;
    blockPositions[2] = 2;
    blockPositions[3] = 3;
    blockPositions[4] = TEXTURE_T_O_I;

    break;

  case BLOCK_TYPE_O:
    blockPositions[0] = 1;
    blockPositions[1] = 2;
    blockPositions[2] = 5;
    blockPositions[3] = 6;
    blockPositions[4] = TEXTURE_T_O_I;

    break;

  case BLOCK_TYPE_T:
    blockPositions[0] = 0;
    blockPositions[1] = 1;
    blockPositions[2] = 2;
    blockPositions[3] = 4;
    blockPositions[4] = TEXTURE_T_O_I;

    break;

  case BLOCK_TYPE_L:
    blockPositions[0] = 0;
    blockPositions[1] = 1;
    blockPositions[2] = 2;
    blockPositions[3] = 3;
    blockPositions[4] = TEXTURE_Z_L;

    break;

  case BLOCK_TYPE_J:
    blockPositions[0] = 0;
    blockPositions[1] = 1;
    blockPositions[2] = 2;
    blockPositions[3] = 5;
    blockPositions[4] = TEXTURE_S_J;

    break;

  case BLOCK_TYPE_S:
    blockPositions[0] = 1;
    blockPositions[1] = 2;
    blockPositions[2] = 3;
    blockPositions[3] = 4;
    blockPositions[4] = TEXTURE_S_J;

    break;

  default: // BLOCK_TYPE_Z
    blockPositions[0] = 0;
    blockPositions[1] = 1;
    blockPositions[2] = 4;
    blockPositions[3] = 5;
    blockPositions[4] = TEXTURE_Z_L;

    break;
  }

  float *quadVertices = malloc(16 * 4 * sizeof(float));

  int textureStartPos = (getCurrentLevel() % 10) * 4;

  float *textureCoords = calculateTextureCoords(
      getBlockTextureAtlas(), blockPositions[4] - 1 + textureStartPos);

  if (block->next == BLOCK_TYPE_I || block->next == BLOCK_TYPE_O) {
    // I and O piece has a different start position
    for (int i = 0; i < 4; i++) {
      const float blockXPos =
          NEXT_BOX_START_X_I + (blockPositions[i] % 4) * TILE_WIDTH;
      const float blockYPos =
          block->next == BLOCK_TYPE_I
              ? NEXT_BOX_START_Y -
                    ((int)(blockPositions[i] / 4)) * TILE_HEIGHT - 0.025f
              : NEXT_BOX_START_Y - ((int)(blockPositions[i] / 4)) * TILE_HEIGHT;

      // Define quad vertices with texture coordinates for the I piece
      quadVertices[i * 16 + 0] = blockXPos + TILE_WIDTH;
      quadVertices[i * 16 + 1] = blockYPos;
      quadVertices[i * 16 + 2] = textureCoords[2];
      quadVertices[i * 16 + 3] = textureCoords[1];

      quadVertices[i * 16 + 4] = blockXPos + TILE_WIDTH;
      quadVertices[i * 16 + 5] = blockYPos - TILE_HEIGHT;
      quadVertices[i * 16 + 6] = textureCoords[2];
      quadVertices[i * 16 + 7] = textureCoords[3];

      quadVertices[i * 16 + 8] = blockXPos;
      quadVertices[i * 16 + 9] = blockYPos - TILE_HEIGHT;
      quadVertices[i * 16 + 10] = textureCoords[0];
      quadVertices[i * 16 + 11] = textureCoords[3];

      quadVertices[i * 16 + 12] = blockXPos;
      quadVertices[i * 16 + 13] = blockYPos;
      quadVertices[i * 16 + 14] = textureCoords[0];
      quadVertices[i * 16 + 15] = textureCoords[1];
    }
  } else {
    for (int i = 0; i < 4; i++) {
      const float blockXPos =
          NEXT_BOX_START_X + (blockPositions[i] % 3) * TILE_WIDTH;
      const float blockYPos =
          NEXT_BOX_START_Y - ((int)(blockPositions[i] / 3)) * TILE_HEIGHT;

      // Define quad vertices with texture coordinates for the I piece
      quadVertices[i * 16 + 0] = blockXPos + TILE_WIDTH;
      quadVertices[i * 16 + 1] = blockYPos;
      quadVertices[i * 16 + 2] = textureCoords[2];
      quadVertices[i * 16 + 3] = textureCoords[1];

      quadVertices[i * 16 + 4] = blockXPos + TILE_WIDTH;
      quadVertices[i * 16 + 5] = blockYPos - TILE_HEIGHT;
      quadVertices[i * 16 + 6] = textureCoords[2];
      quadVertices[i * 16 + 7] = textureCoords[3];

      quadVertices[i * 16 + 8] = blockXPos;
      quadVertices[i * 16 + 9] = blockYPos - TILE_HEIGHT;
      quadVertices[i * 16 + 10] = textureCoords[0];
      quadVertices[i * 16 + 11] = textureCoords[3];

      quadVertices[i * 16 + 12] = blockXPos;
      quadVertices[i * 16 + 13] = blockYPos;
      quadVertices[i * 16 + 14] = textureCoords[0];
      quadVertices[i * 16 + 15] = textureCoords[1];
    }
  }

  updateBOData(vao->vertexBuffer, quadVertices, 16 * 4 * sizeof(float));

  free(quadVertices);
  free(blockPositions);
  free(textureCoords);
}