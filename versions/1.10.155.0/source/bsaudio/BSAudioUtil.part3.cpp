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
