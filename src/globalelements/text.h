#ifndef TEXT_H
#define TEXT_H

#define ATLAS_HEIGHT 273.0f // Height of the texture atlas
#define ATLAS_WIDTH 117.0f  // Width of the texture atlas

// all characters start at x = 0
#define CHAR_START_X 0.0f

// letters start at y = 0
#define CHAR_START_Y 0.0f

// row and column positions in the texture atlas
// Height of each row in the texture atlas
#define TEXT_ROW_HEIGHT 28.0f / ATLAS_HEIGHT
// Width of each column in the texture atlas
#define TEXT_COL_WIDTH 24.0f / ATLAS_WIDTH

// the width and height of each character in the texture atlas
#define CHAR_WIDTH 21.0f / ATLAS_WIDTH   // Width of each character
#define CHAR_HEIGHT 21.0f / ATLAS_HEIGHT // Height of each character

#include <stdbool.h>
#include <stdlib.h>

struct TextVAO {
  struct VAO *vao;

  float startX;
  float startY;
  float width;
  float height;
  float charSpacing;

  unsigned int length;
};

struct StaticTextVAO {
  struct VAO *vao;

  unsigned int charsAmount;
  unsigned int charsAdded;
};

struct TextVAO *createTextVAO(const char *text, const float startX,
                              const float startY, const float width,
                              const float height, const float charSpacing,
                              bool isDynamic);

struct TextVAO *createNumberVAO(const int digits, const int value,
                                const float startX, const float startY,
                                const float width, const float height,
                                const float charSpacing, bool isDynamic);

struct StaticTextVAO *
createStaticTextVAO(size_t charsAmount); // the amount of characters in the VAO

void addTextToStaticVAO(struct StaticTextVAO *staticTextVAO, const char *text,
                        const float startX, const float startY,
                        const float width, const float height,
                        const float charSpacing);

void updateNumberVAO(struct TextVAO *vao, int value);

void loadTextAtlas();

void destroyTextAtlas();

float *getTextVertices(const char *text, const float startX, const float startY,
                       const float width, const float height,
                       const float charSpacing);

#endif // TEXT_H