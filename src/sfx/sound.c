#include "sound.h"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

ma_engine engine;
ma_sound *sfx;

int initAudio() {
  ma_engine_init(NULL, &engine);

  sfx = malloc(sizeof(ma_sound) * 9);

  ma_sound_init_from_file(&engine, "src/resources/sounds/move.wav", 0, NULL,
                          NULL, &sfx[SOUND_EFFECT_MOVE]);
  ma_sound_init_from_file(&engine, "src/resources/sounds/rotate.wav", 0, NULL,
                          NULL, &sfx[SOUND_EFFECT_ROTATE]);
  ma_sound_init_from_file(&engine, "src/resources/sounds/place.wav", 0, NULL,
                          NULL, &sfx[SOUND_EFFECT_PLACE]);
  ma_sound_init_from_file(&engine, "src/resources/sounds/clear_line.wav", 0,
                          NULL, NULL, &sfx[SOUND_EFFECT_CLEAR_LINE]);
  ma_sound_init_from_file(&engine, "src/resources/sounds/fuhtris.wav", 0, NULL,
                          NULL, &sfx[SOUND_EFFECT_FUHTRIS]);
  ma_sound_init_from_file(&engine, "src/resources/sounds/game_over.wav", 0,
                          NULL, NULL, &sfx[SOUND_EFFECT_GAME_OVER]);
  ma_sound_init_from_file(&engine, "src/resources/sounds/level_up.wav", 0, NULL,
                          NULL, &sfx[SOUND_EFFECT_LEVEL_UP]);
  ma_sound_init_from_file(&engine, "src/resources/sounds/menu_move.wav", 0,
                          NULL, NULL, &sfx[SOUND_EFFECT_MENU_MOVE]);
  ma_sound_init_from_file(&engine, "src/resources/sounds/menu_select.wav", 0,
                          NULL, NULL, &sfx[SOUND_EFFECT_MENU_SELECT]);

  return 0;
}

void playSfx(enum SoundEffect effect) {
  ma_sound_seek_to_pcm_frame(&sfx[effect], 0);
  ma_sound_start(&sfx[effect]);
}

void destroyAudio() {
  for (int i = 0; i < 9; i++) {
    if (sfx[i].pDataSource != NULL) {
      ma_sound_uninit(&sfx[i]);
    }
  }
  free(sfx);
  ma_engine_uninit(&engine);
}

float getSoundDuration(enum SoundEffect sound) {
  float length = 0;

  ma_sound_get_length_in_seconds(&sfx[sound], &length);

  return length;
}