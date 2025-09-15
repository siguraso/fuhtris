#ifndef LEVELSELECT_H
#define LEVELSELECT_H

struct LevelSelectState {
  int currentSelected;
};

void initLevelSelectScene();
void levelSelectRenderLoop();
void destroyLevelSelectScene();

#endif
