#include "scene.h"
#include <stdio.h>
#include <stdlib.h>

struct Scene *createScene(int vaoCount, int coloredVAOCount) {
  struct Scene *scene = malloc(sizeof(struct Scene));
  if (scene == NULL) {
    printf("Error: Failed to allocate memory for scene\n");
    return NULL;
  }

  scene->vao = malloc(sizeof(struct VAO) * vaoCount);
  scene->coloredVAO = malloc(sizeof(struct VAO) * coloredVAOCount);

  scene->vaoCount = vaoCount;
  scene->coloredVAOCount = coloredVAOCount;
  scene->currentVAOIndex = 0;
  scene->currentColoredVAOIndex = 0;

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

void addColoredVAOToScene(struct Scene *scene, struct VAO *coloredVAO) {
  if (scene->currentColoredVAOIndex >= scene->coloredVAOCount) {
    printf("Error: Scene colored VAO array is full\n");
    return;
  }

  scene->coloredVAO[scene->currentColoredVAOIndex] = *coloredVAO;
  scene->currentColoredVAOIndex++;
}

void removeVAOFromScene(struct Scene *scene, int index) {
  // Check if index is valid
  if (index < 0 || index >= scene->currentVAOIndex) {
    return;
  }

  // Shift VAOs to fill the gap
  for (int i = index; i < scene->vaoCount - 1; i++) {
    scene->vao[i] = scene->vao[i + 1];
  }

  scene->vao[scene->currentVAOIndex - 1] = (struct VAO){0};

  scene->currentVAOIndex--;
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
