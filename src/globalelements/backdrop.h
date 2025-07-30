#ifndef BACKDROP_H
#define BACKDROP_H

#include "../gfx/vao.h"

void loadBackdrop();
struct VAO *createBackdropVAO();
void destroyBackdrop();

#endif // BACKDROP_H