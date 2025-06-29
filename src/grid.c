#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

//
// Created by Sigurd Andris Sørengen on 24/06/2025.
//

#define GRID_WIDTH  11
#define GRID_HEIGHT 21
#define GRID_BYTE_SIZE ((GRID_WIDTH - 1) * (GRID_HEIGHT - 1) * sizeof(unsigned int))
#define TILE_HEIGHT 0.075f
#define TILE_WIDTH  0.06f

unsigned int VAO, VBO, EBO;

// vertices for the grid, each point is a vertex which has 3 coordinates (x, y, z)
float vertices[11 * 21 * 3];

// each triangle has 3 vertices, and each square has 2 triangles and 6
int indices[10 * 20 * 3 * 2];

// the contents of the grid, each point can be 0 (empty) or 1 (filled)
unsigned int* gridContents;

void initGridContents() {
  // Initialize the grid contents to 0 (empty)
  gridContents = malloc(GRID_BYTE_SIZE);

  for (int i = 0; i < (GRID_WIDTH - 1) * (GRID_HEIGHT - 1); i++) {
    gridContents[i] = 0;
  }
}

void drawGrid(const unsigned int shaderProgram) {
  glUseProgram(shaderProgram);
  glBindVertexArray(VAO);


  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(indices[0]), GL_UNSIGNED_INT, 0);
}

void initiateGridVertices() {
  float gridHeight = 0.75f; // starting y
  const float gridWidth = -0.36f; // starting x

  int pointIndex = 0;

  for (int i = 0; i < GRID_HEIGHT; i++) {
    for (int j = 0; j < GRID_WIDTH; j++) {
      // create points for the grid
      const float currentX = gridWidth + (j * TILE_WIDTH);

      vertices[pointIndex * 3] = currentX; // x coordinate

      vertices[pointIndex * 3 + 1] = gridHeight; // y coordinate

      vertices[pointIndex * 3 + 2] = 0.0f; // z coordinate

      pointIndex++;
    }
    gridHeight = gridHeight - TILE_HEIGHT;
  }

  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);

  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void initiateGridIndices() {
  // This function will create the indices for the grid
  // The grid is made up of squares, each square has 2 triangles
  // Each triangle has 3 vertices, so each square has 6 indices

  int index = 0;
  for (int i = 0; i < GRID_HEIGHT - 1; i++) {
    for (int j = 0; j < GRID_WIDTH - 1; j++) {
      // first triangle
      indices[index++] = i * 11 + j;
      indices[index++] = i * 11 + j + 1;
      indices[index++] = (i + 1) * 11 + j;

      // second triangle
      indices[index++] = i * 11 + j + 1;
      indices[index++] = (i + 1) * 11 + j + 1;
      indices[index++] = (i + 1) * 11 + j;
    }
  }

  glGenBuffers(1, &EBO);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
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
