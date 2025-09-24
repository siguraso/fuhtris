#include "fuhtramino.h"
#include "grid.h"
#include "random.h"

#include <stdio.h>
#include <stdlib.h>

fuhtramino *currentBlock;

fuhtramino *getCurrentBlock() {
  return currentBlock;
}

void setCurrentBlock(fuhtramino *block) {
  currentBlock = block;
}

void createFuhtramino(const int type) {
  // Free the previous block if it exists
  if (currentBlock != NULL) {
    free(currentBlock);
  }

  fuhtramino *newBlock = malloc(sizeof(fuhtramino));
  if (newBlock == NULL) {
    printf("Error: Failed to allocate memory for fuhtramino\n");
    currentBlock = NULL;
    return;
  }

  // block type
  newBlock->blockType = type;

  // next block type, this is used to spawn the next block
  newBlock->next = getRandomInt(0, 6);

  switch (type) {
  case BLOCK_TYPE_I: // I block
    // block positions
    newBlock->x1 = 3;
    newBlock->y1 = 0;

    newBlock->x2 = 4;
    newBlock->y2 = 0;

    newBlock->x3 = 5;
    newBlock->y3 = 0;

    newBlock->x4 = 6;
    newBlock->y4 = 0;

    // rotation
    newBlock->rotation = 0;

    // pivot point
    newBlock->pivotX = newBlock->x3;
    newBlock->pivotY = newBlock->y3;

    newBlock->textureType = TEXTURE_T_O_I;

    break;

  case BLOCK_TYPE_J: // J block
    newBlock->x1 = 4;
    newBlock->y1 = 0;

    newBlock->x2 = 5;
    newBlock->y2 = 0;

    newBlock->x3 = 6;
    newBlock->y3 = 0;

    newBlock->x4 = 6;
    newBlock->y4 = 1;
    // block rotation
    newBlock->rotation = 0;

    // pivot point
    newBlock->pivotX = newBlock->x2;
    newBlock->pivotY = newBlock->y2;

    newBlock->textureType = TEXTURE_S_J;

    break;

  case BLOCK_TYPE_L: // L block
    // block positions
    newBlock->x1 = 4;
    newBlock->y1 = 0;

    newBlock->x2 = 5;
    newBlock->y2 = 0;

    newBlock->x3 = 6;
    newBlock->y3 = 0;

    newBlock->x4 = 4;
    newBlock->y4 = 1;

    // block rotation
    newBlock->rotation = 0;

    // pivot point
    newBlock->pivotX = newBlock->x2;
    newBlock->pivotY = newBlock->y2;

    newBlock->textureType = TEXTURE_Z_L;

    break;

  case BLOCK_TYPE_O: // O block
    newBlock->x1 = 4;
    newBlock->y1 = 0;

    newBlock->x2 = 5;
    newBlock->y2 = 0;

    newBlock->x3 = 4;
    newBlock->y3 = 1;

    newBlock->x4 = 5;
    newBlock->y4 = 1;

    // block rotation
    newBlock->rotation = 0;

    // pivot point, this block does not rotate, so the pivot point will never be
    // accessed
    newBlock->pivotX = 0;
    newBlock->pivotY = 0;

    newBlock->textureType = TEXTURE_T_O_I;

    break;

  case BLOCK_TYPE_T: // T block
    newBlock->x1 = 4;
    newBlock->y1 = 0;

    newBlock->x2 = 5;
    newBlock->y2 = 0;

    newBlock->x3 = 6;
    newBlock->y3 = 0;

    newBlock->x4 = 5;
    newBlock->y4 = 1;

    // block rotation
    newBlock->rotation = 0;

    // pivot point
    newBlock->pivotX = newBlock->x2;
    newBlock->pivotY = newBlock->y2;

    newBlock->textureType = TEXTURE_T_O_I;

    break;

  case BLOCK_TYPE_S: // S block
    newBlock->x1 = 6;
    newBlock->y1 = 0;

    newBlock->x2 = 5;
    newBlock->y2 = 0;

    newBlock->x3 = 5;
    newBlock->y3 = 1;

    newBlock->x4 = 4;
    newBlock->y4 = 1;

    // block rotation
    newBlock->rotation = 0;

    // pivot point
    newBlock->pivotX = newBlock->x4;
    newBlock->pivotY = newBlock->y4;

    newBlock->textureType = TEXTURE_S_J;

    break;

  default: // Z block
    newBlock->x1 = 4;
    newBlock->y1 = 0;

    newBlock->x2 = 5;
    newBlock->y2 = 0;

    newBlock->x3 = 5;
    newBlock->y3 = 1;

    newBlock->x4 = 6;
    newBlock->y4 = 1;

    // block rotation
    newBlock->rotation = 0;

    // pivot point
    newBlock->pivotX = newBlock->x4;
    newBlock->pivotY = newBlock->y4;

    newBlock->textureType = TEXTURE_Z_L;

    break;
  }

  // set the current block to the new block
  currentBlock = newBlock;
}

