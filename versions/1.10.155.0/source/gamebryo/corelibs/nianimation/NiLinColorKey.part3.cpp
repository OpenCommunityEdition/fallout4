#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x142af2050
// `dynamic initializer for 'theNiLinColorKeyautoloader''   nilincolorkey.cpp:20
namespace f4m_142af2060 {
extern uint32_t NiLinColorKeyautoloaderresult;
uint32_t NiLinColorKey_RegisterLoader();

void init_theNiLinColorKeyautoloader()
{
    NiLinColorKeyautoloaderresult = NiLinColorKey_RegisterLoader();
}
}   // namespace f4m_142af2060
