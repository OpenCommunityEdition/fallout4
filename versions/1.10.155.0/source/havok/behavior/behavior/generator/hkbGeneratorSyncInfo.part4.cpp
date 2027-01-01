#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1418bba50
// hkbGeneratorSyncInfo::hkbGeneratorSyncInfo   hkbgeneratorsyncinfo.cpp:28
namespace f4m_1418bba60 {
extern void hkbGeneratorSyncInfo_ActiveInterval_ctor(uint64_t);

int64_t hkbGeneratorSyncInfo_ctor(int64_t argument1)
{
  int64_t value1;

  *(uint64_t *)(argument1 + 0x88) = 0x3f800000;
  *(uint64_t *)(argument1 + 0x80) = 0;
  hkbGeneratorSyncInfo_ActiveInterval_ctor((uint64_t)(argument1 + 0x90));
  *(uint32_t *)(argument1 + 0xa4) = 0x3f800000;
  value1 = 0;
  do {
    *(uint32_t *)(argument1 + value1 * 8) = 0xffffffff;
    *(uint32_t *)(argument1 + 4 + value1 * 8) = 0;
    value1 = value1 + 1;
  } while (value1 < 0x10);
  return argument1;
}
}   // namespace f4m_1418bba60

// @f4 0x1418bc570
// hkbGeneratorSyncInfo::hkbGeneratorSyncInfo   hkbgeneratorsyncinfo.inl:10
namespace f4m_1418bc580 {
struct Object;

struct Object
{
    uint8_t pad0[0x8e];
    unsigned char m8e; // +0x8e
    uint8_t pad8f[0x1];
    unsigned char m90; // +0x90
};

void hkString_memCpy(void*, void*, int);
void hkbGeneratorSyncInfo_ActiveInterval_ctor(void*, void*);

void* hkbGeneratorSyncInfo_ctor_3(Object* apArg1, void* apArg2)
{
    hkbGeneratorSyncInfo_ActiveInterval_ctor(&apArg1->m90, apArg2);
    hkString_memCpy(apArg1, apArg2, 0xa8);
    apArg1->m8e = 0;
    return apArg1;
}
}   // namespace f4m_1418bc580
