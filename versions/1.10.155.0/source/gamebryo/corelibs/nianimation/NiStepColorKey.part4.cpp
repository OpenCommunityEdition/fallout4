#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <new>

// @f4 0x141c50800
// NiStepColorKey::Copy   nistepcolorkey.cpp:37
namespace f4m_141c50810 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiStepColorKey_Copy(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c50810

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
