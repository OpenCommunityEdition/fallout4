#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsshader/imagespaceeffectnoise.h"
#include "bsshader/imagespaceeffectparam.h"

extern const unsigned char permutation[];

bool ImageSpaceEffectNoise::UpdateParams(ImageSpaceEffectParam *apImageSpaceEffectParam) {
    if (!bIsLoaded)
        InitializeUtilityBuffers();
    return true;
}

void ImageSpaceEffectNoise::InitTables(const unsigned int aiSeed) {
    const unsigned int modseed = (aiSeed * 0x5391313D + 0x22FC2945) >> 24;
    for (unsigned int i = 0; i < 256; ++i)
        p[i] = p[256 + i] = permutation[(i + modseed) & 255];
}

void ImageSpaceEffectNoise::ReshufflePermutationTable(const unsigned int aiSeed) {
    const unsigned int modseed = (aiSeed * 0x5391313D + 0x22FC2945) >> 24;
    for (unsigned int i = 0; i < 256; ++i)
        p[i] = p[256 + i] = permutation[(i + modseed) & 255];
}

float fade(float t) {
    return ((t * 6.0f - 15.0f) * t + 10.0f) * (t * t * t);
}

float lerp(float t, float a, float b) {
    return (b - a) * t + a;
}

int ImageSpaceEffectNoise::TileMod(const int index, const unsigned int frequency) {
    return (index >= 0 ? index : abs(index) * (frequency - 1)) % frequency;
}

float ImageSpaceEffectNoise::Bias(float a, float b) {
    return powf(a, logf(b) * -1.442695f);
}

float ImageSpaceEffectNoise::Gain(float a, float b) {
    if (a < 0.001f)
        return 0.0f;
    if (a > 0.999f)
        return 1.0f;
    float fLogf = logf(1.0f - b);
    if (a < 0.5f)
        return powf(a * 2.0f, fLogf * -1.442695f) * 0.5f;
    return 1.0f - powf((1.0f - a) * 2.0f, fLogf * -1.442695f) * 0.5f;
}
