#ifndef CURSOR_H
#define CURSOR_H

#include "../../gfx/vao.h"

#define BOX_START_X -0.608f
#define BOX_START_Y 0.3f

#define BOX_WIDTH 0.131f
#define BOX_HEIGHT 0.37f

#define LEVEL_4_9_EXTRA_SPACING_END_X 0.009f
#define LEVEL_4_9_EXTRA_SPACING_START_X -0.002f

#define SECOND_LINE_Y_DIFF 0.02f

#define LEVEL_BOX_SPACING_X 0.125f
#define LEVEL_BOX_SPACING_Y 0.121f

#define CURSOR_YELLOW_R 252.0f / 255.0f
#define CURSOR_YELLOW_G 152.0f / 255.0f
#define CURSOR_YELLOW_B 56.0f / 255.0f

struct VAO *createCursorVAO(int levelPos);

void updateCursorVAO(struct VAO *vao, int levelPos);

#endif