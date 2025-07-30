#ifndef FALLINGBLOCK_H
#define FALLINGBLOCK_H

#define FALLING_VERTEX_BUFFER_SIZE 4 * 4 * 4 * sizeof(float)

#include <stdlib.h>

#include "../../gfx/vao.h"

struct VAO *createFallingBlockVAO();
void updateFallingBlockVAO();
void destroyFallingBlockBuffer();
void disableFallingBlockVAO(struct VAO *vao);
void enableFallingBlockVAO(struct VAO *vao);

#endif // FALLINGBLOCK_H