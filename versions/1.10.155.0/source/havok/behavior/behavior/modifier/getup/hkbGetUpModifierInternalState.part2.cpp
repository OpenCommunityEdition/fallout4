#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcbea0
// hkbGetUpModifier::getInternalState   hkbgetupmodifierinternalstate.cpp:21
namespace f4m_141fcbeb0 {
void hkbGetUpModifier_getInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 0x80);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0x84);
  *(uint8_t *)(argument2 + 0x18) = *(uint8_t *)(argument1 + 0x88);
  return;
}
}   // namespace f4m_141fcbeb0

// @f4 0x141fcbed0
// hkbGetUpModifier::setInternalState   hkbgetupmodifierinternalstate.cpp:30
namespace f4m_141fcbee0 {
void hkbGetUpModifier_setInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 0x80) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0x84) = *(uint32_t *)(argument2 + 0x14);
  *(uint8_t *)(argument1 + 0x88) = *(uint8_t *)(argument2 + 0x18);
  return;
}
}   // namespace f4m_141fcbee0
