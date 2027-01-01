#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x142af2070
// `dynamic initializer for 'theNiLinFloatKeyautoloader''   nilinfloatkey.cpp:23
namespace f4m_142af2080 {
extern uint32_t NiLinFloatKeyautoloaderresult;
uint32_t NiLinFloatKey_RegisterLoader();

void init_theNiLinFloatKeyautoloader()
{
    NiLinFloatKeyautoloaderresult = NiLinFloatKey_RegisterLoader();
}
}   // namespace f4m_142af2080
