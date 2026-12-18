#include "common.h"

#include <math.h>
#include <stdint.h>

#define AUDIO_SAMPLE_RATE 22050
#define AUDIO_BGM_CHANNEL 0
#define AUDIO_SFX_VOLUME 18
#define AUDIO_BGM_VOLUME 16

static bool g_audio_ready = false;
static bool g_audio_muted = false;
static bool g_bgm_is_boss = false;
static bool g_bgm_playing = false;

static Mix_Chunk* g_sfx[SFX_COUNT];
static Uint8* g_sfx_raw[SFX_COUNT];
static Uint32 g_sfx_last_ticks[SFX_COUNT];

static Mix_Chunk* g_bgm_dungeon = NULL;
static Mix_Chunk* g_bgm_boss = NULL;

static const char* g_sfx_files[SFX_COUNT] = {
    "./external/audio/shoot.wav",
    "./external/audio/hit.wav",
    "./external/audio/hurt.wav",
    "./external/audio/explosion.wav",
    "./external/audio/pickup.wav",
    "./external/audio/door.wav",
    "./external/audio/boss_defeat.wav",
    "./external/audio/victory.wav"
};

static const Uint32 g_sfx_cooldown_ms[SFX_COUNT] = {
    75,  /* SFX_SHOOT */
    60,  /* SFX_HIT */
    140, /* SFX_HURT */
    120, /* SFX_EXPLOSION */
    80,  /* SFX_PICKUP */
    120, /* SFX_DOOR */
    200, /* SFX_BOSS_DEFEAT */
    200  /* SFX_VICTORY */
};

static int16_t ClampSample(double value)
{
    if (value > 30000.0) return 30000;
    if (value < -30000.0) return -30000;
    return (int16_t)value;
}

static Mix_Chunk* CreateChunkFromSamples(int16_t* samples, int sample_count, Uint8** raw_holder)
{
    *raw_holder = (Uint8*)samples;
    return Mix_QuickLoad_RAW((Uint8*)samples, (Uint32)(sample_count * (int)sizeof(int16_t)));
}

static Mix_Chunk* SynthSoftSweep(double f_start, double f_end, int duration_ms, double amp, Uint8** raw_holder)
{
    int count = (AUDIO_SAMPLE_RATE * duration_ms) / 1000;
    int16_t* buf = (int16_t*)calloc((size_t)count, sizeof(int16_t));
    if (buf == NULL)
    {
        return NULL;
    }

    int fade_in = count / 10;
    if (fade_in < 16) fade_in = 16;

    double phase = 0.0;
    for (int i = 0; i < count; i++)
    {
        double t = (double)i / (double)count;
        double env = (1.0 - t) * (1.0 - t);
        if (i < fade_in)
        {
            env *= (double)i / (double)fade_in;
        }
        double freq = f_start + (f_end - f_start) * t;
        phase += 2.0 * M_PI * freq / (double)AUDIO_SAMPLE_RATE;
        double s = sin(phase);
        buf[i] = ClampSample(s * env * amp * 16000.0);
    }
    return CreateChunkFromSamples(buf, count, raw_holder);
}

static Mix_Chunk* SynthSoftNoise(int duration_ms, double amp, double filter_alpha, Uint8** raw_holder)
{
    int count = (AUDIO_SAMPLE_RATE * duration_ms) / 1000;
    int16_t* buf = (int16_t*)calloc((size_t)count, sizeof(int16_t));
    if (buf == NULL)
    {
        return NULL;
    }

    unsigned int rng = 0x9E3779B9u;
    double prev = 0.0;
    int fade_in = count / 12;
    if (fade_in < 16) fade_in = 16;

    for (int i = 0; i < count; i++)
    {
        double t = (double)i / (double)count;
        double env = exp(-5.0 * t);
        if (i < fade_in)
        {
            env *= (double)i / (double)fade_in;
        }
        rng = rng * 1664525u + 1013904223u;
        double white = ((double)(rng >> 16) / 32768.0) - 1.0;
        prev = prev + filter_alpha * (white - prev);
        buf[i] = ClampSample(prev * env * amp * 20000.0);
    }
    return CreateChunkFromSamples(buf, count, raw_holder);
}

static Mix_Chunk* SynthSoftChime(const double* freqs, int note_count, int note_ms, double amp, Uint8** raw_holder)
{
    int per_note = (AUDIO_SAMPLE_RATE * note_ms) / 1000;
    int total = per_note * note_count;
    int16_t* buf = (int16_t*)calloc((size_t)total, sizeof(int16_t));
    if (buf == NULL)
    {
        return NULL;
    }

    int fade_in = per_note / 10;
    if (fade_in < 16) fade_in = 16;

    for (int n = 0; n < note_count; n++)
    {
        double phase = 0.0;
        double freq = freqs[n];
        for (int i = 0; i < per_note; i++)
        {
            double t = (double)i / (double)per_note;
            double env = (1.0 - t) * (1.0 - 0.35 * t);
            if (i < fade_in)
            {
                env *= (double)i / (double)fade_in;
            }
            phase += 2.0 * M_PI * freq / (double)AUDIO_SAMPLE_RATE;
            double s = 0.85 * sin(phase) + 0.15 * sin(phase * 2.0);
            buf[n * per_note + i] = ClampSample(s * env * amp * 15000.0);
        }
    }
    return CreateChunkFromSamples(buf, total, raw_holder);
}

static void ApplyAudioVolumes(void)
{
    if (!g_audio_ready)
    {
        return;
    }
    if (g_audio_muted)
    {
        Mix_Volume(-1, 0);
        return;
    }
    Mix_Volume(-1, AUDIO_SFX_VOLUME);
    Mix_Volume(AUDIO_BGM_CHANNEL, AUDIO_BGM_VOLUME);
}

