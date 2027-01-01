#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <new>

// @f4 0x141c63f50
// NiPSysData::SaveBinary   nipsysdata.cpp:329
namespace f4m_141c63f60 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void NiParticlesData_SaveBinary();

void NiPSysData_SaveBinary(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  

  NiParticlesData_SaveBinary();

  auStackX_8[0] = *(int64_t *)(argument1 + 0x98) != 0;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace f4m_141c63f60
