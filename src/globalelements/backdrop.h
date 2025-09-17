#ifndef BACKDROP_H
#define BACKDROP_H

#include "../gfx/vao.h"

typedef enum { BACKDROP_INGAME = 0, BACKDROP_LEVEL_SELECT = 1 } BACKDROP_SPRITE;

void loadBackdrop();
void createBackdropVAO();
void selectBackdropSprite(BACKDROP_SPRITE sprite);
void destroyBackdrop();
struct VAO *getBackdropVAO();

#endif // BACKDROP_H