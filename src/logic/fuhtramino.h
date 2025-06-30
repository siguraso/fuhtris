#pragma once
typedef struct {
  // pos of all blocks
  int x1, y1;
  int x2, y2;
  int x3, y3;
  int x4, y4;


  int rotation;

  // there are three types of block textures, this is the type of the current block
  unsigned int textureType;

  // defines the next type of block that is to be spawned
  unsigned int next;
} fuhtramino;
