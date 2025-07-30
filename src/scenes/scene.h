#ifndef SCENE_H
#define SCENE_H

#include "../gfx/texture.h"
#include "../gfx/vao.h"

struct Scene {
  // VAOs and corresponding textures for rendering
  struct VAO *vao;
  int vaoCount;        // Number of VAOs in the scene
  int currentVAOIndex; // Current VAO index for rendering
};

struct Scene *createScene(int vaoCount);
void addVAOToScene(struct Scene *scene, struct VAO *vao);
void destroyScene(struct Scene *scene);

#endif // SCENE_H