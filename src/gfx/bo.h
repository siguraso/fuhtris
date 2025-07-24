#ifndef BO_H
#define BO_H

#include <stdbool.h>
#include <stddef.h>

enum BufferObjectType { VERTEX_BUFFER, INDEX_BUFFER };

struct BO {
  unsigned int id;
  enum BufferObjectType type;
  bool isDynamic;  // Indicates if the buffer is dynamic (e.g., for vertex data)
  size_t size;     // Size of the buffer in elements (e.g., number of vertices)
  size_t byteSize; // Size of the buffer in bytes
};

struct BO *createBO(enum BufferObjectType type, bool isDynamic);
void initBOData(struct BO *bo, const void *data, size_t byteSize);
void updateBOData(struct BO *bo, const void *data, size_t byteSize);
void updateBODataFromOffset(struct BO *bo, const void *data,
                            size_t newDataByteSize, size_t startOffset);
void bindBO(struct BO *bo);
void destroyBO(struct BO *bo);

#endif // BO_H
