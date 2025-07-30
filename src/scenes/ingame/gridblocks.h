#ifndef GRID_BLOCKS_H
#define GRID_BLOCKS_H

#include "../../gfx/vao.h"

#define MAX_VERTEX_BUFFER_SIZE                                                 \
  10 * 20 * 16 * sizeof(float) // 20 rows, 10 cols, 4 vertices per block, 4
                               // floats per vertex (x, y, u, v)

#define MAX_INDEX_BUFFER_SIZE                                                  \
  10 * 20 * 6 * sizeof(unsigned int) // 20 rows, 10 cols, 2 triangles per block,
                                     // 3 indices per triangle

struct VAO *createGridBlocksVAO();
void destroyGridBlocksVAO();
void addCurrentBlockToGridVAO(struct VAO *vao);
void refreshGridBlocksVAO(struct VAO *vao);

#endif // GRID_BLOCKS_H