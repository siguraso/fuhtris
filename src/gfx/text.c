#include "glad/glad.h"
#include <string.h>

// all char types start at x = 0;
#define CHAR_START_X 0.0f

// letters start at y = 0;
#define LETTER_START_Y 0.0f

// numbers start at y = 0.582
#define NUMBER_START_Y 0.582f

#define TEXT_ROW_HEIGHT 0.0836f
#define TEXT_COL_WIDTH 0.205f

#define CHAR_WIDTH 0.1794f  // Width of each character
#define CHAR_HEIGHT 0.0605f // Height of each character

float *vertices;
int *indices;

int numberOfChars;

void drawText(const int shaderProgram, const unsigned int textTexture,
              const unsigned int VAO, unsigned int numberOfChars) {
  // Use the shader program for text rendering
  glUseProgram(shaderProgram);

  // Bind the texture for the text
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, textTexture);

  // Bind the VAO and draw the text quad
  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, numberOfChars * 6, GL_UNSIGNED_INT, 0);

  // Unbind the VAO
  glBindVertexArray(0);
}

int createTextVAO(const char *text, const float startX, const float startY,
                  const float width, const float height,
                  const float charSpacing) {
  unsigned int textVAO, textVBO, textEBO;

  const size_t textLength = strlen(text);

  float *vertices = malloc(textLength * 16 * sizeof(float));
  int vertexIndex = 0;
  const size_t verticesSize = textLength * 16 * sizeof(float);

  unsigned int *indices = malloc(textLength * 6 * sizeof(unsigned int));
  int indicesIndex = 0;
  const size_t indicesSize = textLength * 6 * sizeof(unsigned int);

  // check what type of characters are in the text, so that we can determine
  // the start y position int the texture atlas
  // for now, we assume that the text contains only uppercase letters A-Z or
  // numbers 0-9

  float startYPos =
      text[0] >= '0' && text[0] <= '9' ? NUMBER_START_Y : LETTER_START_Y;

  for (int i = 0; i < textLength; i++) {
    const unsigned int charID =
        text[0] >= '0' && text[0] <= '9' ? text[i] - '0' : text[i] - 'A';

    const unsigned int y = charID / 5;
    const unsigned int x = charID % 5;

    const float charStartX = CHAR_START_X + (x * TEXT_COL_WIDTH);

    const float charStartY = startYPos + (y * TEXT_ROW_HEIGHT);

    const float charPosX = (i * width);

    const float spacing =
        charSpacing * i; // No spacing before the first character

    // top right
    // positions of the vertices onscreen
    vertices[vertexIndex++] = startX + width + charPosX + spacing;
    vertices[vertexIndex++] = startY;
    // texture coords
    vertices[vertexIndex++] = charStartX + CHAR_WIDTH;
    vertices[vertexIndex++] = charStartY;

    // bottom right
    vertices[vertexIndex++] = startX + width + charPosX + spacing;
    vertices[vertexIndex++] = startY - height;
    vertices[vertexIndex++] = charStartX + CHAR_WIDTH;
    vertices[vertexIndex++] = charStartY + CHAR_HEIGHT;

    // bottom left
    vertices[vertexIndex++] = startX + charPosX + spacing;
    vertices[vertexIndex++] = startY - height;
    vertices[vertexIndex++] = charStartX;
    vertices[vertexIndex++] = charStartY + CHAR_HEIGHT;

    // top left
    vertices[vertexIndex++] = startX + charPosX + spacing;
    vertices[vertexIndex++] = startY;
    vertices[vertexIndex++] = charStartX;
    vertices[vertexIndex++] = charStartY;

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
  glGenVertexArrays(1, &textVAO);
  glGenBuffers(1, &textVBO);
  glGenBuffers(1, &textEBO);

  glBindVertexArray(textVAO);

  glBindBuffer(GL_ARRAY_BUFFER, textVBO);
  glBufferData(GL_ARRAY_BUFFER, verticesSize, vertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, textEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesSize, indices, GL_STATIC_DRAW);

  // Set vertex attribute pointers
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)0); // Position
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));
  // Texture coords
  glEnableVertexAttribArray(1);

  free(indices);
  free(vertices);

  return textVAO;
}

int createNumberVAO(int digits, int value, const float startX,
                    const float startY, const float width, const float height,
                    const float charSpacing) {
  // Create a string representation of the number
  char text[digits + 1];
  snprintf(text, sizeof(text), "%0*d", digits, value);

  return createTextVAO(text, startX, startY, width, height, charSpacing);
}
