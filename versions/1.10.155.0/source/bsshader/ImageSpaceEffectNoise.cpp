#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsshader/imagespaceeffectnoise.h"
#include "bsshader/imagespaceeffectparam.h"

bool ImageSpaceEffectNoise::UpdateParams(ImageSpaceEffectParam *apImageSpaceEffectParam) {
    if (!bIsLoaded)
        InitializeUtilityBuffers();
    return true;
}

float fade(float t) {
    return ((t * 6.0f - 15.0f) * t + 10.0f) * (t * t * t);
}

float lerp(float t, float a, float b) {
    return (b - a) * t + a;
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
