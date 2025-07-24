#include "backdrop.h"

#include "../gfx/bo.h"
#include "../gfx/texture.h"
#include <glad/glad.h>
#include <stdlib.h>

// remove
#include <stdio.h>

struct TextureAtlas *backdropTextureAtlas;

void loadBackdrop() {
  int rows = 1;
  int cols = 1;
  int spriteWidth = 256;
  int spriteHeight = 240;

  backdropTextureAtlas =
      createTextureAtlas("src/resources/textures/ingame_backdrop.jpg", rows,
                         cols, spriteWidth, spriteHeight, 0, 0);
}

struct VAO *createBackdropVAO() {

  float *vertices = malloc(4 * 4 * sizeof(float));
  unsigned int *indices = malloc(6 * sizeof(unsigned int));

  float *textureCoords = calculateTextureCoords(backdropTextureAtlas, 0);

  vertices[0] = -1.0f;
  vertices[1] = 1.0f;
  vertices[2] = textureCoords[0];
  vertices[3] = textureCoords[1];

  vertices[4] = 1.0f;
  vertices[5] = 1.0f;
  vertices[6] = textureCoords[2];
  vertices[7] = textureCoords[1];

  vertices[8] = 1.0f;
  vertices[9] = -1.0f;
  vertices[10] = textureCoords[2];
  vertices[11] = textureCoords[3];

  vertices[12] = -1.0f;
  vertices[13] = -1.0f;
  vertices[14] = textureCoords[0];
  vertices[15] = textureCoords[3];

  // indices
  indices[0] = 0;
  indices[1] = 1;
  indices[2] = 3;

  indices[3] = 1;
  indices[4] = 2;
  indices[5] = 3;

  struct VAO *vao;

  struct BO *bo = createBO(VERTEX_BUFFER, false);
  initBOData(bo, vertices, sizeof(float) * 4 * 4);

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  initBOData(indexBuffer, indices, sizeof(unsigned int) * 6);

  vao = createVAO();

  bindVAO(vao);

  // attribute pointers
  glEnableVertexAttribArray(0); // position
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1); // texture coords
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  initVAO(vao, bo, indexBuffer, backdropTextureAtlas, 6);

  glBindVertexArray(0);

  free(vertices);
  free(indices);
  free(textureCoords);
  // Don't free bo and indexBuffer here - they're still needed by the VAO!
  // They should be freed when the VAO is destroyed

  return vao;
}

void destroyBackdrop() {
  destroyTextureAtlas(backdropTextureAtlas);
  backdropTextureAtlas = NULL;
}
