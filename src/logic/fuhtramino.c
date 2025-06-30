#include "fuhtramino.h"
#include "random.c"
#include <math.h>

fuhtramino* createFuhtramino() {
    fuhtramino* newBlock = malloc(sizeof(fuhtramino));
    const int type = getRandomInt(0, 6);

    switch (type) {
        case 0: // I block
            // block positions
            newBlock->x1 = 4;
            newBlock->y1 = 0;

            newBlock->x2 = 5;
            newBlock->y2 = 0;

            newBlock->x3 = 6;
            newBlock->y3 = 0;

            newBlock->x4 = 7;
            newBlock->y4 = 0;

        // rotation
            newBlock->rotation = 0;

        // pivot point
        // TODO add pivot point

            break;

        case 1: // J block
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
            newBlock->pivotPoint[0] = 5 * TILE_WIDTH + 1 / 2 * TILE_WIDTH;
            newBlock->pivotPoint[1] = 1 / 2 * TILE_HEIGHT;


            break;

        case 2: // L block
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
            newBlock->pivotPoint[0] = 5 * TILE_WIDTH + 1 / 2 * TILE_WIDTH;
            newBlock->pivotPoint[1] = 1 / 2 * TILE_HEIGHT;

            break;

        case 3: // O block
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

        // pivot point
            newBlock->pivotPoint[0] = 5 * TILE_WIDTH;
            newBlock->pivotPoint[1] = TILE_HEIGHT;


            break;

        case 4: // T block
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
            newBlock->pivotPoint[0] = 5 * TILE_WIDTH + 1 / 2 * TILE_WIDTH;
            newBlock->pivotPoint[1] = 1 / 2 * TILE_HEIGHT;

            break;

        case 5: // S block
            newBlock->x1 = 4;
            newBlock->y1 = 0;

            newBlock->x2 = 5;
            newBlock->y2 = 0;

            newBlock->x3 = 4;
            newBlock->y3 = 1;

            newBlock->x4 = 3;
            newBlock->y4 = 1;
            break;


        default: // Z block
            newBlock->x1 = 5;
            newBlock->y1 = 0;

            newBlock->x2 = 4;
            newBlock->y2 = 0;

            newBlock->x3 = 5;
            newBlock->y3 = 1;

            newBlock->x4 = 6;
            newBlock->y4 = 1;
            break;
    }

    return newBlock;
}

void moveFuhtramino(fuhtramino* block, const int dx, const int dy) {
    block->x1 += dx;
    block->y1 += dy;

    block->x2 += dx;
    block->y2 += dy;

    block->x3 += dx;
    block->y3 += dy;

    block->x4 += dx;
    block->y4 += dy;

    // update the pivot point
    block->pivotPoint[0] += dx * TILE_WIDTH;
    block->pivotPoint[1] += dy * TILE_HEIGHT;
}

// This function rotates the block 90 degrees clockwise (A button in NES tetis)
void turnFuhtraminoLeft(fuhtramino* block) {
    float* coords = malloc(8 * sizeof(unsigned int));

    coords[0] = block->x1 * TILE_WIDTH;
    coords[1] = block->y1 * TILE_HEIGHT;

    coords[2] = block->x2 * TILE_WIDTH;
    coords[3] = block->y2 * TILE_HEIGHT;

    coords[4] = block->x3 * TILE_WIDTH;
    coords[5] = block->y3 * TILE_HEIGHT;

    coords[6] = block->x4 * TILE_WIDTH;
    coords[7] = block->y4 * TILE_HEIGHT;

    // transformation matrix piss (it makes my head hurt)
    block->x1 = (int)((block->pivotPoint[0] - (coords[1] - block->pivotPoint[1])) / TILE_WIDTH);
    block->y1 = (int)(block->pivotPoint[1] + (coords[0] - block->pivotPoint[0]) / TILE_HEIGHT);

    printf("block 1: (%d, %d)\n", block->x1, block->y1);

    block->x2 = (int)((block->pivotPoint[0] - (coords[3] - block->pivotPoint[1])) / TILE_WIDTH);
    block->y2 = (int)((block->pivotPoint[1] + (coords[2] - block->pivotPoint[0])) / TILE_HEIGHT);

    printf("block 2: (%d, %d)\n", block->x2, block->y2);

    block->x3 = (int)((block->pivotPoint[0] - (coords[5] - block->pivotPoint[1])) / TILE_WIDTH);
    block->y3 = (int)((block->pivotPoint[1] + (coords[4] - block->pivotPoint[0])) / TILE_HEIGHT);

    printf("block 3: (%d, %d)\n", block->x3, block->y3);

    block->x4 = (int)((block->pivotPoint[0] - (coords[7] - block->pivotPoint[1])) / TILE_WIDTH);
    block->y4 = (int)((block->pivotPoint[1] + (coords[6] - block->pivotPoint[0])) / TILE_HEIGHT);

    printf("block 4: (%d, %d)\n", block->x4, block->y4);

    free(coords);
}
