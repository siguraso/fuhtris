#ifndef GRID_H
#define GRID_H

#include "fuhtramino.h"
#include <stdbool.h>

#define GRID_WIDTH 11
#define GRID_HEIGHT 21
#define GRID_BYTE_SIZE                                                         \
  ((GRID_WIDTH - 1) * (GRID_HEIGHT - 1) * sizeof(unsigned int))

#define GRID_START_X -0.256f
#define GRID_START_Y 0.607f
#define TILE_HEIGHT 0.06735f
#define TILE_WIDTH 0.0627f

void initGridContents();
void addBlockPositionsToGrid(const fuhtramino *block);
int *checkLines();
bool isDownClear(const fuhtramino *block);
bool isLeftClear(const fuhtramino *block);
bool isRightClear(const fuhtramino *block);
bool isBlockPositionValid(const fuhtramino *block);
unsigned int *getGridContents();
void destroyGridContents();
void updateGridLineClear(unsigned int *lineIndices, unsigned int count,
                         unsigned int animationStep);
void shiftGridDown(unsigned int *lineIndices, unsigned int count);
void coverGridLine(unsigned int lineIndex, unsigned int value);

#endif // GRID_H