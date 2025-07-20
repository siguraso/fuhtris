#include "scene.h"
#include "vao.h"
#include <stdlib.h>

struct Scene *createScene(int vaoCount) {
  struct Scene *scene = malloc(sizeof(struct Scene));
  scene->vao = malloc(sizeof(struct VAO) * vaoCount);
  scene->vaoCount = vaoCount;
  scene->currentVAOIndex = 0;

  return scene;
}

void addVAOToScene(struct Scene *scene, struct VAO *vao) {
  // Add the VAO and texture to the scene
  scene->vao[scene->currentVAOIndex] = *vao;
  scene->currentVAOIndex++;
}

void destroyScene(struct Scene *scene) {
  for (int i = 0; i < scene->currentVAOIndex; i++) {
    destroyVAO(&scene->vao[i]);
  }

  free(scene);
}
