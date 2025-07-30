#ifndef NEXTBOX_H
#define NEXTBOX_H

#include "../../gfx/vao.h"
#include "../../logic/fuhtramino.h"

void updateNextBoxVAO(const fuhtramino *block, struct VAO *vao);
struct VAO *createNextBoxVAO();

#endif // NEXTBOX_H