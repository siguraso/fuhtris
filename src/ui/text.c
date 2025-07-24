#include "text.h"
#include "../gfx/bo.h"
#include "../gfx/texture.h"
#include "../gfx/vao.h"

#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

float *vertices;
int *indices;

int numberOfChars;

struct TextureAtlas *textAtlas;

struct VAO *createTextVAO(const char *text, const float startX,
                          const float startY, const float width,
                          const float height, const float charSpacing) {
  const size_t textLength = strlen(text);

  float *vertices = malloc(textLength * 16 * sizeof(float));
  int vertexIndex = 0;
  const size_t verticesSize = textLength * 16 * sizeof(float);

  unsigned int *indices = malloc(textLength * 6 * sizeof(unsigned int));
  int indicesIndex = 0;
  const size_t indicesSize = textLength * 6 * sizeof(unsigned int);

  for (int i = 0; i < textLength; i++) {
    const int charID = text[i] - '-';

    float *charCoords = calculateTextureCoords(textAtlas, charID);

    const unsigned int y = charID / 5;
    const unsigned int x = charID % 5;

    const float charPosX = (i * width);

    const float spacing =
        charSpacing * i; // No spacing before the first character

    // top right
    // positions of the vertices onscreen
    vertices[vertexIndex++] = startX + width + charPosX + spacing;
    vertices[vertexIndex++] = startY;
    // texture coords
    vertices[vertexIndex++] = charCoords[2];
    vertices[vertexIndex++] = charCoords[1]; // Changed from charCoords[3]

    // bottom right
    vertices[vertexIndex++] = startX + width + charPosX + spacing;
    vertices[vertexIndex++] = startY - height;
    vertices[vertexIndex++] = charCoords[2];
    vertices[vertexIndex++] = charCoords[3]; // Changed from charCoords[1]

    // bottom left
    vertices[vertexIndex++] = startX + charPosX + spacing;
    vertices[vertexIndex++] = startY - height;
    vertices[vertexIndex++] = charCoords[0];
    vertices[vertexIndex++] = charCoords[3]; // Changed from charCoords[1]

    // top left
    vertices[vertexIndex++] = startX + charPosX + spacing;
    vertices[vertexIndex++] = startY;
    vertices[vertexIndex++] = charCoords[0];
    vertices[vertexIndex++] = charCoords[1]; // Changed from charCoords[3]

    free(charCoords);

    // Indices for the two triangles
    // first triangle
    indices[indicesIndex++] = i * 4 + 0; // top right
    indices[indicesIndex++] = i * 4 + 1; // bottom right
    indices[indicesIndex++] = i * 4 + 3; // top left

    // second triangle
    indices[indicesIndex++] = i * 4 + 1; // bottom right
    indices[indicesIndex++] = i * 4 + 2; // bottom left
    indices[indicesIndex++] = i * 4 + 3; // top left
  }

  // create VAO, VBO and EBO
  struct VAO *textVAO;

  struct BO *vertexBuffer = createBO(VERTEX_BUFFER, false);
  initBOData(vertexBuffer, vertices, verticesSize);

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  initBOData(indexBuffer, indices, indicesSize);

  textVAO = createVAO();
  if (!textVAO) {
    fprintf(stderr, "Failed to create VAO for text\n");
    free(vertices);
    free(indices);
    return NULL;
  }

  // Set up vertex attributes
  bindVAO(textVAO);

  glEnableVertexAttribArray(0); // Position attribute
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1); // Texture coordinate attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  initVAO(textVAO, vertexBuffer, indexBuffer, textAtlas, textLength * 6);

  glBindVertexArray(0); // Unbind VAO after setting up attributes

  free(indices);
  free(vertices);
  // Don't free buffer objects here - they're still needed by the VAO!
  // They will be freed when the VAO is destroyed

  return textVAO;
}

struct VAO *createNumberVAO(const int digits, const int value,
                            const float startX, const float startY,
                            const float width, const float height,
                            const float charSpacing) {
  // Create a string representation of the number
  char text[digits + 1];
  snprintf(text, sizeof(text), "%0*d", digits, value);

  return createTextVAO(text, startX, startY, width, height, charSpacing);
}

void updateNumberVAO(struct VAO *vao, int value) {
}

void loadTextAtlas() {
  int rows = 11;
  int cols = 5;
  int spriteWidth = 21;
  int spriteHeight = 21;
  int xStride = 3;
  int yStride = 7;

  textAtlas =
      createTextureAtlas("src/resources/textures/font_map.png", rows, cols,
                         spriteWidth, spriteHeight, xStride, yStride);
}

void destroyTextAtlas() {
  destroyTextureAtlas(textAtlas);
  textAtlas = NULL;
}