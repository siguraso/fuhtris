#include "cursor.h"
#include "../../gfx/texture.h"
#include "../../globalelements/text.h"
#include "stdlib.h"
#include <glad/glad.h>

struct VAO *createCursorVAO() {
  float vertices[28];

  // x, y, u, v, r, g, b
  vertices[0] = 0.5f;
  vertices[1] = 0.5f;
  vertices[2] = 0.05f;
  vertices[3] = 0.05f;
  vertices[4] = DEFAULT_RED_R;
  vertices[5] = DEFAULT_RED_G;
  vertices[6] = DEFAULT_RED_B;

  vertices[7] = 0.5f;
  vertices[8] = -0.5f;
  vertices[9] = 0.05f;
  vertices[10] = 0.0f;
  vertices[11] = DEFAULT_RED_R;
  vertices[12] = DEFAULT_RED_G;
  vertices[13] = DEFAULT_RED_B;

  vertices[14] = -0.5f;
  vertices[15] = -0.5f;
  vertices[16] = 0.0f;
  vertices[17] = 0.0f;
  vertices[18] = DEFAULT_RED_R;
  vertices[19] = DEFAULT_RED_G;
  vertices[20] = DEFAULT_RED_B;

  vertices[21] = -0.5f;
  vertices[22] = 0.5f;
  vertices[23] = 0.0f;
  vertices[24] = 0.05f;
  vertices[25] = DEFAULT_RED_R;
  vertices[26] = DEFAULT_RED_G;
  vertices[27] = DEFAULT_RED_B;

  unsigned int indices[] = {0, 1, 3, 1, 2, 3};

  struct VAO *vao = createVAO();

  struct BO *vbo = createBO(VERTEX_BUFFER, true);
  initBOData(vbo, vertices, 32 * sizeof(float));

  struct BO *bo = createBO(INDEX_BUFFER, false);
  initBOData(bo, indices, sizeof(indices));

  initVAO(vao, vbo, bo, getTextAtlas(), 6);

  // set pointer attributes

  bindVAO(vao);

  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void *)0);

  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(float),
                        (void *)(2 * sizeof(float)));

  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float),
                        (void *)(4 * sizeof(float)));

  glBindVertexArray(0);

  return vao;
}