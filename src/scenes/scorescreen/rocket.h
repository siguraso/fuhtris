#ifndef ROCKET_H
#define ROCKET_H

#include "../../gfx/vao.h"

void initRocketTextureMap();
struct VAO *createRocketVAO();
void transformRocketVAO(struct VAO *vao, float vx, float vy);
void destroyRocketTextureMap();
void selectRocketSprite(struct VAO *vao, int spriteIndex);

#endif // ROCKET_H