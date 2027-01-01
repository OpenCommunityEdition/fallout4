#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <math.h>
#include <string.h>

// @f4 0x141aee050
// BSAudioUtil::AudioVolumeToSlider   bsaudioutil.cpp:115
namespace f4m_141aee060 {
extern "C" float __cdecl logf(float value);

extern float SliderTranslationLogInvC_f;

// src: reasoned; the inverse curve: ln(9x + 1) times the global scale. Name unknown.
float BSAudioUtil_AudioVolumeToSlider(float x)
{
    return logf(x * 9.0f + 1.0f) * SliderTranslationLogInvC_f;
}
}   // namespace f4m_141aee060
