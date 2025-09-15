#include "levelselect.h"
#include "../../globalelements/backdrop.h"
#include "../../globalelements/text.h"
#include "../scene.h"

struct LevelSelectState *state;

struct Scene *scene;

void initLevelSelectScene(struct VAO *backdropVAO) {
  scene = createScene(5, 0);
  state = malloc(sizeof(struct LevelSelectState));
  state->currentSelected = 0;

  selectBackdropSprite(BACKDROP_LEVEL_SELECT, backdropVAO);

  struct StaticTextVAO *levelNums = createStaticTextVAO(10);
}
