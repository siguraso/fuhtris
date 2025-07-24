#include "renderer.h"
#include "shaders/shader.h"
#include "vao.h"
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

struct Shader *defaultShader;

void initRenderer() {
  defaultShader = createShaderProgram("src/gfx/shaders/default.vert",
                                      "src/gfx/shaders/default.frag");
}

void destroyRenderer() {
  glDeleteProgram(defaultShader->id);
  free(defaultShader);
}

void renderScene(struct Scene *scene) {
  if (scene == NULL) {
    printf("Error: Scene is NULL in renderScene\n");
    return;
  }

  glUseProgram(defaultShader->id);

  for (int i = 0; i < scene->currentVAOIndex; i++) {
    struct VAO *vao = &scene->vao[i];

    bindVAO(vao);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, vao->textureAtlas->texture->id);
    glDrawElements(GL_TRIANGLES, vao->indexCount, GL_UNSIGNED_INT, 0);
  }

  glBindVertexArray(0); // Unbind VAO after rendering
}