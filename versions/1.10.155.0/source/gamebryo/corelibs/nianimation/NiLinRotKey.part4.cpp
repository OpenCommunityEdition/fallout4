#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x142af2100
// `dynamic initializer for 'theNiLinRotKeyautoloader''   nilinrotkey.cpp:20
namespace f4m_142af2110 {
extern uint32_t NiLinRotKeyautoloaderresult;
uint32_t NiLinRotKey_RegisterLoader();

void init_theNiLinRotKeyautoloader()
{
    NiLinRotKeyautoloaderresult = NiLinRotKey_RegisterLoader();
}
}   // namespace f4m_142af2110
