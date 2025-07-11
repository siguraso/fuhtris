#include "random.h"
#include <stdlib.h>
#include <time.h>

void initRandom() {
  // Initialize the random number generator with the current time as the seed
  srand((unsigned int)time(NULL));
}

int getRandomInt(const int min, const int max) {
  // Generate a random integer between min and max (inclusive)
  return min + rand() % (max - min + 1);
}
