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

float *getTextVertices(const char *text, const float startX, const float startY,
                       const float width, const float height,
                       const float charSpacing);

struct TextVAO *createTextVAO(const char *text, const float startX,
                              const float startY, const float width,
                              const float height, const float charSpacing,
                              bool isDynamic) {

  float *vertices =
      getTextVertices(text, startX, startY, width, height, charSpacing);

  const size_t textLength = strlen(text);

  unsigned int *indices = malloc(textLength * 6 * sizeof(unsigned int));
  int indicesIndex = 0;

  for (int i = 0; i < textLength; i++) {
    // first triangle
    indices[indicesIndex++] = i * 4 + 0;
    indices[indicesIndex++] = i * 4 + 1;
    indices[indicesIndex++] = i * 4 + 3;

    // second triangle
    indices[indicesIndex++] = i * 4 + 1;
    indices[indicesIndex++] = i * 4 + 2;
    indices[indicesIndex++] = i * 4 + 3;
  }

  // create VAO, VBO and EBO
  struct VAO *TextVAO;

  const size_t indicesSize = textLength * 6 * sizeof(unsigned int);
  const size_t verticesSize = textLength * 16 * sizeof(float);

  struct BO *vertexBuffer = createBO(VERTEX_BUFFER, isDynamic);
  initBOData(vertexBuffer, vertices, verticesSize);

  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  initBOData(indexBuffer, indices, indicesSize);

  TextVAO = createVAO();
  if (!TextVAO) {
    fprintf(stderr, "Failed to create VAO for text\n");
    free(vertices);
    free(indices);
    return NULL;
  }

  // Set up vertex attributes
  bindVAO(TextVAO);

  glEnableVertexAttribArray(0); // Position attribute
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1); // Texture coordinate attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  initVAO(TextVAO, vertexBuffer, indexBuffer, textAtlas, textLength * 6);

  glBindVertexArray(0);

  struct TextVAO *TextVAOWrapper = malloc(sizeof(struct TextVAO));
  TextVAOWrapper->vao = TextVAO;
  TextVAOWrapper->vao->vertexBuffer = vertexBuffer;
  TextVAOWrapper->startX = startX;
  TextVAOWrapper->startY = startY;
  TextVAOWrapper->width = width;
  TextVAOWrapper->height = height;
  TextVAOWrapper->charSpacing = charSpacing;
  TextVAOWrapper->length = textLength;

  free(indices);
  free(vertices);

  return TextVAOWrapper;
}

struct TextVAO *createNumberVAO(const int digits, const int value,
                                const float startX, const float startY,
                                const float width, const float height,
                                const float charSpacing, bool isDynamic) {
  // Create a string representation of the number
  char text[digits + 1];
  snprintf(text, sizeof(text), "%0*d", digits, value);

  return createTextVAO(text, startX, startY, width, height, charSpacing,
                       isDynamic);
}

void updateNumberVAO(struct TextVAO *vao, int value) {
  struct BO *vertexBuffer = vao->vao->vertexBuffer;

  const unsigned int digits = vao->length;

  char text[digits + 1];
  snprintf(text, sizeof(text), "%0*d", digits, value);

  float *newVertices =
      getTextVertices(text, vao->startX, vao->startY, vao->width, vao->height,
                      vao->charSpacing);

  const size_t newVerticesSize = strlen(text) * 16 * sizeof(float);

  updateBOData(vertexBuffer, newVertices, newVerticesSize);

  free(newVertices);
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

float *getTextVertices(const char *text, const float startX, const float startY,
                       const float width, const float height,
                       const float charSpacing) {
  const size_t textLength = strlen(text);

  float *vertices = malloc(textLength * 16 * sizeof(float));
  int vertexIndex = 0;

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
  }

  return vertices;
}

float *getColoredTextVertices(const char *text, const float startX,
                              const float startY, const float width,
                              const float height, const float charSpacing,
                              const float red, const float green,
                              const float blue) {
  const size_t textLength = strlen(text);

  float *vertices = malloc(textLength * 28 * sizeof(float));
  int vertexIndex = 0;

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
    vertices[vertexIndex++] = charCoords[1];
    vertices[vertexIndex++] = red;
    vertices[vertexIndex++] = green;
    vertices[vertexIndex++] = blue;

    // bottom right
    vertices[vertexIndex++] = startX + width + charPosX + spacing;
    vertices[vertexIndex++] = startY - height;
    vertices[vertexIndex++] = charCoords[2];
    vertices[vertexIndex++] = charCoords[3];
    vertices[vertexIndex++] = red;
    vertices[vertexIndex++] = green;
    vertices[vertexIndex++] = blue;

    // bottom left
    vertices[vertexIndex++] = startX + charPosX + spacing;
    vertices[vertexIndex++] = startY - height;
    vertices[vertexIndex++] = charCoords[0];
    vertices[vertexIndex++] = charCoords[3];
    vertices[vertexIndex++] = red;
    vertices[vertexIndex++] = green;
    vertices[vertexIndex++] = blue;

    // top left
    vertices[vertexIndex++] = startX + charPosX + spacing;
    vertices[vertexIndex++] = startY;
    vertices[vertexIndex++] = charCoords[0];
    vertices[vertexIndex++] = charCoords[1];
    vertices[vertexIndex++] = red;
    vertices[vertexIndex++] = green;
    vertices[vertexIndex++] = blue;

    free(charCoords);
  }

  return vertices;
}

