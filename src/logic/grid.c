#include "grid.h"
#include "score.h"
#include <stdio.h>
#include <stdlib.h>

unsigned int *gridContents;

void initGridContents() {
  gridContents = calloc(GRID_BYTE_SIZE, 1);
  if (gridContents == NULL) {
    printf("Error: Failed to allocate memory for grid contents\n");
    return;
  }
}

void destroyGridContents() {
  // Free the grid contents
  free(gridContents);
  gridContents = NULL;
}

void updateGridLineClear(unsigned int *lineIndices, unsigned int count,
                         unsigned int animationStep) {

  for (int i = 0; i < count; i++) {
    unsigned int blockToRemove1 =
        lineIndices[i] * (GRID_WIDTH - 1) - 1 + 5 - animationStep;
    unsigned int blockToRemove2 =
        lineIndices[i] * (GRID_WIDTH - 1) - 1 + 6 + animationStep;

    gridContents[blockToRemove1] = 0;
    gridContents[blockToRemove2] = 0;
  }
}

void shiftGridDown(unsigned int *lineIndices, unsigned int count) {
  for (int i = 0; i < count; i++) {
    unsigned int lineIndex = lineIndices[i];
    for (int shiftY = lineIndex; shiftY > 0; shiftY--) {
      for (int x = 0; x < GRID_WIDTH - 1; x++) {
        gridContents[shiftY * (GRID_WIDTH - 1) + x] =
            gridContents[(shiftY - 1) * (GRID_WIDTH - 1) + x];
      }
    }
    for (int x = 0; x < GRID_WIDTH - 1; x++) {
      gridContents[x] = 0;
    }
  }
}

void addBlockPositionsToGrid(const fuhtramino *block) {
  if (block->x1 >= 0 && block->x1 < (GRID_WIDTH - 1) && block->y1 >= 0 &&
      block->y1 < (GRID_HEIGHT - 1) && block->x2 >= 0 &&
      block->x2 < (GRID_WIDTH - 1) && block->y2 >= 0 &&
      block->y2 < (GRID_HEIGHT - 1) && block->x3 >= 0 &&
      block->x3 < (GRID_WIDTH - 1) && block->y3 >= 0 &&
      block->y3 < (GRID_HEIGHT - 1) && block->x4 >= 0 &&
      block->x4 < (GRID_WIDTH - 1) && block->y4 >= 0 &&
      block->y4 < (GRID_HEIGHT - 1)) {

    int textureType = block->textureType; // get the texture type of the block
                                          // so the program can
    // render the block with the correct texture
    gridContents[block->y1 * (GRID_WIDTH - 1) + block->x1] = textureType;
    gridContents[block->y2 * (GRID_WIDTH - 1) + block->x2] = textureType;
    gridContents[block->y3 * (GRID_WIDTH - 1) + block->x3] = textureType;
    gridContents[block->y4 * (GRID_WIDTH - 1) + block->x4] = textureType;
  } else {
    printf("Error: Block position out of bounds\n");
  }
}

// This function checks for completed lines in the grid, removes them, and
// returns the index of the cleared lines
int *checkLines() {
  int rowCount = 0;
  int *rows = malloc(4 * sizeof(int));

  for (int i = 0; i < 4; i++) {
    rows[i] = -1;
  }

  for (int y = 0; y < GRID_HEIGHT - 1; y++) {
    // counts the amount of blocks in the row
    int blockCount = 0;
    // check one row
    for (int x = 0; x < GRID_WIDTH - 1; x++) {
      if (gridContents[y * (GRID_WIDTH - 1) + x] > 0) {
        blockCount++;
      }
    }
    if (blockCount == GRID_WIDTH - 1) {
      rowCount++;
      rows[rowCount - 1] = y;
    }
  }

  if (rowCount == 0) {
    free(rows);
    return NULL;
  }

  return rows;
}

void coverGridLine(unsigned int lineIndex, unsigned int value) {
  for (int x = 0; x < GRID_WIDTH - 1; x++) {
    gridContents[lineIndex * (GRID_WIDTH - 1) + x] = value;
  }
}

bool isLeftClear(const fuhtramino *block) {
  // check if all blocks in the fuhtramino are clear to the left
  return (block->x1 > 0 &&
          gridContents[block->y1 * (GRID_WIDTH - 1) + (block->x1 - 1)] == 0) &&
         (block->x2 > 0 &&
          gridContents[block->y2 * (GRID_WIDTH - 1) + (block->x2 - 1)] == 0) &&
         (block->x3 > 0 &&
          gridContents[block->y3 * (GRID_WIDTH - 1) + (block->x3 - 1)] == 0) &&
         (block->x4 > 0 &&
          gridContents[block->y4 * (GRID_WIDTH - 1) + (block->x4 - 1)] == 0);
}

bool isRightClear(const fuhtramino *block) {
  // grid width - 2 because the gridContents array is (GRID_WIDTH - 1) wide,
  // and when a block is at the edge its at position (GRID_WIDTH - 2)
  return (block->x1 < GRID_WIDTH - 2 &&
          gridContents[block->y1 * (GRID_WIDTH - 1) + (block->x1 + 1)] == 0) &&
         (block->x2 < GRID_WIDTH - 2 &&
          gridContents[block->y2 * (GRID_WIDTH - 1) + (block->x2 + 1)] == 0) &&
         (block->x3 < GRID_WIDTH - 2 &&
          gridContents[block->y3 * (GRID_WIDTH - 1) + (block->x3 + 1)] == 0) &&
         (block->x4 < GRID_WIDTH - 2 &&
          gridContents[block->y4 * (GRID_WIDTH - 1) + (block->x4 + 1)] == 0);
}

bool isDownClear(const fuhtramino *block) {
  return (block->y1 < GRID_HEIGHT - 2 &&
          gridContents[(block->y1 + 1) * (GRID_WIDTH - 1) + block->x1] == 0) &&
         (block->y2 < GRID_HEIGHT - 2 &&
          gridContents[(block->y2 + 1) * (GRID_WIDTH - 1) + block->x2] == 0) &&
         (block->y3 < GRID_HEIGHT - 2 &&
          gridContents[(block->y3 + 1) * (GRID_WIDTH - 1) + block->x3] == 0) &&
         (block->y4 < GRID_HEIGHT - 2 &&
          gridContents[(block->y4 + 1) * (GRID_WIDTH - 1) + block->x4] == 0);
}

unsigned int *getGridContents() {
  return gridContents;
}

bool isBlockPositionValid(const fuhtramino *block) {
  // clearance on the top of the grid
  return (block->x1 >= 0 && block->x1 < (GRID_WIDTH - 1) && block->x2 >= 0 &&
          block->x2 < (GRID_WIDTH - 1) && block->x3 >= 0 &&
          block->x3 < (GRID_WIDTH - 1) && block->x4 >= 0 &&
          block->x4 < (GRID_WIDTH - 1) && block->y1 < (GRID_HEIGHT - 1) &&
          block->y2 < (GRID_HEIGHT - 1) && block->y3 < (GRID_HEIGHT - 1) &&
          block->y4 < (GRID_HEIGHT - 1) &&
          gridContents[block->y1 * (GRID_WIDTH - 1) + block->x1] == 0 &&
          gridContents[block->y2 * (GRID_WIDTH - 1) + block->x2] == 0 &&
          gridContents[block->y3 * (GRID_WIDTH - 1) + block->x3] == 0 &&
          gridContents[block->y4 * (GRID_WIDTH - 1) + block->x4] == 0);
}