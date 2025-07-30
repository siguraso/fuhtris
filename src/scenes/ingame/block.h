#ifndef BLOCK_H
#define BLOCK_H

#include "../../gfx/texture.h"

void loadBlockTextureAtlas();

void createFirstBlock();

float *getCurrentBlockVertices();

struct TextureAtlas *getBlockTextureAtlas();

void destroyBlockTextureAtlas();

#endif // BLOCK_H