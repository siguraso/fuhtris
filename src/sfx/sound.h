#ifndef SOUND_H
#define SOUND_H

enum SoundEffect {
  SOUND_EFFECT_MOVE = 0,
  SOUND_EFFECT_ROTATE = 1,
  SOUND_EFFECT_PLACE = 2,
  SOUND_EFFECT_CLEAR_LINE = 3,
  SOUND_EFFECT_FUHTRIS = 4,
  SOUND_EFFECT_LEVEL_UP = 5,
  SOUND_EFFECT_GAME_OVER = 6,
  SOUND_EFFECT_MENU_MOVE = 7,
  SOUND_EFFECT_MENU_SELECT = 8
};

enum BackgroundMusic {
  BACKGROUND_MUSIC_1,
  BACKGROUND_MUSIC_2,
  BACKGROUND_MUSIC_3
};

int initAudio();
void playSfx(enum SoundEffect effect);
void playBgm(enum BackgroundMusic music);
void stopSound();
void destroyAudio();
float getSoundDuration(enum SoundEffect sound);

#endif // SOUND_H