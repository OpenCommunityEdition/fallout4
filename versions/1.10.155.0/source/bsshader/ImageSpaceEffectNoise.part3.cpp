#include "f4_common.h"
#include <math.h>

// @f4 0x1428d6350
// ImageSpaceEffectNoise::Gain   imagespaceeffectnoise.cpp:266
namespace f4m_1428d6360 {
// src: reasoned name — evaluates the transfer curve.
float ImageSpaceEffectNoise_Gain(void* unused, float x, float value)
{
    if (x < 0.001f)
        return 0.0f;

    if (x > 0.999f)
        return 1.0f;

    float exponent = logf(1.0f - value) * -1.442695f;

    if (x < 0.5f)
    {
        x *= 2.0f;
        return powf(x, exponent) * 0.5f;
    }

    float base = (1.0f - x) * 2.0f;
    return 1.0f - powf(base, exponent) * 0.5f;
}
}   // namespace f4m_1428d6360
