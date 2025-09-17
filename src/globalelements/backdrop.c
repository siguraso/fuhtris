#include "backdrop.h"

#include "../gfx/bo.h"
#include "../gfx/texture.h"
#include <glad/glad.h>
#include <stdlib.h>

struct TextureAtlas *backdropTextureAtlas;

struct VAO *backdropVAO;

void loadBackdrop() {
  int rows = 1;
  int cols = 2;
  int spriteWidth = 256;
  int spriteHeight = 240;

  backdropTextureAtlas =
      createTextureAtlas("src/resources/textures/backdrop.jpg", rows, cols,
                         spriteWidth, spriteHeight, 0, 0);
}

void createBackdropVAO() {

  unsigned int *indices = malloc(sizeof(float) * 6);

  // indices
  indices[0] = 0;
  indices[1] = 1;
  indices[2] = 3;

  indices[3] = 1;
  indices[4] = 2;
  indices[5] = 3;

  backdropVAO = createVAO();

  struct BO *indexBuffer = createBO(INDEX_BUFFER, true);
  initBOData(indexBuffer, indices, sizeof(unsigned int) * 6);

  struct BO *vbo = createBO(VERTEX_BUFFER, true);
  initBOData(vbo, NULL, sizeof(float) * 16);

  bindVAO(backdropVAO);

  // attribute pointers
  glEnableVertexAttribArray(0); // position
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1); // texture coords
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  initVAO(backdropVAO, vbo, indexBuffer, backdropTextureAtlas, 6);

  glBindVertexArray(0);
}

void selectBackdropSprite(BACKDROP_SPRITE sprite) {
  float *textureCoords = calculateTextureCoords(backdropTextureAtlas, sprite);

  float *vertices = malloc(sizeof(float) * 16);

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

  bindVAO(backdropVAO);

  updateBOData(backdropVAO->vertexBuffer, vertices, sizeof(float) * 16);

  free(textureCoords);
}

void destroyBackdrop() {
  destroyVAO(backdropVAO);
  backdropVAO = NULL;

  destroyTextureAtlas(backdropTextureAtlas);
  backdropTextureAtlas = NULL;
}

struct VAO *getBackdropVAO() {
  return backdropVAO;
}