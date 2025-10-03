#ifndef LEVEL_H
#define LEVEL_H

#include <stdbool.h>

unsigned int getCurrentLevel();
float getDropTime();
void setDropTime(const unsigned int level);
void setGameLevel(const int level);
void incrementGameLevel();
unsigned int getLevelIncrease();

#endif // LEVEL_H