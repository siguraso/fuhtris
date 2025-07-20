#ifndef RENDERER_H
#define RENDERER_H

#include "scene.h"
#include "shaders/shader.h"

void initRenderer();
void destroyRenderer();
void renderScene(struct Scene *scene);

#endif // RENDERER_H