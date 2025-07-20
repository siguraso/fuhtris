#ifndef NEXTBOX_H
#define NEXTBOX_H

#include "../logic/fuhtramino.h"

void assignNextBoxVertices(const fuhtramino *block);
void drawNextBoxBlock(const int shaderProgram, const unsigned int blockTexture);

#endif // NEXTBOX_H