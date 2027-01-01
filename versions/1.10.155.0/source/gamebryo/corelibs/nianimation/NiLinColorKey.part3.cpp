#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141c4e5e0
// NiLinColorKey::Copy   nilincolorkey.cpp:37
namespace f4m_141c4e5f0 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiLinColorKey_Copy(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c4e5f0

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
