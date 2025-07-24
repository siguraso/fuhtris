#include "bo.h"
#include "glad/glad.h"
#include <stdio.h>
#include <stdlib.h>

void bindBO(struct BO *bo) {
  if (bo == NULL) {
    printf("Error: Cannot bind NULL buffer object\n");
    return;
  }

  if (bo->id == 0) {
    printf("Error: Cannot bind buffer object with invalid ID\n");
    return;
  }

  glBindBuffer(bo->type == VERTEX_BUFFER ? GL_ARRAY_BUFFER
                                         : GL_ELEMENT_ARRAY_BUFFER,
               bo->id);
}

void destroyBO(struct BO *bo) {
  if (bo == NULL) {
    printf("Warning: Attempted to destroy NULL buffer object\n");
    return;
  }

  if (bo->id != 0) {
    glDeleteBuffers(1, &bo->id);
  }
  free(bo);
}

struct BO *createBO(enum BufferObjectType type, bool isDynamic) {
  struct BO *bo = calloc(1, sizeof(struct BO));
  if (bo == NULL) {
    printf("Error: Memory allocation failed in createBO\n");
    return NULL;
  }

  glGenBuffers(1, &bo->id);

  GLenum error = glGetError();
  if (error != GL_NO_ERROR) {
    printf("OpenGL error in createBO: 0x%x\n", error);
    free(bo);
    return NULL;
  }

  if (bo->id == 0) {
    printf("Error: glGenBuffers returned invalid buffer ID\n");
    free(bo);
    return NULL;
  }

  bo->type = type;
  bo->isDynamic = isDynamic;
  bo->size = 0;

  return bo;
}

void initBOData(struct BO *bo, const void *data, size_t byteSize) {
  if (bo == NULL) {
    printf("ts is NULL lmao\n");
    return;
  }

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

void updateBODataFromOffset(struct BO *bo, const void *data,
                            size_t newDataByteSize, size_t startOffset) {
  if (bo == NULL) {
    printf("Error: Cannot update NULL buffer object\n");
    return;
  }

  bindBO(bo);

  size_t typeSize =
      bo->type == VERTEX_BUFFER ? sizeof(float) : sizeof(unsigned int);

  glBufferSubData(bo->type == VERTEX_BUFFER ? GL_ARRAY_BUFFER
                                            : GL_ELEMENT_ARRAY_BUFFER,
                  startOffset, newDataByteSize, data);

  // Update the total buffer size only if the new data extends beyond the
  // current size
  size_t newTotalByteSize = startOffset + newDataByteSize;
}
