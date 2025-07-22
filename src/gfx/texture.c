#define STB_IMAGE_IMPLEMENTATION

#include "texture.h"

#include "glad/glad.h"
#include "stb_image.h"
#include <stdbool.h>

struct Texture *loadTexture(const char *texturePath) {
  struct Texture *texture = malloc(sizeof(struct Texture));

  // Generate texture ID
  glGenTextures(1, &texture->id);
  glBindTexture(GL_TEXTURE_2D, texture->id);

  // Set texture parameters
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_NEAREST_MIPMAP_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

  // Load image
  int width, height, nrChannels;
  unsigned char *data = stbi_load(texturePath, &width, &height, &nrChannels, 0);

  if (data) {
    GLenum format;
    if (nrChannels == 1)
      format = GL_RED;
    else if (nrChannels == 3)
      format = GL_RGB;
    else if (nrChannels == 4)
      format = GL_RGBA;
    else {
      stbi_image_free(data);
      return NULL;
    }

    printf("Loaded texture: %s (%dx%d)\n", texturePath, width, height);

    texture->width = width;
    texture->height = height;
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format,
                 GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

  } else {
    return NULL;
  }

  stbi_image_free(data);

  bindTexture(texture);

  return texture;
}

struct TextureAtlas *createTextureAtlas(const char *texturePath, int rows,
                                        int cols, int spriteWidth,
                                        int spriteHeight, int xStride,
                                        int yStride) {
  struct TextureAtlas *atlas = malloc(sizeof(struct TextureAtlas));

  // set the values from the parameters
  atlas->rows = rows;
  atlas->cols = cols;
  atlas->spriteWidth = spriteWidth;
  atlas->spriteHeight = spriteHeight;
  atlas->xStride = xStride;
  atlas->yStride = yStride;

  // load the texture for the atlas
  atlas->texture = loadTexture(texturePath);

  return atlas;
}

void destroyTexture(struct Texture *texture) {
  glDeleteTextures(1, &texture->id);
  free(texture);
  texture = NULL;
}

void destroyTextureAtlas(struct TextureAtlas *atlas) {
  if (atlas->texture) {
    destroyTexture(atlas->texture);
  }
  free(atlas);
  atlas = NULL;
}

void bindTexture(struct Texture *texture) {
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture->id);
}

float *calculateTextureCoords(struct TextureAtlas *atlas, int spriteIndex) {
  // Calculate the row and column of the sprite in the atlas
  int row = spriteIndex / atlas->cols;
  int col = spriteIndex % atlas->cols;

  // Calculate the texture coordinates based on the sprite's position in the
  // atlas
  float startX = (col * (atlas->spriteWidth + atlas->xStride)) /
                 (float)atlas->texture->width;
  float startY = (row * (atlas->spriteHeight + atlas->yStride)) /
                 (float)atlas->texture->height;

  // Allocate memory for the texture coordinates
  float *coords = malloc(4 * sizeof(float));
  coords[0] = startX; // bottom x
  coords[1] = startY; // bottom y
  coords[2] = startX + (atlas->spriteWidth /
                        (float)atlas->texture->width); // top right x
  coords[3] = startY + (atlas->spriteHeight /
                        (float)atlas->texture->height); // top right y

  return coords;
}