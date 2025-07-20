#include "vao.h"
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

struct VAO *createVAO() {
  struct VAO *vao = malloc(sizeof(struct VAO));

  vao->id = 0;
  vao->indexCount = 0;
  vao->textureAtlas = NULL; // Initialize texture atlas to NULL
  glGenVertexArrays(1, &vao->id);

  return vao;
}

void bindVAO(struct VAO *vao) {
  glBindVertexArray(vao->id);
}

void initVAO(struct VAO *vao, struct BO *vertexBuffer, struct BO *indexBuffer,
             struct TextureAtlas *textureAtlas, size_t indexCount) {
  bindVAO(vao);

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
  glDeleteVertexArrays(1, &vao->id);
  if (vao->textureAtlas) {
    destroyTextureAtlas(
        vao->textureAtlas); // Free the texture atlas if it exists
  }
  free(vao);
}