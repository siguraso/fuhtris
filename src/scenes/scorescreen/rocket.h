#ifndef ROCKET_H
#define ROCKET_H

#include "../../gfx/vao.h"
#include "scorescreen.h"

// mini ship
#define ROCKET_MINI_X -0.31f
#define ROCKET_MINI_Y -0.6f
#define ROCKET_MINI_WIDTH 0.025f
#define ROCKET_MINI_HEIGHT 0.15f
#define ROCKET_MINI_HEIGHT_NO_FLAME 0.08f

// cut the transparent part of the rocket textures
#define ROCKET_MINI_CUTOFF_X 61.0f / 128.0f
#define ROCKET_MINI_CUTOFF_Y 63.0f / 390.0f
#define ROCKET_MINI_FLAME_CUTOFF_Y 70.0F / 390.0f

typedef enum { ROCKET_STATE_IDLE = 1, ROCKET_STATE_THRUST = 0 } RocketState;

struct Rocket {
  float x;
  float y;
  float width;
  float height;
  float heightNoFlame;
  float cutOffX;
  float cutOffY;
  float flameCutOffY;

  // transformation vector:
  float vx;
  float vy;

  RocketState state;
  ScoreScreenType type;
};

void initRocketTextureMap();
struct VAO *createRocketVAO(ScoreScreenType type);
void transformRocketVAO(struct VAO *vao, float vx, float vy);
void destroyRocketTextureMap();
void selectRocketSprite(struct VAO *vao, int spriteIndex);
void updateRocketVAO(struct VAO *vao, RocketState state);

#endif // ROCKET_H