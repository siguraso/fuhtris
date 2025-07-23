#include "block.h"

#include "../logic/fuhtramino.h"

struct TextureAtlas *textureAtlas;

void loadBlockTextureAtlas() {
  int rows = 10;
  int cols = 3;
  int spriteWidth = 16;
  int spriteHeight = 16;

  textureAtlas =
      createTextureAtlas("src/resources/textures/block_atlas.png", cols, rows,
                         spriteWidth, spriteHeight, 0, 0);
}

struct TextureAtlas *getBlockTextureAtlas() {
  return textureAtlas;
}

void createFirstBlock() {
  createFirstFuhtramino();
}