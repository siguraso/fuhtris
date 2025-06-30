#pragma once
typedef struct {
  // pos of all blocks
  int x1, y1;
  int x2, y2;
  int x3, y3;
  int x4, y4;

  // the current rotation of the block, 0-3
  int rotation;

  // the pivot point of the block, used for rotation. Here we need to define a coordinate
  // in the opengl coordinate system when the block is at the top of the stack. This will
  // be updated when the block moves on the screen.
  double pivotPoint[2];

  // there are three types of block textures, this is the type of the current block
  unsigned int textureType;

  // defines the next type of block that is to be spawned
  unsigned int next;
} fuhtramino;
