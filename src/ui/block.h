#ifndef BLOCK_H
#define BLOCK_H

#include "../gfx/texture.h"

void loadBlockTextureAtlas();

void createFirstBlock();

struct TextureAtlas *getBlockTextureAtlas();

#endif // BLOCK_H