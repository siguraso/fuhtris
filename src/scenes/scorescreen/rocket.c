
#include <glad/glad.h>

#include "../../gfx/texture.h"
#include "rocket.h"
#include "scorescreen.h"
#include <stdlib.h>

float *createRocketVertices(ScoreScreenType type);

struct TextureAtlas *rocketTextureAtlas;

struct VAO *createRocketVAO(ScoreScreenType type) {
  struct VAO *vao = createVAO();

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  int indices[] = {0, 1, 3, 1, 2, 3};
  initBOData(indexBuffer, indices, sizeof(indices));

  struct BO *vertexBuffer = createBO(VERTEX_BUFFER, true);
  float *vertices = createRocketVertices(SCORE_SCREEN_MINI_SHIP);
  initBOData(vertexBuffer, vertices, 16 * sizeof(float));

  initVAO(vao, vertexBuffer, indexBuffer, rocketTextureAtlas, 6);

  bindVAO(vao);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  glBindVertexArray(0);

  free(vertices);

  return vao;
}

void initRocketTextureMap() {
  rocketTextureAtlas = createTextureAtlas(
      "src/resources/textures/rocket_map.png", 5, 2, 64, 78, 0, 0);
}

void destroyRocketTextureMap() {
  destroyTextureAtlas(rocketTextureAtlas);
  rocketTextureAtlas = NULL;
}

float *createRocketVertices(ScoreScreenType type) {
  float *vertices = malloc(16 * sizeof(float));
  float *textureCoords;

  switch (type) {
  case SCORE_SCREEN_MINI_SHIP:
    textureCoords = calculateTextureCoords(rocketTextureAtlas, 0);

    // top right
    vertices[0] = 0.1f;
    vertices[1] = 0.1f;
    vertices[2] = textureCoords[2];
    vertices[3] = textureCoords[1];

    // bottom right
    vertices[4] = 0.1f;
    vertices[5] = -0.1f;
    vertices[6] = textureCoords[2];
    vertices[7] = textureCoords[3];

    // bottom left
    vertices[8] = -0.1f;
    vertices[9] = -0.1f;
    vertices[10] = textureCoords[0];
    vertices[11] = textureCoords[3];

    // top left
    vertices[12] = -0.1f;
    vertices[13] = 0.1f;
    vertices[14] = textureCoords[0];
    vertices[15] = textureCoords[1];

    break;

  default:
    free(vertices);
    return NULL;
  }

  free(textureCoords);

  return vertices;
}