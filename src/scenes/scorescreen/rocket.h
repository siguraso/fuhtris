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

#define ROCKET_MINI_CUTOFF_X 61.0f / 128.0f
#define ROCKET_MINI_CUTOFF_Y 63.0f / 390.0f
#define ROCKET_MINI_FLAME_CUTOFF_Y 70.0F / 390.0f

// small ship
#define ROCKET_SMALL_X -0.33f
#define ROCKET_SMALL_Y -0.52f
#define ROCKET_SMALL_WIDTH 0.06f
#define ROCKET_SMALL_HEIGHT 0.22f
#define ROCKET_SMALL_HEIGHT_NO_FLAME 0.15f

#define ROCKET_SMALL_CUTOFF_X 56.0f / 128.0f
#define ROCKET_SMALL_CUTOFF_Y 54.0f / 390.0f
#define ROCKET_SMALL_FLAME_CUTOFF_Y 62.0F / 390.0f

// large ship REDO TS

#define ROCKET_LARGE_X -0.36f
#define ROCKET_LARGE_Y -0.45f
#define ROCKET_LARGE_WIDTH 0.1f
#define ROCKET_LARGE_HEIGHT 0.3f
#define ROCKET_LARGE_HEIGHT_NO_FLAME 0.22f

#define ROCKET_LARGE_CUTOFF_X 50.0f / 128.0f
#define ROCKET_LARGE_CUTOFF_Y 45.0f / 390.0f
#define ROCKET_LARGE_FLAME_CUTOFF_Y 54.0F / 390.0f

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
void transformRocketVAO(struct VAO *vao, float vx, float vy, int deltaState);
void destroyRocketTextureMap();
void selectRocketSprite(struct VAO *vao, int spriteIndex);
void updateRocketVAO(struct VAO *vao, RocketState state, int deltaState);

#endif // ROCKET_H