struct StaticTextVAO *createStaticTextVAO(size_t charsAmount, bool isColored) {

  unsigned int *indices = malloc(charsAmount * 6 * sizeof(unsigned int));

  for (int i = 0; i < charsAmount; i++) {
    // first triangle
    indices[i * 6 + 0] = i * 4 + 0;
    indices[i * 6 + 1] = i * 4 + 1;
    indices[i * 6 + 2] = i * 4 + 3;

    // second triangle
    indices[i * 6 + 3] = i * 4 + 1;
    indices[i * 6 + 4] = i * 4 + 2;
    indices[i * 6 + 5] = i * 4 + 3;
  }

  const size_t indicesSize = charsAmount * 6 * sizeof(unsigned int);
  struct BO *indexBuffer = createBO(INDEX_BUFFER, false);
  initBOData(indexBuffer, indices, indicesSize);

  int verticesPerChar = isColored ? 28 : 16;

  const size_t verticesSize = charsAmount * verticesPerChar * sizeof(float);
  float *dummyVertices = malloc(verticesSize);
  struct BO *vertexBuffer = createBO(VERTEX_BUFFER, false);
  initBOData(vertexBuffer, dummyVertices, verticesSize);

  struct VAO *vao = createVAO();

  initVAO(vao, vertexBuffer, indexBuffer, textAtlas, charsAmount * 6);

  struct StaticTextVAO *staticTextVAO = malloc(sizeof(struct StaticTextVAO));

  staticTextVAO->vao = vao;
  staticTextVAO->charsAmount = charsAmount;
  staticTextVAO->charsAdded = 0;

  bindVAO(staticTextVAO->vao);

  if (!isColored) {

    glEnableVertexAttribArray(0); // Position attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                          (void *)0);

    glEnableVertexAttribArray(1); // Texture coordinate attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                          (void *)(2 * sizeof(float)));
  } else {

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(float),
                          (void *)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(float),
                          (void *)(2 * sizeof(float)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float),
                          (void *)(4 * sizeof(float)));
  }

  glBindVertexArray(0);

  free(dummyVertices);
  free(indices);

  return staticTextVAO;
}

void addTextToStaticVAO(struct StaticTextVAO *staticTextVAO, const char *text,
                        const float startX, const float startY,
                        const float width, const float height,
                        const float charSpacing) {

  bindVAO(staticTextVAO->vao);

  size_t charsToAdd = strlen(text);

  size_t offset = staticTextVAO->charsAdded * 16 * sizeof(float);
  size_t verticesSize = charsToAdd * 16 * sizeof(float);

  float *textVertices =
      getTextVertices(text, startX, startY, width, height, charSpacing);
  updateBODataFromOffset(staticTextVAO->vao->vertexBuffer, textVertices,
                         verticesSize, offset);

  staticTextVAO->charsAdded += charsToAdd;

  glBindVertexArray(0);

  free(textVertices);
}

void addColoredTextToStaticVAO(struct StaticTextVAO *staticTextVAO,
                               const char *text, const float startX,
                               const float startY, const float width,
                               const float height, const float charSpacing,
                               const float red, const float green,
                               const float blue) {

  bindVAO(staticTextVAO->vao);

  size_t charsToAdd = strlen(text);

  size_t offset = staticTextVAO->charsAdded * 28 * sizeof(float);
  size_t verticesSize = charsToAdd * 28 * sizeof(float);

  float *textVertices = getColoredTextVertices(
      text, startX, startY, width, height, charSpacing, red, green, blue);

  updateBODataFromOffset(staticTextVAO->vao->vertexBuffer, textVertices,
                         verticesSize, offset);

  staticTextVAO->charsAdded += charsToAdd;

  glBindVertexArray(0);

  free(textVertices);
}

struct TextureAtlas *getTextAtlas() {
  if (!textAtlas) {
    fprintf(stderr, "Text atlas not loaded. Call loadTextAtlas() first.\n");
    return NULL;
  }
  return textAtlas;
}

void destroyTextVAO(struct TextVAO *textVAO) {
  if (textVAO != NULL) {
    if (textVAO->vao != NULL) {
      destroyVAO(textVAO->vao);
      textVAO->vao = NULL;
    }
    free(textVAO);
  }
}

void destroyStaticTextVAO(struct StaticTextVAO *staticTextVAO) {
  if (staticTextVAO != NULL) {
    if (staticTextVAO->vao != NULL) {
      destroyVAO(staticTextVAO->vao);
      staticTextVAO->vao = NULL;
    }
    free(staticTextVAO);
  }
}