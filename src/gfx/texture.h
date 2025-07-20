#ifndef TEXTURE_H
#define TEXTURE_H

struct Texture {
  unsigned int id;
  int width, height;
};

struct Texture getTexture(const int shaderProgram, const char *texturePath);

void destroyTexture(struct Texture *texture);

void bindTexture(struct Texture *texture);

struct TextureAtlas {
  struct Texture *texture;
  int rows, cols;

  int spriteWidth, spriteHeight; // Dimensions of each sprite in the atlas
  int xStride, yStride; // Stride values for navigating the atlas, as sometimes
                        // textures are not aligned perfectly (as in the case of
                        // the text atlas)
};

struct TextureAtlas *createTextureAtlas(const char *texturePath, int rows,
                                        int cols, int spriteWidth,
                                        int spriteHeight, int xStride,
                                        int yStride);

void destroyTextureAtlas(struct TextureAtlas *atlas);

float *calculateTextureCoords(struct TextureAtlas *atlas, int spriteIndex);

#endif // TEXTURE_H
