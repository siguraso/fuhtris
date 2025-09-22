#ifndef CURSOR_H
#define CURSOR_H

#include "../../gfx/vao.h"

struct VAO *createCursorVAO();

void updateCursorVAO(struct VAO *vao, int levelPos);

#endif