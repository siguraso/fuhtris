#ifndef LEVEL_H
#define LEVEL_H

#include <stdbool.h>

extern unsigned int currentLevel;
extern float dropTime;

void setDropTime(const unsigned int level);
void setGameLevel(const int level);

#endif // LEVEL_H