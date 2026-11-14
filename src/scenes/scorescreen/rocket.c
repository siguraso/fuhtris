
#include <glad/glad.h>

#include "../../gfx/texture.h"
#include "rocket.h"
#include <stdio.h>
#include <stdlib.h>

float *createRocketVertices(ScoreScreenType type);

struct TextureAtlas *rocketTextureAtlas;

struct Rocket rocket;

struct VAO *createRocketVAO(ScoreScreenType type) {
  struct VAO *vao = createVAO();

  printf("type: %d\n", type);

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  int indices[] = {0, 1, 3, 1, 2, 3};
  initBOData(indexBuffer, indices, sizeof(indices));

  struct BO *vertexBuffer = createBO(VERTEX_BUFFER, true);
  float *vertices = createRocketVertices(type);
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
  float *textureCoords =
      calculateTextureCoords(rocketTextureAtlas, ((int)type) + 1);

  rocket.type = type;
  rocket.state = ROCKET_STATE_IDLE;
  rocket.vx = 0;
  rocket.vy = 0;

  switch (type) {
  case SCORE_SCREEN_MINI_SHIP:

    rocket.x = ROCKET_MINI_X;
    rocket.y = ROCKET_MINI_Y;
    rocket.width = ROCKET_MINI_WIDTH;
    rocket.height = ROCKET_MINI_HEIGHT;
    rocket.heightNoFlame = ROCKET_MINI_HEIGHT_NO_FLAME;
    rocket.cutOffX = ROCKET_MINI_CUTOFF_X;
    rocket.cutOffY = ROCKET_MINI_CUTOFF_Y;
    rocket.flameCutOffY = ROCKET_MINI_FLAME_CUTOFF_Y;

    break;

  case SCORE_SCREEN_SMALL_SHIP:
    rocket.x = ROCKET_SMALL_X;
    rocket.y = ROCKET_SMALL_Y;
    rocket.width = ROCKET_SMALL_WIDTH;
    rocket.height = ROCKET_SMALL_HEIGHT;
    rocket.heightNoFlame = ROCKET_SMALL_HEIGHT_NO_FLAME;
    rocket.cutOffX = ROCKET_SMALL_CUTOFF_X;
    rocket.cutOffY = ROCKET_SMALL_CUTOFF_Y;
    rocket.flameCutOffY = ROCKET_SMALL_FLAME_CUTOFF_Y;

    break;

  case SCORE_SCREEN_LARGE_SHIP:
    rocket.x = ROCKET_LARGE_X;
    rocket.y = ROCKET_LARGE_Y;
    rocket.width = ROCKET_LARGE_WIDTH;
    rocket.height = ROCKET_LARGE_HEIGHT;
    rocket.heightNoFlame = ROCKET_LARGE_HEIGHT_NO_FLAME;
    rocket.cutOffX = ROCKET_LARGE_CUTOFF_X;
    rocket.cutOffY = ROCKET_LARGE_CUTOFF_Y;
    rocket.flameCutOffY = ROCKET_LARGE_FLAME_CUTOFF_Y;

    break;

  default:
    free(vertices);
    return NULL;
  }

  // top right
  vertices[0] = rocket.x + rocket.width;
  vertices[1] = rocket.y;
  vertices[2] = textureCoords[2] - rocket.cutOffX;
  vertices[3] = textureCoords[1];

  // bottom right
  vertices[4] = rocket.x + rocket.width;
  vertices[5] = rocket.y - rocket.heightNoFlame;
  vertices[6] = textureCoords[2] - rocket.cutOffX;
  vertices[7] = textureCoords[3] - rocket.flameCutOffY;

  // bottom left
  vertices[8] = rocket.x;
  vertices[9] = rocket.y - rocket.heightNoFlame;
  vertices[10] = textureCoords[0];
  vertices[11] = textureCoords[3] - rocket.flameCutOffY;

  // top left
  vertices[12] = rocket.x;
  vertices[13] = rocket.y;
  vertices[14] = textureCoords[0];
  vertices[15] = textureCoords[1];

  free(textureCoords);

  return vertices;
}

void transformRocketVAO(struct VAO *vao, float vx, float vy, int deltaState) {
  rocket.x += vx;
  rocket.y += vy;

  updateRocketVAO(vao, ROCKET_STATE_THRUST, deltaState);

  glBindVertexArray(0);
}

void updateRocketVAO(struct VAO *vao, RocketState state, int deltaState) {

  float *vertices = malloc(16 * sizeof(float));
  float *textureCoords = calculateTextureCoords(
      rocketTextureAtlas, rocket.type + state + deltaState);

  // top right
  vertices[0] = rocket.x + rocket.width + rocket.vx;
  vertices[1] = rocket.y + rocket.vy;
  vertices[2] = textureCoords[2] - rocket.cutOffX;
  vertices[3] = textureCoords[1];

  // bottom right
  vertices[4] = rocket.x + rocket.width + rocket.vx;
  vertices[5] = rocket.y - rocket.height + rocket.vy;
  vertices[6] = textureCoords[2] - rocket.cutOffX;
  vertices[7] = textureCoords[3] - rocket.cutOffY;

  // bottom left
  vertices[8] = rocket.x + rocket.vx;
  vertices[9] = rocket.y - rocket.height + rocket.vy;
  vertices[10] = textureCoords[0];
  vertices[11] = textureCoords[3] - rocket.cutOffY;

  // top left
  vertices[12] = rocket.x + rocket.vx;
  vertices[13] = rocket.y + rocket.vy;
  vertices[14] = textureCoords[0];
  vertices[15] = textureCoords[1];

  updateBOData(vao->vertexBuffer, vertices, 16 * sizeof(float));

  free(textureCoords);
  free(vertices);

  glBindVertexArray(0);
}