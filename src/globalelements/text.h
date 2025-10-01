#ifndef TEXT_H
#define TEXT_H

#define ATLAS_HEIGHT 273.0f
#define ATLAS_WIDTH 117.0f
#define TEXT_ROW_HEIGHT 28.0f / ATLAS_HEIGHT
#define TEXT_COL_WIDTH 24.0f / ATLAS_WIDTH
#define CHAR_WIDTH 21.0f / ATLAS_WIDTH
#define CHAR_HEIGHT 21.0f / ATLAS_HEIGHT

#define DEFAULT_CHAR_HEIGHT 0.07f
#define DEFAULT_CHAR_WIDTH 0.051f
#define DEFAULT_CHAR_SPACING 0.01f

#define DEFAULT_RED_R 181.0f / 255.0f
#define DEFAULT_RED_G 48.0f / 255.0f
#define DEFAULT_RED_B 32.0f / 255.0f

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
createStaticTextVAO(size_t charsAmount,
                    bool isColored); // the amount of characters in the VAO

void destroyTextVAO(struct TextVAO *textVAO);
void destroyStaticTextVAO(struct StaticTextVAO *staticTextVAO);

void addTextToStaticVAO(struct StaticTextVAO *staticTextVAO, const char *text,
                        const float startX, const float startY,
                        const float width, const float height,
                        const float charSpacing);

void addColoredTextToStaticVAO(struct StaticTextVAO *staticTextVAO,
                               const char *text, const float startX,
                               const float startY, const float width,
                               const float height, const float charSpacing,
                               const float red, const float green,
                               const float blue);

void updateNumberVAO(struct TextVAO *vao, int value);

void loadTextAtlas();

void destroyTextAtlas();

float *getTextVertices(const char *text, const float startX, const float startY,
                       const float width, const float height,
                       const float charSpacing);

float *getColoredTextVertices(const char *text, const float startX,
                              const float startY, const float width,
                              const float height, const float charSpacing,
                              const float red, const float green,
                              const float blue);

struct TextureAtlas *getTextAtlas();

#endif // TEXT_H