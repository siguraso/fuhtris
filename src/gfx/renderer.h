#ifndef RENDERER_H
#define RENDERER_H

#include "../scenes/scene.h"
#include "shaders/shader.h"

void initRenderer();
void destroyRenderer();
void renderNormalSceneVAOs(struct Scene *scene);
void renderColoredSceneVAOs(struct Scene *scene);

#endif // RENDERER_H