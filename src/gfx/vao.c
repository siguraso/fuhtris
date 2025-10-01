#include "vao.h"
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

struct VAO *createVAO() {
  struct VAO *vao = malloc(sizeof(struct VAO));
  if (vao == NULL) {
    printf("Error: Failed to allocate memory for VAO\n");
    return NULL;
  }

  vao->id = 0;
  vao->indexCount = 0;
  vao->vertexBuffer = NULL;
  vao->indexBuffer = NULL;
  vao->textureAtlas = NULL;
  glGenVertexArrays(1, &vao->id);

  if (vao->id == 0) {
    printf("Error: Failed to generate VAO ID\n");
    free(vao);
    return NULL;
  }

  return vao;
}

void bindVAO(struct VAO *vao) {
  if (vao == NULL) {
    printf("Error: Cannot bind NULL VAO\n");
    return;
  }

  if (vao->id == 0) {
    printf("Error: Cannot bind VAO with invalid ID\n");
    return;
  }

  glBindVertexArray(vao->id);
}

void initVAO(struct VAO *vao, struct BO *vertexBuffer, struct BO *indexBuffer,
             struct TextureAtlas *textureAtlas, size_t indexCount) {
  bindVAO(vao);

  vao->vertexBuffer = vertexBuffer;
  vao->indexBuffer = indexBuffer;

  // Bind vertex buffer
  glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer->id);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer->id);

  vao->indexCount = indexCount;
  vao->textureAtlas = textureAtlas;

  glBindVertexArray(0);
}

void destroyVAO(struct VAO *vao) {
  if (vao == NULL) {
    return;
  }

  if (vao->vertexBuffer != NULL) {
    destroyBO(vao->vertexBuffer);
    vao->vertexBuffer = NULL;
  }
  if (vao->indexBuffer != NULL) {
    destroyBO(vao->indexBuffer);
    vao->indexBuffer = NULL;
  }

  glDeleteVertexArrays(1, &vao->id);
  free(vao);
}

void incrementVAOIndexCount(struct VAO *vao, size_t count) {
  if (vao == NULL) {
    printf("Error: Cannot increment index count for NULL VAO\n");
    return;
  }

  vao->indexCount += count;
}

void setVAOIndexCount(struct VAO *vao, size_t count) {
  if (vao == NULL) {
    printf("Error: Cannot set index count for NULL VAO\n");
    return;
  }

  vao->indexCount = count;
}