void createFirstFuhtramino() {
  const int type = getRandomInt(0, 6);

  createFuhtramino(type);
}

void moveFuhtramino(fuhtramino *block, const int dx, const int dy) {
  block->x1 += dx;
  block->y1 += dy;

  block->x2 += dx;
  block->y2 += dy;

  block->x3 += dx;
  block->y3 += dy;

  block->x4 += dx;
  block->y4 += dy;

  // update the pivot point
  block->pivotX += dx;
  block->pivotY += dy;
}

// rotation

void turnFuhtraminoLeft(fuhtramino *block);
void turnFuhtraminoRight(fuhtramino *block);
bool canRotateLeft(fuhtramino *block);
bool canRotateRight(fuhtramino *block);

void turnFuhtraminoLeft(fuhtramino *block) {
  // i, s and z blocks only have one rotation, so we need to change
  if (((block->blockType == BLOCK_TYPE_I || block->blockType == BLOCK_TYPE_Z) &&
       block->rotation == 1) ||
      (block->blockType == BLOCK_TYPE_S && block->rotation == 0)) {
    turnFuhtraminoRight(block);
  } else if (block->blockType != BLOCK_TYPE_O) {
    float *coords = malloc(8 * sizeof(unsigned int));

    coords[0] = block->x1;
    coords[1] = block->y1;

    coords[2] = block->x2;
    coords[3] = block->y2;

    coords[4] = block->x3;
    coords[5] = block->y3;

    coords[6] = block->x4;
    coords[7] = block->y4;

    // transform the coordinates around the pivot point (transformation matrixes
    // make my head hurt)
    block->x1 = block->pivotX - (coords[1] - block->pivotY);
    block->y1 = block->pivotY + (coords[0] - block->pivotX);

    block->x2 = block->pivotX - (coords[3] - block->pivotY);
    block->y2 = block->pivotY + (coords[2] - block->pivotX);

    block->x3 = block->pivotX - (coords[5] - block->pivotY);
    block->y3 = block->pivotY + (coords[4] - block->pivotX);

    block->x4 = block->pivotX - (coords[7] - block->pivotY);
    block->y4 = block->pivotY + (coords[6] - block->pivotX);

    // update the block rotation
    block->rotation = (block->rotation + 1) % 4;

    free(coords);

    // shift the z and s blocks
    if (block->blockType == BLOCK_TYPE_S || block->blockType == BLOCK_TYPE_Z) {
      block->x1--;
      block->x2--;
      block->x3--;
      block->x4--;
      block->pivotX--;
    }
  }
}

void turnFuhtraminoRight(fuhtramino *block) {
  if (((block->blockType == BLOCK_TYPE_I || block->blockType == BLOCK_TYPE_Z) &&
       block->rotation == 0) ||
      (block->blockType == BLOCK_TYPE_S && block->rotation == 3)) {
    turnFuhtraminoLeft(block);
  } else if (block->blockType != BLOCK_TYPE_O) {
    float *coords = malloc(8 * sizeof(unsigned int));

    coords[0] = block->x1;
    coords[1] = block->y1;

    coords[2] = block->x2;
    coords[3] = block->y2;

    coords[4] = block->x3;
    coords[5] = block->y3;

    coords[6] = block->x4;
    coords[7] = block->y4;

    // transform the coordinates around the pivot point (transformation matrixes
    // make my head hurt)
    block->x1 = block->pivotX + (coords[1] - block->pivotY);
    block->y1 = block->pivotY - (coords[0] - block->pivotX);

    block->x2 = block->pivotX + (coords[3] - block->pivotY);
    block->y2 = block->pivotY - (coords[2] - block->pivotX);

    block->x3 = block->pivotX + (coords[5] - block->pivotY);
    block->y3 = block->pivotY - (coords[4] - block->pivotX);

    block->x4 = block->pivotX + (coords[7] - block->pivotY);
    block->y4 = block->pivotY - (coords[6] - block->pivotX);

    // update the block rotation
    if (block->rotation > 0) {
      block->rotation = block->rotation - 1;
    } else {
      block->rotation = 3;
    }

    free(coords);

    // shift the z and s blocks
    if (block->blockType == BLOCK_TYPE_Z || block->blockType == BLOCK_TYPE_S) {
      block->x1++;
      block->x2++;
      block->x3++;
      block->x4++;
      block->pivotX++;
    }
  }
}

bool canRotateLeft(fuhtramino *block) {
  // Check if the block can rotate left
  fuhtramino tempBlock = *block;
  turnFuhtraminoLeft(&tempBlock);
  return isBlockPositionValid(&tempBlock);
}

bool canRotateRight(fuhtramino *block) {
  // Check if the block can rotate right
  fuhtramino tempBlock = *block;
  turnFuhtraminoRight(&tempBlock);
  return isBlockPositionValid(&tempBlock);
}
