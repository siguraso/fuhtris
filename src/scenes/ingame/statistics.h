#ifndef STATISTICS_H
#define STATISTICS_H

#include "../../gfx/vao.h"
#include "../../globalelements/text.h"
#include "../../logic/fuhtramino.h"

#define STATISTICS_HEADER_SIZE 10 * 28 * sizeof(float)
#define PIECE_NUMBER_STRIDE 3 * 28 * sizeof(float)

#define TOTAL_CHARS 7 * 3 + 10

// onscreen positions
#define X_STATS_START -0.8f
#define Y_STATS_START 0.39f
#define STATS_HEADER_HEIGHT DEFAULT_CHAR_HEIGHT / 1.7f
#define STATS_HEADER_WIDTH DEFAULT_CHAR_WIDTH / 1.5f

#define NUMBER_X_START -0.6f
#define NUMBER_Y_START 0.25f
#define Y_STRIDE DEFAULT_CHAR_HEIGHT * 2.0f

#define STATS_BLOCK_START_X -0.83f
#define STATS_BLOCK_START_Y 0.25f
#define STATS_BLOCK_WIDTH 23.0f / 126.0f
#define STATS_BLOCK_HEIGHT 108.0f / 120.0f

struct VAO *createStatisticsNumberVAO(unsigned int firstBlockType);
void incrementStatistic(struct VAO *vao, FuhType type);

struct VAO *createStatisticsBlockVAO();
void updateStatisticsBlockVAO(struct VAO *vao, unsigned int level);
void loadStatisticsBlockTextureAtlas();
void destroyStatisticsBlockTextureAtlas();

#endif // STATISTICS_H