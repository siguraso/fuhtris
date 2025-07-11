#define STB_IMAGE_IMPLEMENTATION

#include "texture.h"

#include "glad/glad.h"
#include "stb_image.h"

int getTexture(const int shaderProgram, const char *texturePath) {
  unsigned int textureId;

  glGenTextures(1, &textureId);
  glBindTexture(GL_TEXTURE_2D, textureId);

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
      printf("Unsupported number of channels: %d\n", nrChannels);
      stbi_image_free(data);
      return -1;
    }

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format,
                 GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    printf("Texture loaded successfully: %s (%dx%d, %d channels)\n",
           texturePath, width, height, nrChannels);
  } else {
    printf("Failed to load texture: %s - %s\n", texturePath,
           stbi_failure_reason());
    return -1;
  }

  stbi_image_free(data);

  // Set the texture uniform
  glUseProgram(shaderProgram);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, textureId);
  glUniform1i(glGetUniformLocation(shaderProgram, "ourTexture"), 0);

  return textureId;
}
