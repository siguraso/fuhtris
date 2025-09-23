#include "cursor.h"
#include "../../gfx/texture.h"
#include "../../globalelements/text.h"
#include "stdlib.h"
#include <glad/glad.h>

struct VAO *createCursorVAO() {
  float vertices[28];

  // x, y, u, v, r, g, b

  // top right
  vertices[0] = BOX_START_X + BOX_WIDTH;
  vertices[1] = BOX_START_Y;
  vertices[2] = 0.05f;
  vertices[3] = 0.05f;
  vertices[4] = CURSOR_YELLOW_R;
  vertices[5] = CURSOR_YELLOW_G;
  vertices[6] = CURSOR_YELLOW_B;

  // bottom right
  vertices[7] = BOX_START_X + BOX_WIDTH;
  vertices[8] = BOX_START_Y - BOX_HEIGHT;
  vertices[9] = 0.05f;
  vertices[10] = 0.0f;
  vertices[11] = CURSOR_YELLOW_R;
  vertices[12] = CURSOR_YELLOW_G;
  vertices[13] = CURSOR_YELLOW_B;

  // bottom left
  vertices[14] = BOX_START_X;
  vertices[15] = BOX_START_Y - BOX_HEIGHT;
  vertices[16] = 0.0f;
  vertices[17] = 0.0f;
  vertices[18] = CURSOR_YELLOW_R;
  vertices[19] = CURSOR_YELLOW_G;
  vertices[20] = CURSOR_YELLOW_B;

  // top left
  vertices[21] = BOX_START_X;
  vertices[22] = BOX_START_Y;
  vertices[23] = 0.0f;
  vertices[24] = 0.05f;
  vertices[25] = CURSOR_YELLOW_R;
  vertices[26] = CURSOR_YELLOW_G;
  vertices[27] = CURSOR_YELLOW_B;

  unsigned int indices[] = {0, 1, 3, 1, 2, 3};

  struct VAO *vao = createVAO();

  struct BO *vbo = createBO(VERTEX_BUFFER, true);
  initBOData(vbo, vertices, 28 * sizeof(float));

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

void updateCursorVAO(struct VAO *vao, int levelPos) {
  float xOffset = (levelPos % 5) * LEVEL_BOX_SPACING_X;
  float yOffset = (levelPos / 5) * LEVEL_BOX_SPACING_Y;

  float vertices[28];

  // x, y, u, v, r, g, b
  float extraSpacingEndX = 0.0f;
  float extraSpacingStartX = 0.0f;

  if (levelPos == 4 || levelPos == 9) {
    extraSpacingEndX = LEVEL_4_9_EXTRA_SPACING_END_X;
    extraSpacingStartX = LEVEL_4_9_EXTRA_SPACING_START_X;
  }

  float lineYDiff = levelPos >= 5 ? SECOND_LINE_Y_DIFF : 0.0f;

  // top right
  vertices[0] = BOX_START_X + BOX_WIDTH + xOffset + extraSpacingEndX;
  vertices[1] = BOX_START_Y - yOffset - lineYDiff;
  vertices[2] = 0.05f;
  vertices[3] = 0.05f;
  vertices[4] = CURSOR_YELLOW_R;
  vertices[5] = CURSOR_YELLOW_G;
  vertices[6] = CURSOR_YELLOW_B;

  // bottom right
  vertices[7] = BOX_START_X + BOX_WIDTH + xOffset + extraSpacingEndX;
  vertices[8] = BOX_START_Y - BOX_HEIGHT - yOffset;
  vertices[9] = 0.05f;
  vertices[10] = 0.0f;
  vertices[11] = CURSOR_YELLOW_R;
  vertices[12] = CURSOR_YELLOW_G;
  vertices[13] = CURSOR_YELLOW_B;

  // bottom left
  vertices[14] = BOX_START_X + xOffset + extraSpacingStartX;
  vertices[15] = BOX_START_Y - BOX_HEIGHT - yOffset;
  vertices[16] = 0.0f;
  vertices[17] = 0.0f;
  vertices[18] = CURSOR_YELLOW_R;
  vertices[19] = CURSOR_YELLOW_G;
  vertices[20] = CURSOR_YELLOW_B;

  // top left
  vertices[21] = BOX_START_X + xOffset + extraSpacingStartX;
  vertices[22] = BOX_START_Y - yOffset - lineYDiff;
  vertices[23] = 0.0f;
  vertices[24] = 0.05f;
  vertices[25] = CURSOR_YELLOW_R;
  vertices[26] = CURSOR_YELLOW_G;
  vertices[27] = CURSOR_YELLOW_B;

  bindVAO(vao);
  updateBOData(vao->vertexBuffer, vertices, 28 * sizeof(float));
}