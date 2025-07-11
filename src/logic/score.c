#include "score.h"

void calculateScore(int linesCleared, int *score, int currentLevel) {
  switch (linesCleared) {
  case 1:
    *score += SINGLE_LINE_SCORE * (currentLevel + 1);
    break;
  case 2:
    *score += DOUBLE_LINE_SCORE * (currentLevel + 1);
    break;
  case 3:
    *score += TRIPLE_LINE_SCORE * (currentLevel + 1);
    break;
  case 4:
    *score += FUHTRIS_SCORE * (currentLevel + 1);
    break;
  default:
    break;
  }
}

void setScore(int *score, int newScore) {
  *score = newScore;
}