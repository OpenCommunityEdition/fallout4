#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c6e270
// NiPSysDragFieldModifier::SaveBinary   nipsysdragfieldmodifier.cpp:284
namespace f4m_141c6e280 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void NiPSysFieldModifier_SaveBinary();
void NiPoint3_SaveBinary(uint64_t, uint64_t);

void NiPSysDragFieldModifier_SaveBinary(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  

  NiPSysFieldModifier_SaveBinary();

  auStackX_8[0] = *(uint8_t *)(argument1 + 0x50);

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  NiPoint3_SaveBinary((uint64_t)(argument1 + 0x54),(uint64_t)(argument2));

  return;

}
}   // namespace f4m_141c6e280
