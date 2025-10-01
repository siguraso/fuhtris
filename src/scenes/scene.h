#ifndef SCENE_H
#define SCENE_H

#include "../gfx/texture.h"
#include "../gfx/vao.h"

struct Scene {
  // VAOs and corresponding textures for rendering
  struct VAO **vao;
  struct VAO **coloredVAO;

  int vaoCount;
  int currentVAOIndex;

  int coloredVAOCount;
  int currentColoredVAOIndex;
};

struct Scene *createScene(int vaoCount, int coloredVAOCount);
void addVAOToScene(struct Scene *scene, struct VAO *vao);
void removeVAOFromScene(struct Scene *scene,
                        int index); // remove from vao array, wont free it
void addColoredVAOToScene(struct Scene *scene, struct VAO *coloredVAO);
void destroyScene(struct Scene *scene);

#endif // SCENE_H