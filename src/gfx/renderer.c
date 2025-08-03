#include "renderer.h"
#include "shaders/shader.h"
#include "vao.h"
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

struct Shader *defaultShader = NULL;
struct Shader *coloredShader = NULL;

void initRenderer() {
  defaultShader = createShaderProgram("src/gfx/shaders/default.vert",
                                      "src/gfx/shaders/default.frag");

  coloredShader = createShaderProgram("src/gfx/shaders/colored.vert",
                                      "src/gfx/shaders/colored.frag");
}

void destroyRenderer() {
  glDeleteProgram(defaultShader->id);
  glDeleteProgram(coloredShader->id);

  free(coloredShader);
  free(defaultShader);
}

void renderNormalSceneVAOs(struct Scene *scene) {
  if (scene == NULL) {
    printf("Error: Scene is NULL in renderNormalSceneVAOs\n");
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

  glBindVertexArray(0);
}

void renderColoredSceneVAOs(struct Scene *scene) {
  if (scene == NULL) {
    printf("Error: Scene is NULL in renderColoredSceneVAOs\n");
    return;
  }

  glUseProgram(coloredShader->id);

  for (int i = 0; i < scene->currentColoredVAOIndex; i++) {
    struct VAO *vao = &scene->coloredVAO[i];

    bindVAO(vao);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, vao->textureAtlas->texture->id);
    glDrawElements(GL_TRIANGLES, vao->indexCount, GL_UNSIGNED_INT, 0);
  }

  glBindVertexArray(0);
}