#ifndef FUHTRAMINO_H
#define FUHTRAMINO_H

typedef enum {
  BLOCK_TYPE_I = 6,
  BLOCK_TYPE_J = 1,
  BLOCK_TYPE_L = 5,
  BLOCK_TYPE_O = 3,
  BLOCK_TYPE_T = 0,
  BLOCK_TYPE_S = 4,
  BLOCK_TYPE_Z = 2
} FuhType;

typedef enum {
  TEXTURE_T_O_I = 1, // T, O, I
  TEXTURE_Z_L = 2,   // Z, L
  TEXTURE_S_J = 3    // S, J
} BlockTextureType;

typedef struct {
  // pos of all blocks
  int x1, y1;
  int x2, y2;
  int x3, y3;
  int x4, y4;

  // the current rotation of the block, 0-3
  int rotation;

  // the pivot point of the block, used for rotation
  int pivotX, pivotY;

  FuhType blockType;

  BlockTextureType textureType;

  // defines the next type of block that is to be spawned
  FuhType next;

} fuhtramino;

#include <stdbool.h>

fuhtramino *getCurrentBlock();
void setCurrentBlock(fuhtramino *block);
void createFuhtramino(const int type);
void createFirstFuhtramino();
void turnFuhtraminoLeft(fuhtramino *block);
void turnFuhtraminoRight(fuhtramino *block);
void moveFuhtramino(fuhtramino *block, const int dx, const int dy);
bool canRotateLeft(fuhtramino *block);
bool canRotateRight(fuhtramino *block);

#define SPRITE_HEIGHT 16
#define SPRITE_WIDTH 16
#define BLOCK_TEXTURE_ROWS 10
#define BLOCK_TEXTURE_COLS 3

#endif // FUHTRAMINO_H
