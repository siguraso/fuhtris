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

    float* quadVertices = malloc(20 * 4 * sizeof(float));
    unsigned int* quadIndices = malloc(6 * 4 * sizeof(unsigned int));
    int* blockPositions = malloc(4 * sizeof(int));

    const size_t quadVerticesSize = 20 * 4 * sizeof(float);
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
            quadVertices[i * 20 + 0] = blockXPos + TILE_WIDTH; // top right x
            quadVertices[i * 20 + 1] = blockYPos; // top right y
            quadVertices[i * 20 + 2] = 0.0f; // z
            quadVertices[i * 20 + 3] = 1.0f; // texture coord u
            quadVertices[i * 20 + 4] = 0.0f; // texture coord v

            quadVertices[i * 20 + 5] = blockXPos + TILE_WIDTH; // bottom right x
            quadVertices[i * 20 + 6] = blockYPos - TILE_HEIGHT; // bottom right y
            quadVertices[i * 20 + 7] = 0.0f; // z
            quadVertices[i * 20 + 8] = 1.0f; // texture coords
            quadVertices[i * 20 + 9] = 1.0f;

            quadVertices[i * 20 + 10] = blockXPos; // bottom left x
            quadVertices[i * 20 + 11] = blockYPos - TILE_HEIGHT; // bottom left y
            quadVertices[i * 20 + 12] = 0.0f; // z
            quadVertices[i * 20 + 13] = 0.0f; // texture coords
            quadVertices[i * 20 + 14] = 1.0f;

            quadVertices[i * 20 + 15] = blockXPos; // top left x
            quadVertices[i * 20 + 16] = blockYPos; // top left y
            quadVertices[i * 20 + 17] = 0.0f; // z
            quadVertices[i * 20 + 18] = 0.0f; // texture coords
            quadVertices[i * 20 + 19] = 0.0f;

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
            quadVertices[i * 20 + 0] = blockXPos + TILE_WIDTH; // top right x
            quadVertices[i * 20 + 1] = blockYPos; // top right y
            quadVertices[i * 20 + 2] = 0.0f; // z
            quadVertices[i * 20 + 3] = 1.0f; // texture coord u
            quadVertices[i * 20 + 4] = 0.0f; // texture coord v

            quadVertices[i * 20 + 5] = blockXPos + TILE_WIDTH; // bottom right x
            quadVertices[i * 20 + 6] = blockYPos - TILE_HEIGHT; // bottom right y
            quadVertices[i * 20 + 7] = 0.0f; // z
            quadVertices[i * 20 + 8] = 1.0f; // texture coords
            quadVertices[i * 20 + 9] = 1.0f;

            quadVertices[i * 20 + 10] = blockXPos; // bottom left x
            quadVertices[i * 20 + 11] = blockYPos - TILE_HEIGHT; // bottom left y
            quadVertices[i * 20 + 12] = 0.0f; // z
            quadVertices[i * 20 + 13] = 0.0f; // texture coords
            quadVertices[i * 20 + 14] = 1.0f;

            quadVertices[i * 20 + 15] = blockXPos; // top left x
            quadVertices[i * 20 + 16] = blockYPos; // top left y
            quadVertices[i * 20 + 17] = 0.0f; // z
            quadVertices[i * 20 + 18] = 0.0f; // texture coords
            quadVertices[i * 20 + 19] = 0.0f;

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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    // Position
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                          (void*)(3 * sizeof(float)));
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

