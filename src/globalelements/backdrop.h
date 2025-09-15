#ifndef BACKDROP_H
#define BACKDROP_H

#include "../gfx/vao.h"

typedef enum { BACKDROP_INGAME = 0, BACKDROP_LEVEL_SELECT = 1 } BACKDROP_SPRITE;

void loadBackdrop();
struct VAO *createBackdropVAO();
void selectBackdropSprite(BACKDROP_SPRITE sprite, struct VAO *backdropVAO);
void destroyBackdrop();

#endif // BACKDROP_H