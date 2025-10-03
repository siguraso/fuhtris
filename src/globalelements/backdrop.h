#ifndef BACKDROP_H
#define BACKDROP_H

#include "../gfx/vao.h"

typedef enum {
  BACKDROP_INGAME = 0,
  BACKDROP_LEVEL_SELECT = 1,
  BACKDROP_SCORE_SCREEN_NORMAL = 2,
  BACKDROP_SCORE_SCREEN_CHRUCH = 3
} BackdropSprite;

void loadBackdrop();
void createBackdropVAO();
void selectBackdropSprite(BackdropSprite sprite);
void destroyBackdrop();
struct VAO *getBackdropVAO();

#endif // BACKDROP_H