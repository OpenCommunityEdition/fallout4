#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <math.h>
#include <string.h>

// @f4 0x141aeded0
// BSAudioUtil::ClampFadeTimeSeconds   bsaudioutil.cpp:43
namespace f4m_141aedee0 {
// src: reasoned; scales the float by 1000.0, truncates and clamps it to 0xffff. Name unknown.
unsigned int BSAudioUtil_ClampFadeTimeSeconds(float value)
{
    unsigned int v = (int)(value * 1000.0f);
    return v > 0xffff ? 0xffff : v;
}
}   // namespace f4m_141aedee0

// @f4 0x141aedf60
// BSAudioUtil::AmplitudeToMillibels   bsaudioutil.cpp:72
namespace f4m_141aedf70 {
extern float DAT_142c48d60;
extern float DAT_142c89518;
extern float DAT_142d3e32c;

extern "C" float log10f(float x);

short BSAudioUtil_AmplitudeToMillibels(float x)
{
    if (x > DAT_142c48d60) {
        x = DAT_142c48d60;
    } else if (!(x >= DAT_142c89518)) {
        x = DAT_142c89518;
    }
    short r = (short)(int)(log10f(x) * DAT_142d3e32c);
    if (r > 0) {
        return 0;
    }
    if (r < -10000) {
        r = -10000;
    }
    return r;
}
}   // namespace f4m_141aedf70

// @f4 0x142aebad0
// `anonymous namespace'::`dynamic initializer for 'SliderTranslationLogInvC''   bsaudioutil.cpp:100
namespace f4m_142aebae0 {
extern float DAT_142c52e94;
extern float DAT_142c48d60;
extern float SliderTranslationLogInvC_f;

// Stores 1 / ln of the constant at 0x142c52e94.
void init_SliderTranslationLogInvC()
{
    SliderTranslationLogInvC_f = DAT_142c48d60 / logf(DAT_142c52e94);
}
}   // namespace f4m_142aebae0
