#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12530
// hknpBSMaterialProperties::postFinish   hknpbsmaterial.h:49
namespace f4m_141e12540 {
extern uint8_t DAT_142e425a8[];

void hknpBSMaterialProperties_postFinish(int64_t argument1)
{
  int value1;
  uint64_t *value2;
  int64_t value3;

  value1 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value3 = 0;
    do {
      value2 = (uint64_t *)(*(int64_t *)(argument1 + 0x10) + value3);
      if (value2 != (uint64_t *)0x0) {
        *value2 = reinterpret_cast<uint64_t>(DAT_142e425a8);
      }
      value1 = value1 + 1;
      value3 = value3 + 0x18;
    } while (value1 < *(int *)(argument1 + 0x18));
  }
  return;
}
}   // namespace f4m_141e12540

// @f4 0x142b13a30
// `dynamic initializer for 'hknpBSMaterialPropertiesClass''   hknpbsmaterialreflection.cpp:134
namespace f4m_142b13a40 {
extern unsigned char hknpBSMaterialProperties_Attributes[];
extern unsigned char hknpBSMaterialPropertiesClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpBSMaterialPropertiesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void init_hknpBSMaterialPropertiesClass()
{
    hkClass_ctor(hknpBSMaterialPropertiesClass_f, "hknpBSMaterialProperties", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hknpBSMaterialPropertiesClass_Members, 1, 0, hknpBSMaterialProperties_Attributes, 0, 0);
}
}   // namespace f4m_142b13a40
