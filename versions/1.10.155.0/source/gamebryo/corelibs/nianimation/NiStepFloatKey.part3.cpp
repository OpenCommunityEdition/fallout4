#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <new>

// @f4 0x142af2160
// `dynamic initializer for 'theNiStepFloatKeyautoloader''   nistepfloatkey.cpp:23
namespace f4m_142af2170 {
extern uint32_t NiStepFloatKeyautoloaderresult;
uint32_t NiStepFloatKey_RegisterLoader();

void init_theNiStepFloatKeyautoloader()
{
    NiStepFloatKeyautoloaderresult = NiStepFloatKey_RegisterLoader();
}
}   // namespace f4m_142af2170
