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

  glUseProgram(defaultShader->id);

  for (int i = 0; i < scene->currentVAOIndex; i++) {
    bindVAO(&scene->vao[i]);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, scene->vao[i].textureAtlas->texture->id);

    // Draw the elements
    printf("texture height: %d\n", scene->vao[i].textureAtlas->texture->height);
    glDrawElements(GL_TRIANGLES, scene->vao[i].indexCount, GL_UNSIGNED_INT, 0);
  }

  glBindVertexArray(0); // Unbind VAO after rendering
}