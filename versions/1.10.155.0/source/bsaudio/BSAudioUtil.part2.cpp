#include "f4_common.h"


// @f4 0x141aedfe0
// BSAudioUtil::AmplitudeRatioToDecibels   bsaudioutil.cpp:87
namespace f4m_141aedff0 {
extern "C" float __cdecl log10f(float value);

// src: reasoned; a linear gain in decibels (20 * log10), or -FLT_MAX for silence. Name unknown.
float BSAudioUtil_AmplitudeRatioToDecibels(float gain)
{
    if (gain != 0.0f) {
        return log10f(gain) * 20.0f;
    }
    return -3.402823466e+38f;
}
}   // namespace f4m_141aedff0
