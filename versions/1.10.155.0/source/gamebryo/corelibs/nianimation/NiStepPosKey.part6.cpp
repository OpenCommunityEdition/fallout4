#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x142af2180
// `dynamic initializer for 'theNiStepPosKeyautoloader''   nistepposkey.cpp:20
namespace f4m_142af2190 {
extern uint32_t NiStepPosKeyautoloaderresult;
uint32_t NiStepPosKey_RegisterLoader();

void init_theNiStepPosKeyautoloader()
{
    NiStepPosKeyautoloaderresult = NiStepPosKey_RegisterLoader();
}
}   // namespace f4m_142af2190
