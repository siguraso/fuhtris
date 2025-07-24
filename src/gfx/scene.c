#include "scene.h"
#include "vao.h"
#include <stdio.h>
#include <stdlib.h>

struct Scene *createScene(int vaoCount) {
  struct Scene *scene = malloc(sizeof(struct Scene));
  if (scene == NULL) {
    printf("Error: Failed to allocate memory for scene\n");
    return NULL;
  }

  scene->vao = malloc(sizeof(struct VAO) * vaoCount);
  if (scene->vao == NULL) {
    printf("Error: Failed to allocate memory for VAO array\n");
    free(scene);
    return NULL;
  }

  scene->vaoCount = vaoCount;
  scene->currentVAOIndex = 0;

  return scene;
}

void addVAOToScene(struct Scene *scene, struct VAO *vao) {
  if (scene->currentVAOIndex >= scene->vaoCount) {
    printf("Error: Scene VAO array is full\n");
    return;
  }

  // Add the VAO and texture to the scene
  scene->vao[scene->currentVAOIndex] = *vao;
  scene->currentVAOIndex++;
}

void destroyScene(struct Scene *scene) {
  if (scene == NULL) {
    printf("Warning: Attempted to destroy NULL scene\n");
    return;
  }

  for (int i = 0; i < scene->currentVAOIndex; i++) {
    printf("Destroying VAO with ID: %d\n", i);
    destroyVAO(&scene->vao[i]);
  }

  free(scene);
  scene = NULL;
}