void AudioInit(void)
{
    if (g_audio_ready)
    {
        return;
    }
    if (Mix_OpenAudio(AUDIO_SAMPLE_RATE, AUDIO_S16SYS, 1, 1024) != 0)
    {
        return;
    }

    Mix_AllocateChannels(16);
    Mix_ReserveChannels(1);
    g_audio_ready = true;

    for (int i = 0; i < SFX_COUNT; i++)
    {
        g_sfx[i] = Mix_LoadWAV(g_sfx_files[i]);
        g_sfx_raw[i] = NULL;
        g_sfx_last_ticks[i] = 0;
    }

    if (g_sfx[SFX_SHOOT] == NULL)
        g_sfx[SFX_SHOOT] = SynthSoftSweep(420.0, 220.0, 48, 0.40, &g_sfx_raw[SFX_SHOOT]);
    if (g_sfx[SFX_HIT] == NULL)
        g_sfx[SFX_HIT] = SynthSoftSweep(190.0, 90.0, 42, 0.48, &g_sfx_raw[SFX_HIT]);
    if (g_sfx[SFX_HURT] == NULL)
        g_sfx[SFX_HURT] = SynthSoftSweep(210.0, 75.0, 140, 0.60, &g_sfx_raw[SFX_HURT]);
    if (g_sfx[SFX_EXPLOSION] == NULL)
        g_sfx[SFX_EXPLOSION] = SynthSoftNoise(260, 0.75, 0.08, &g_sfx_raw[SFX_EXPLOSION]);
    if (g_sfx[SFX_PICKUP] == NULL)
    {
        const double notes[2] = {523.25, 659.25};
        g_sfx[SFX_PICKUP] = SynthSoftChime(notes, 2, 55, 0.45, &g_sfx_raw[SFX_PICKUP]);
    }
    if (g_sfx[SFX_DOOR] == NULL)
        g_sfx[SFX_DOOR] = SynthSoftNoise(110, 0.35, 0.05, &g_sfx_raw[SFX_DOOR]);
    if (g_sfx[SFX_BOSS_DEFEAT] == NULL)
    {
        const double notes[4] = {392.00, 493.88, 587.33, 783.99};
        g_sfx[SFX_BOSS_DEFEAT] = SynthSoftChime(notes, 4, 90, 0.55, &g_sfx_raw[SFX_BOSS_DEFEAT]);
    }
    if (g_sfx[SFX_VICTORY] == NULL)
    {
        const double notes[4] = {523.25, 659.25, 783.99, 1046.50};
        g_sfx[SFX_VICTORY] = SynthSoftChime(notes, 4, 110, 0.60, &g_sfx_raw[SFX_VICTORY]);
    }

    g_bgm_dungeon = Mix_LoadWAV("./external/audio/bgm_dungeon.wav");
    g_bgm_boss = Mix_LoadWAV("./external/audio/bgm_boss.wav");

    ApplyAudioVolumes();
}

void AudioQuit(void)
{
    if (!g_audio_ready)
    {
        return;
    }

    Mix_HaltChannel(-1);

    for (int i = 0; i < SFX_COUNT; i++)
    {
        if (g_sfx[i] != NULL)
        {
            Mix_FreeChunk(g_sfx[i]);
            g_sfx[i] = NULL;
        }
        if (g_sfx_raw[i] != NULL)
        {
            free(g_sfx_raw[i]);
            g_sfx_raw[i] = NULL;
        }
    }

    if (g_bgm_dungeon != NULL)
    {
        Mix_FreeChunk(g_bgm_dungeon);
        g_bgm_dungeon = NULL;
    }
    if (g_bgm_boss != NULL)
    {
        Mix_FreeChunk(g_bgm_boss);
        g_bgm_boss = NULL;
    }

    Mix_CloseAudio();
    g_audio_ready = false;
    g_bgm_playing = false;
}

void AudioPlaySfx(SoundEffect sfx)
{
    if (!g_audio_ready || g_audio_muted || sfx < 0 || sfx >= SFX_COUNT || g_sfx[sfx] == NULL)
    {
        return;
    }
    Uint32 now = SDL_GetTicks();
    if (now - g_sfx_last_ticks[sfx] < g_sfx_cooldown_ms[sfx])
    {
        return;
    }
    g_sfx_last_ticks[sfx] = now;
    Mix_PlayChannel(-1, g_sfx[sfx], 0);
}

void AudioToggleMute(void)
{
    g_audio_muted = !g_audio_muted;
    ApplyAudioVolumes();
    snprintf(effectText, sizeof(effectText), g_audio_muted ? "音效：已静音" : "音效：已开启");
    effectDelay = 45;
}

bool AudioIsMuted(void)
{
    return g_audio_muted;
}

void AudioUpdateBgm(bool boss_active)
{
    if (!g_audio_ready)
    {
        return;
    }
    Mix_Chunk* target = boss_active ? g_bgm_boss : g_bgm_dungeon;
    if (target == NULL)
    {
        if (g_bgm_playing)
        {
            Mix_HaltChannel(AUDIO_BGM_CHANNEL);
            g_bgm_playing = false;
        }
        return;
    }
    if (!g_bgm_playing || g_bgm_is_boss != boss_active)
    {
        Mix_HaltChannel(AUDIO_BGM_CHANNEL);
        Mix_PlayChannel(AUDIO_BGM_CHANNEL, target, -1);
        g_bgm_playing = true;
        g_bgm_is_boss = boss_active;
        ApplyAudioVolumes();
    }
}
