#include "score.h"

int calculateScore(int linesCleared, int currentLevel) {
  switch (linesCleared) {
  case 1:
    return SINGLE_LINE_SCORE * (currentLevel + 1);
  case 2:
    return DOUBLE_LINE_SCORE * (currentLevel + 1);
  case 3:
    return TRIPLE_LINE_SCORE * (currentLevel + 1);
  case 4:
    return FUHTRIS_SCORE * (currentLevel + 1);
  default:
    return 0;
  }
}