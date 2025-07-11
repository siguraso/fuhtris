#pragma once
typedef enum {
  BLOCK_TYPE_I = 0,
  BLOCK_TYPE_J = 1,
  BLOCK_TYPE_L = 2,
  BLOCK_TYPE_O = 3,
  BLOCK_TYPE_T = 4,
  BLOCK_TYPE_S = 5,
  BLOCK_TYPE_Z = 6
} fuhtype;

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

  // the block type, 0-6
  fuhtype blockType;

  // there are three types of block textures, this is the type of the current
  // block
  unsigned int textureType;

  // defines the next type of block that is to be spawned
  unsigned int next;
} fuhtramino;

#ifndef FUHTRAMINO_H
#define FUHTRAMINO_H

extern fuhtramino *currentBlock;

fuhtramino *createFuhtramino(const int type);
fuhtramino *createFirstFuhtramino();
void turnFuhtraminoLeft(fuhtramino *block);
void turnFuhtraminoRight(fuhtramino *block);
void moveFuhtramino(fuhtramino *block, const int dx, const int dy);

#endif // FUHTRAMINO_H
