#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

typedef enum
{
    SFX_SHOOT = 0,
    SFX_HIT,
    SFX_HURT,
    SFX_EXPLOSION,
    SFX_PICKUP,
    SFX_DOOR,
    SFX_BOSS_DEFEAT,
    SFX_VICTORY,
    SFX_COUNT
} SoundEffect;

void AudioInit(void);
void AudioQuit(void);
void AudioPlaySfx(SoundEffect sfx);
void AudioToggleMute(void);
bool AudioIsMuted(void);
void AudioUpdateBgm(bool boss_active);

#endif // AUDIO_H
