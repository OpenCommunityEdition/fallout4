#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4820
// finishLoadedObjecthkbJigglerGroup   hkbjigglergroupreflection.cpp:215
namespace f4m_141de4830 {
extern uint8_t DAT_142e56388[];

void finishLoadedObjecthkbJigglerGroup_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e56388);
  }
  return;
}
}   // namespace f4m_141de4830

// @f4 0x141de4880
// hkbJigglerGroup::hkbJigglerGroup   hkbjigglergroup.h:82
namespace f4m_141de4890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142e56388[];

Object* hkbJigglerGroup_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e56388;
    return apArg1;
}
}   // namespace f4m_141de4890
