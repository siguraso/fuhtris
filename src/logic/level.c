#include "level.h"

unsigned int currentLevel = 0;
float dropTime;

unsigned int getCurrentLevel() {
  return currentLevel;
}

float getDropTime() {
  return dropTime;
}

void setDropTime(const unsigned int level) {
  currentLevel = level;

  if (level < 9) {
    dropTime = (48.0f - 5 * level) / 60.0f;
  } else if (level == 9) {
    dropTime = (6.0f / 60.0f);
  } else if (level >= 10 && level <= 12) {
    dropTime = (5.0f / 60.0f);
  } else if (level >= 13 && level <= 15) {
    dropTime = (4.0f / 60.0f);
  } else if (level >= 16 && level <= 18) {
    dropTime = (3.0f / 60.0f);
  } else if (level >= 19 && level <= 28) {
    dropTime = (2.0f / 60.0f);
  } else {
    dropTime = (1.0f / 60.0f);
  }
}

void setGameLevel(const int level) {
  currentLevel = level;
  setDropTime(level);
}