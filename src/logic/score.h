#ifndef SCORE_H
#define SCORE_H

#define SINGLE_LINE_SCORE 40
#define DOUBLE_LINE_SCORE 100
#define TRIPLE_LINE_SCORE 300
#define FUHTRIS_SCORE 1200

void calculateScore(int linesCleared, int *score, int currentLevel);
void setScore(int *score, int newScore);

#endif // SCORE_H