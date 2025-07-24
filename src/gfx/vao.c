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
  vao->textureAtlas = NULL; // Initialize texture atlas to NULL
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

  // Store references to buffers for proper cleanup
  vao->vertexBuffer = vertexBuffer;
  vao->indexBuffer = indexBuffer;

  // Bind vertex buffer
  glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer->id);

  // Set vertex attributes here (e.g., position, normals, texture coords)

  // Bind index buffer
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer->id);

  vao->indexCount = indexCount;     // Set the index count for the VAO
  vao->textureAtlas = textureAtlas; // Set the texture atlas for the VAO

  glBindVertexArray(0); // Unbind VAO
}

void destroyVAO(struct VAO *vao) {
  if (vao == NULL) {
    return;
  }

  // Clean up associated buffer objects
  if (vao->vertexBuffer != NULL) {
    destroyBO(vao->vertexBuffer);
  }
  if (vao->indexBuffer != NULL) {
    destroyBO(vao->indexBuffer);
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