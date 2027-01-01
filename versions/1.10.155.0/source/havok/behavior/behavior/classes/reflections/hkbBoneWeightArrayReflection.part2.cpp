#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89f70
// finishLoadedObjecthkbBoneWeightArray   hkbboneweightarrayreflection.cpp:77
namespace f4m_141a89f80 {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t DAT_142dd02f8[];

void finishLoadedObjecthkbBoneWeightArray_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd02f8);
  }
  return;
}
}   // namespace f4m_141a89f80

// @f4 0x141a89fc0
// hkbBoneWeightArray::hkbBoneWeightArray   hkbboneweightarray.h:41
namespace f4m_141a89fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142dd02f8[];

Object* hkbBoneWeightArray_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142dd02f8;
    return apArg1;
}
}   // namespace f4m_141a89fd0
