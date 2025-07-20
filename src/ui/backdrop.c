#include "backdrop.h"

#include <glad/glad.h>

unsigned int backVAO, backVBO, backEBO;

void initBackdropVertices() {
  // Define the vertices for the backdrop quad
  const float quadVertices[] = {
      -1.0f, 1.0f,  0.0f, 0.0f, // Top left
      1.0f,  1.0f,  1.0f, 0.0f, // Top right
      1.0f,  -1.0f, 1.0f, 1.0f, // Bottom right
      -1.0f, -1.0f, 0.0f, 1.0f  // Bottom left
  };

  const unsigned int quadIndices[] = {
      0, 1, 3, // First triangle
      1, 2, 3  // Second triangle
  };

  // Generate and bind backVAO, backVBO, and backEBO
  glGenVertexArrays(1, &backVAO);
  glGenBuffers(1, &backVBO);
  glGenBuffers(1, &backEBO);

  glBindVertexArray(backVAO);

  glBindBuffer(GL_ARRAY_BUFFER, backVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices,
               GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, backEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quadIndices), quadIndices,
               GL_STATIC_DRAW);

  // Set vertex attribute pointers
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)0); // Position
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));
  // Texture coords
  glEnableVertexAttribArray(1);
}

void drawBackdrop(const unsigned int shaderProgram,
                  const unsigned int backdropTexture) {
  // Use the shader program for the backdrop
  glUseProgram(shaderProgram);

  // Bind the texture
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, backdropTexture);

  // Bind the VAO and draw the backdrop quad
  glBindVertexArray(backVAO);
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

  // Unbind the VAO
  glBindVertexArray(0);
}
