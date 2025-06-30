#include "fuhtramino.h"
#include "random.c"

fuhtramino* createFuhtramino() {
    fuhtramino* newBlock = malloc(sizeof(fuhtramino));

    // TODO add the rest of the blocks
    const int type = getRandomInt(0, 3);

    switch (type) {
    case 0: // I block
        newBlock->x1 = 4;
        newBlock->y1 = 0;
        newBlock->x2 = 5;
        newBlock->y2 = 0;
        newBlock->x3 = 6;
        newBlock->y3 = 0;
        newBlock->x4 = 7;
        newBlock->y4 = 0;
        break;
    case 1: // J block
        newBlock->x1 = 4;
        newBlock->y1 = 0;

        newBlock->x2 = 4;
        newBlock->y2 = 1;

        newBlock->x3 = 5;
        newBlock->y3 = 1;

        newBlock->x4 = 6;
        newBlock->y4 = 1;
        break;
    case 2: // L block
        newBlock->x1 = 4;
        newBlock->y1 = 0;

        newBlock->x2 = 5;
        newBlock->y2 = 0;

        newBlock->x3 = 6;
        newBlock->y3 = 0;

        newBlock->x4 = 6;
        newBlock->y4 = 1;
        break;
    default: // O block
        newBlock->x1 = 4;
        newBlock->y1 = 0;

        newBlock->x2 = 5;
        newBlock->y2 = 0;

        newBlock->x3 = 4;
        newBlock->y3 = 1;

        newBlock->x4 = 5;
        newBlock->y4 = 1;
        break;
    }

    return newBlock;
}

void moveFuhtramino(fuhtramino* block, int dx, int dy) {
    block->x1 += dx;
    block->y1 += dy;
    block->x2 += dx;
    block->y2 += dy;
    block->x3 += dx;
    block->y3 += dy;
    block->x4 += dx;
    block->y4 += dy;
}
