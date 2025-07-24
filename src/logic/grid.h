#ifndef GRID_H
#define GRID_H

#include "fuhtramino.h"
#include <stdbool.h>

#define GRID_WIDTH 11
#define GRID_HEIGHT 21
#define GRID_BYTE_SIZE                                                         \
  ((GRID_WIDTH - 1) * (GRID_HEIGHT - 1) * sizeof(unsigned int))

#define GRID_START_X -0.257f
#define GRID_START_Y 0.608f
#define TILE_HEIGHT 0.0675f
#define TILE_WIDTH 0.0631f

void initGridContents();
void addBlockPositionsToGrid(const fuhtramino *block);
int checkLines(int *score, int currentLevel);
bool isDownClear(const fuhtramino *block);
bool isLeftClear(const fuhtramino *block);
bool isRightClear(const fuhtramino *block);
unsigned int *getGridContents();
void destroyGridContents();

#endif // GRID_H