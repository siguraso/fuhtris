#include <stdlib.h>
#include <glad/glad.h>
#include "../logic/fuhtramino.h"

// the i piece is a straight line, and it therefore has different start coordinates
// these coordinates are also used by the O block
#define NEXT_BOX_START_X_I 0.495f

// the rest of the blocks have the same start coordinates
#define NEXT_BOX_START_X (0.495f + (1.0f/2.0f * TILE_WIDTH))
#define NEXT_BOX_START_Y 0.005f

unsigned int nextBoxVAO, nextBoxVBO, nextBoxEBO;

void assignNextBoxVertices(const fuhtramino* block) {
    // Define quad vertices with texture coordinates for the next block

    // 16 coords per block (4 vertices * 4 floats per vertex)
    float* quadVertices = malloc(16 * 4 * sizeof(float));

    // 6 indices per quad, 4 quads for the next box
    unsigned int* quadIndices = malloc(6 * 4 * sizeof(unsigned int));

    // Array to hold the positions of the blocks in the next box
    int* blockPositions = malloc(4 * sizeof(int));

    const size_t quadVerticesSize = 16 * 4 * sizeof(float);
    const size_t quadIndicesSize = 6 * 4 * sizeof(unsigned int);


    switch (block->next) {
        case BLOCK_TYPE_I:
            // define points of the I piece
            blockPositions[0] = 0;
            blockPositions[1] = 1;
            blockPositions[2] = 2;
            blockPositions[3] = 3;


            break;

        case BLOCK_TYPE_O:
            // define the points of the O piece
            blockPositions[0] = 1;
            blockPositions[1] = 2;
            blockPositions[2] = 5;
            blockPositions[3] = 6;


            break;

        case BLOCK_TYPE_T:
            // define the points of the T piece
            blockPositions[0] = 0;
            blockPositions[1] = 1;
            blockPositions[2] = 2;
            blockPositions[3] = 4;

            break;

        case BLOCK_TYPE_L:
            blockPositions[0] = 0;
            blockPositions[1] = 1;
            blockPositions[2] = 2;
            blockPositions[3] = 3;

            break;

        case BLOCK_TYPE_J:
            blockPositions[0] = 0;
            blockPositions[1] = 1;
            blockPositions[2] = 2;
            blockPositions[3] = 5;

            break;

        case BLOCK_TYPE_S:
            blockPositions[0] = 1;
            blockPositions[1] = 2;
            blockPositions[2] = 3;
            blockPositions[3] = 4;

            break;

        default: // BLOCK_TYPE_Z
            blockPositions[0] = 0;
            blockPositions[1] = 1;
            blockPositions[2] = 4;
            blockPositions[3] = 5;

            break;
    }

    // loop to define quad vertices with texture coordinates for the next block

    if (block->next == BLOCK_TYPE_I || block->next == BLOCK_TYPE_O) {
        // I and O piece has a different start position
        for (int i = 0; i < 4; i++) {
            const float blockXPos = NEXT_BOX_START_X_I + (blockPositions[i] % 4) * TILE_WIDTH;
            const float blockYPos = NEXT_BOX_START_Y - ((int)(blockPositions[i] / 4)) * TILE_HEIGHT;

            // Define quad vertices with texture coordinates for the I piece
            quadVertices[i * 16 + 0] = blockXPos + TILE_WIDTH; // top right x
            quadVertices[i * 16 + 1] = blockYPos; // top right y
            quadVertices[i * 16 + 2] = 1.0f; // texture coord u
            quadVertices[i * 16 + 3] = 0.0f; // texture coord v

            quadVertices[i * 16 + 4] = blockXPos + TILE_WIDTH; // bottom right x
            quadVertices[i * 16 + 5] = blockYPos - TILE_HEIGHT; // bottom right y
            quadVertices[i * 16 + 6] = 1.0f; // texture coords
            quadVertices[i * 16 + 7] = 1.0f;

            quadVertices[i * 16 + 8] = blockXPos; // bottom left x
            quadVertices[i * 16 + 9] = blockYPos - TILE_HEIGHT; // bottom left y
            quadVertices[i * 16 + 10] = 0.0f; // texture coords
            quadVertices[i * 16 + 11] = 1.0f;

            quadVertices[i * 16 + 12] = blockXPos; // top left x
            quadVertices[i * 16 + 13] = blockYPos; // top left y
            quadVertices[i * 16 + 14] = 0.0f; // texture coords
            quadVertices[i * 16 + 15] = 0.0f;

            // Define indices for the two triangles of the current block's quad
            const int baseIndicesIndex = i * 4;

            quadIndices[i * 6] = baseIndicesIndex;
            quadIndices[i * 6 + 1] = baseIndicesIndex + 1;
            quadIndices[i * 6 + 2] = baseIndicesIndex + 3; // First triangle

            quadIndices[i * 6 + 3] = baseIndicesIndex + 1;
            quadIndices[i * 6 + 4] = baseIndicesIndex + 2;
            quadIndices[i * 6 + 5] = baseIndicesIndex + 3; // Second triangle
        }
    } else {
        for (int i = 0; i < 4; i++) {
            const float blockXPos = NEXT_BOX_START_X + (blockPositions[i] % 3) * TILE_WIDTH;
            const float blockYPos = NEXT_BOX_START_Y - ((int)(blockPositions[i] / 3)) * TILE_HEIGHT;

            // Define quad vertices with texture coordinates for the I piece
            quadVertices[i * 16 + 0] = blockXPos + TILE_WIDTH; // top right x
            quadVertices[i * 16 + 1] = blockYPos; // top right y
            quadVertices[i * 16 + 2] = 1.0f; // texture coord u
            quadVertices[i * 16 + 3] = 0.0f; // texture coord v

            quadVertices[i * 16 + 4] = blockXPos + TILE_WIDTH; // bottom right x
            quadVertices[i * 16 + 5] = blockYPos - TILE_HEIGHT; // bottom right y
            quadVertices[i * 16 + 6] = 1.0f; // texture coords
            quadVertices[i * 16 + 7] = 1.0f;

            quadVertices[i * 16 + 8] = blockXPos; // bottom left x
            quadVertices[i * 16 + 9] = blockYPos - TILE_HEIGHT; // bottom left y
            quadVertices[i * 16 + 10] = 0.0f; // texture coords
            quadVertices[i * 16 + 11] = 1.0f;

            quadVertices[i * 16 + 12] = blockXPos; // top left x
            quadVertices[i * 16 + 13] = blockYPos; // top left y
            quadVertices[i * 16 + 14] = 0.0f; // texture coords
            quadVertices[i * 16 + 15] = 0.0f;

            // Define indices for the two triangles of the current block's quad
            const int baseIndicesIndex = i * 4;

            quadIndices[i * 6] = baseIndicesIndex;
            quadIndices[i * 6 + 1] = baseIndicesIndex + 1;
            quadIndices[i * 6 + 2] = baseIndicesIndex + 3; // First triangle

            quadIndices[i * 6 + 3] = baseIndicesIndex + 1;
            quadIndices[i * 6 + 4] = baseIndicesIndex + 2;
            quadIndices[i * 6 + 5] = baseIndicesIndex + 3; // Second triangle
        }
    }

    glGenVertexArrays(1, &nextBoxVAO);
    glGenBuffers(1, &nextBoxVBO);
    glGenBuffers(1, &nextBoxEBO);

    glBindVertexArray(nextBoxVAO);

    glBindBuffer(GL_ARRAY_BUFFER, nextBoxVBO);
    glBufferData(GL_ARRAY_BUFFER, quadVerticesSize, quadVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, nextBoxEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, quadIndicesSize, quadIndices, GL_STATIC_DRAW);

    // Set vertex attribute pointers
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    // Position
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                          (void*)(2 * sizeof(float)));
    // Texture coords
    glEnableVertexAttribArray(1);

    free(quadVertices);
    free(blockPositions);
    free(quadIndices);
}

void drawNextBoxBlock(const int shaderProgram, const unsigned int blockTexture) {
    // Use the shader program for the next box
    glUseProgram(shaderProgram);

    // Bind the texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, blockTexture);
    glUniform1i(glGetUniformLocation(shaderProgram, "ourTexture"), 0);

    // Bind the VAO and draw the next box quad
    glBindVertexArray(nextBoxVAO);
    glDrawElements(GL_TRIANGLES, 6 * 4, GL_UNSIGNED_INT, 0);

    // Unbind the VAO
    glBindVertexArray(0);
}

