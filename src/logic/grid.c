#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//
// Created by Sigurd Andris Sørengen on 24/06/2025.
//

#define GRID_WIDTH  11
#define GRID_HEIGHT 21
#define GRID_BYTE_SIZE ((GRID_WIDTH - 1) * (GRID_HEIGHT - 1) * sizeof(unsigned int))
#define TILE_HEIGHT 0.075f
#define TILE_WIDTH  0.06f

// the contents of the grid, each point can be 0 (empty) or 1 (filled)
unsigned int* gridContents;

void initGridContents() {
  // Initialize the grid contents to 0 (empty)
  gridContents = malloc(GRID_BYTE_SIZE);

  for (int i = 0; i < (GRID_WIDTH - 1) * (GRID_HEIGHT - 1); i++) {
    gridContents[i] = 0;
  }
}

void addBlockPositionToGrid(const int x, const int y) {
  // This function will add a block to the grid at the specified position
  // The block is represented by a 1 in the gridContents array
  if (x >= 0 && x < (GRID_WIDTH - 1) && y >= 0 && y < (GRID_HEIGHT - 1)) {
    gridContents[y * (GRID_WIDTH - 1) + x] = 1;
    for (int i = 0; i < (GRID_HEIGHT - 1); i++) {
      for (int j = 0; j < (GRID_WIDTH - 1); j++) {
        printf("%d ", gridContents[i * (GRID_WIDTH - 1) + j]);
      }
      printf("\n");
    }
    printf("\n");
  } else {
    printf("Error: Block position out of bounds\n");
  }
}

// This function checks for completed lines in the grid, removes them, and returns the number of
// lines removed.
int checkLines() {
  int rowCount = 0;
  for (int y = 0; y < GRID_HEIGHT - 1; y++) {
    // counts the amount of blocks in the row
    int blockCount = 0;
    // check one row
    for (int x = 0; x < GRID_WIDTH - 1; x++) {
      if (gridContents[y * (GRID_WIDTH - 1) + x] == 1) {
        blockCount++;
      }
    }
    // if the row is full, remove it
    if (blockCount == GRID_WIDTH - 1) {
      rowCount++;
      // shift all rows above this row down
      for (int shiftY = y; shiftY > 0; shiftY--) {
        for (int x = 0; x < GRID_WIDTH - 1; x++) {
          gridContents[shiftY * (GRID_WIDTH - 1) + x] =
            gridContents[(shiftY - 1) * (GRID_WIDTH - 1) + x];
        }
      }
      // clear the top row
      for (int x = 0; x < GRID_WIDTH - 1; x++) {
        gridContents[x] = 0;
      }
    }
  }

  return rowCount;
}


bool isLeftClear(const int x, const int y) {
  return (x > 0 && gridContents[y * (GRID_WIDTH - 1) + (x - 1)] == 0);
}

bool isRightClear(const int x, const int y) {
  // grid width - 2 because the gridContents array is (GRID_WIDTH - 1) wide, and when a block is
  // at the edge its at position (GRID_WIDTH - 2)
  return (x < GRID_WIDTH - 2 && gridContents[y * (GRID_WIDTH - 1) + (x + 1)] == 0);
}

bool isDownClear(const int x, const int y) {
  return (y < GRID_HEIGHT - 2 && gridContents[(y + 1) * (GRID_WIDTH - 1) + x] == 0);
}
