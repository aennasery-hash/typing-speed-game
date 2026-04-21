#include "audio.h"

#include <math.h>

#include "raylib.h"

#define AUDIO_SAMPLE_RATE 44100
#define SUBMIT_FRAMES 4410
#define FINISH_FRAMES 8820
#define AUDIO_PI 3.14159265358979323846f

static Sound g_submitSound = {0};
static Sound g_finishSound = {0};
static bool g_audioReady = false;

static float Audio_GetEnvelope(int frameIndex, int frameCount)
{
    const int fadeFrames = 220;
    float fadeIn = 1.0f;
    float fadeOut = 1.0f;

    if (frameIndex < fadeFrames) {
        fadeIn = (float)frameIndex / (float)fadeFrames;
    }

    if (frameIndex > frameCount - fadeFrames - 1) {
        fadeOut = (float)(frameCount - frameIndex - 1) / (float)fadeFrames;
    }

    if (fadeIn < 0.0f) {
        fadeIn = 0.0f;
    }
    if (fadeOut < 0.0f) {
        fadeOut = 0.0f;
    }

    return fadeIn * fadeOut;
}

static void Audio_GenerateTone(short *buffer, int frameCount, float startFreq, float endFreq, float amplitude)
{
    int i;

    for (i = 0; i < frameCount; ++i) {
        float sampleTime = (float)i / (float)AUDIO_SAMPLE_RATE;
        float progress = (frameCount > 1) ? (float)i / (float)(frameCount - 1) : 0.0f;
        float frequency = startFreq + (endFreq - startFreq) * progress;
        float envelope = Audio_GetEnvelope(i, frameCount);
        float sample = sinf(2.0f * AUDIO_PI * frequency * sampleTime) * amplitude * envelope;

        if (sample > 1.0f) {
            sample = 1.0f;
        }
        if (sample < -1.0f) {
            sample = -1.0f;
        }

        buffer[i] = (short)(sample * 32767.0f);
    }
}

bool Audio_Init(void)
{
    Wave submitWave;
    Wave finishWave;
    static short submitSamples[SUBMIT_FRAMES];
    static short finishSamples[FINISH_FRAMES];

    if (g_audioReady) {
        return true;
    }

    InitAudioDevice();
    if (!IsAudioDeviceReady()) {
        return false;
    }

    Audio_GenerateTone(submitSamples, SUBMIT_FRAMES, 620.0f, 760.0f, 0.35f);
    Audio_GenerateTone(finishSamples, FINISH_FRAMES, 420.0f, 760.0f, 0.38f);

    submitWave.sampleCount = (unsigned int)SUBMIT_FRAMES;
    submitWave.sampleRate = AUDIO_SAMPLE_RATE;
    submitWave.sampleSize = 16;
    submitWave.channels = 1;
    submitWave.data = submitSamples;

    finishWave.sampleCount = (unsigned int)FINISH_FRAMES;
    finishWave.sampleRate = AUDIO_SAMPLE_RATE;
    finishWave.sampleSize = 16;
    finishWave.channels = 1;
    finishWave.data = finishSamples;

    g_submitSound = LoadSoundFromWave(submitWave);
    g_finishSound = LoadSoundFromWave(finishWave);

    if (g_submitSound.sampleCount == 0 || g_finishSound.sampleCount == 0) {
        if (g_submitSound.sampleCount > 0) {
            UnloadSound(g_submitSound);
            g_submitSound = (Sound){0};
        }
        if (g_finishSound.sampleCount > 0) {
            UnloadSound(g_finishSound);
            g_finishSound = (Sound){0};
        }
        CloseAudioDevice();
        return false;
    }

    SetSoundVolume(g_submitSound, 0.35f);
    SetSoundVolume(g_finishSound, 0.40f);

    g_audioReady = true;
    return true;
}

void Audio_PlaySubmit(void)
{
    if (!g_audioReady) {
        return;
    }

    PlaySound(g_submitSound);
}

void Audio_PlayFinish(void)
{
    if (!g_audioReady) {
        return;
    }

    PlaySound(g_finishSound);
}

void Audio_Shutdown(void)
{
    if (!g_audioReady) {
        return;
    }

    UnloadSound(g_submitSound);
    UnloadSound(g_finishSound);
    g_submitSound = (Sound){0};
    g_finishSound = (Sound){0};

    CloseAudioDevice();
    g_audioReady = false;
}
