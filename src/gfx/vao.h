#ifndef VAO_H
#define VAO_H

#include "bo.h"
#include "texture.h"

struct VAO {
  unsigned int id;
  unsigned int indexCount; // Number of vertices in the VAO

  struct BO *vertexBuffer;           // Reference to vertex buffer for cleanup
  struct BO *indexBuffer;            // Reference to index buffer for cleanup
  struct TextureAtlas *textureAtlas; // Optional texture atlas for the VAO
};

struct VAO *createVAO();
void initVAO(struct VAO *vao, struct BO *vertexBuffer, struct BO *indexBuffer,
             struct TextureAtlas *textureAtlas, size_t indexCount);
void bindVAO(struct VAO *vao);
void destroyVAO(struct VAO *vao);
void incrementVAOIndexCount(struct VAO *vao, size_t count);
void setVAOIndexCount(struct VAO *vao, size_t count);

#endif // VAO_H
