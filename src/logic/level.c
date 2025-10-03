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

  switch (level) {
  case 0 ... 8:
    dropTime = (48.0f - 5 * level) / 60.0f;
    break;
  case 9:
    dropTime = (6.0f / 60.0f);
    break;
  case 10 ... 12:
    dropTime = (5.0f / 60.0f);
    break;
  case 13 ... 15:
    dropTime = (4.0f / 60.0f);
    break;
  case 16 ... 18:
    dropTime = (3.0f / 60.0f);
    break;
  case 19 ... 28:
    dropTime = (2.0f / 60.0f);
    break;
  default:
    dropTime = (1.0f / 60.0f);
    break;
  }
}

void setGameLevel(const int level) {
  currentLevel = level;
  setDropTime(level);
}

void incrementGameLevel() {
  currentLevel++;
  setDropTime(currentLevel);
}

unsigned int getLevelIncrease() {
  switch (currentLevel) {
  case 0 ... 9:
    return (currentLevel + 1) * 10;
  case 10 ... 15:
    return 100;
  default:
    return (currentLevel - 15) * 10 + 100;
  }
}