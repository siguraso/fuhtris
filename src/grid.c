#include <glad/glad.h>
#include <stdio.h>

//
// Created by Sigurd Andris Sørengen on 24/06/2025.
//

const int GRID_WIDTH = 11;
const int GRID_HEIGHT = 21;

unsigned int VAO, VBO, EBO;

// vertices for the grid, each point is a vertex which has 3 coordinates (x, y, z), as well as 6
// texture coordinates at the end of the array
float vertices[11 * 21 * 3 + 6];

// each triangle has 3 vertices, and each square has 2 triangles and 6
int indices[10 * 20 * 3 * 2];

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
    const float tileHeight = 0.075f;
    for (int j = 0; j < GRID_WIDTH; j++) {
      const float tileWidth = 0.06f;
      // create points for the grid
      const float currentX = gridWidth + (j * tileWidth);

      vertices[pointIndex * 3] = currentX; // x coordinate

      vertices[pointIndex * 3 + 1] = gridHeight; // y coordinate

      vertices[pointIndex * 3 + 2] = 0.0f; // z coordinate

      printf("Point %d: (%f, %f, %f)\n", pointIndex, vertices[pointIndex * 3],
             vertices[pointIndex * 3 + 1], vertices[pointIndex * 3 + 2]);

      pointIndex++;
    }
    gridHeight = gridHeight - tileHeight;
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
      printf("triangle 1: ");

      // first triangle
      indices[index++] = i * 11 + j;
      indices[index++] = i * 11 + j + 1;
      indices[index++] = (i + 1) * 11 + j;
      printf("%d %d %d\n", indices[index - 3], indices[index - 2], indices[index - 1]);

      printf("triangle 2: ");

      // second triangle
      indices[index++] = i * 11 + j + 1;
      indices[index++] = (i + 1) * 11 + j + 1;
      indices[index++] = (i + 1) * 11 + j;
      printf("%d %d %d\n", indices[index - 3], indices[index - 2], indices[index - 1]);
    }
  }

  glGenBuffers(1, &EBO);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
}
