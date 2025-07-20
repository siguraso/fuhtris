#include "bo.h"
#include "glad/glad.h"
#include <stdlib.h>

void bindBO(struct BO *bo) {

  glBindBuffer(bo->type == VERTEX_BUFFER ? GL_ARRAY_BUFFER
                                         : GL_ELEMENT_ARRAY_BUFFER,
               bo->id);
}

void destroyBO(struct BO *bo) {
  glDeleteBuffers(1, &bo->id);
  free(bo);
}

struct BO *createBO(enum BufferObjectType type, bool isDynamic) {
  struct BO *bo = calloc(1, sizeof(struct BO));

  glGenBuffers(1, &bo->id);
  bo->type = type;           // Default type, can be changed later
  bo->isDynamic = isDynamic; // Default to static
  bo->size = 0;              // Initial size

  return bo;
}

void initBOData(struct BO *bo, const void *data, size_t byteSize) {
  bindBO(bo);

  size_t typeSize =
      bo->type == VERTEX_BUFFER ? sizeof(float) : sizeof(unsigned int);

  // Determine the size of the data based on the type
  bo->size = byteSize / typeSize;

  // Calculate byte size based on the type
  bo->byteSize = byteSize;

  glBufferData(
      bo->type == VERTEX_BUFFER ? GL_ARRAY_BUFFER : GL_ELEMENT_ARRAY_BUFFER,
      bo->byteSize, data, bo->isDynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
}

void updateBOData(struct BO *bo, const void *data, size_t byteSize) {
  bindBO(bo);

  size_t typeSize =
      bo->type == VERTEX_BUFFER ? sizeof(float) : sizeof(unsigned int);

  glBufferSubData(bo->type == VERTEX_BUFFER ? GL_ARRAY_BUFFER
                                            : GL_ELEMENT_ARRAY_BUFFER,
                  0, byteSize, data);

  bo->byteSize = byteSize;
  bo->size = byteSize / typeSize; // Update the size of the buffer
}
