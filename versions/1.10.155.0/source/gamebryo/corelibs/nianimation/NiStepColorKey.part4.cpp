#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <new>

// @f4 0x142af2140
// `dynamic initializer for 'theNiStepColorKeyautoloader''   nistepcolorkey.cpp:20
namespace f4m_142af2150 {
extern uint32_t NiStepColorKeyautoloaderresult;
uint32_t NiStepColorKey_RegisterLoader();

void init_theNiStepColorKeyautoloader()
{
    NiStepColorKeyautoloaderresult = NiStepColorKey_RegisterLoader();
}
}   // namespace f4m_142af2150
