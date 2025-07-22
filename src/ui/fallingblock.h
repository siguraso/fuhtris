#ifndef FALLINGBLOCK_H
#define FALLINGBLOCK_H

#define FALLING_VERTEX_BUFFER_SIZE 4 * 4 * sizeof(float)

#include "../gfx/vao.h"

struct VAO *createFallingBlockVAO();
void updateFallingBlockVAO(struct VAO *vao);
void destroyFallingBlockBuffer();

#endif // FALLINGBLOCK_H