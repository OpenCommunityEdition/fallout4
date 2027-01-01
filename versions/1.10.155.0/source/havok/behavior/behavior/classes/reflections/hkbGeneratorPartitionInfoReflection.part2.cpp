#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1419cbd90
// finishLoadedObjecthkbGeneratorPartitionInfo   hkbgeneratorpartitioninforeflection.cpp:67
namespace f4m_1419cbda0 {
void finishLoadedObjecthkbGeneratorPartitionInfo_f()
{
}
}   // namespace f4m_1419cbda0

// @f4 0x1419cbda0
// cleanupLoadedObjecthkbGeneratorPartitionInfo   hkbgeneratorpartitioninforeflection.cpp:73
namespace f4m_1419cbdb0 {
void cleanupLoadedObjecthkbGeneratorPartitionInfo_f()
{
}
}   // namespace f4m_1419cbdb0

// @f4 0x1419cbe00
// hkbGeneratorPartitionInfo::`scalar deleting destructor'
namespace f4m_1419cbe10 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t hkbGeneratorPartitionInfo_scalar_deleting_destructor(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x28));
  }
  return argument1;
}
}   // namespace f4m_1419cbe10

// @f4 0x142ae5f30
// `dynamic initializer for 'hkbGeneratorPartitionInfoClass''   hkbgeneratorpartitioninforeflection.cpp:57
namespace f4m_142ae5f40 {
extern unsigned char hkbGeneratorPartitionInfo_Members[];
extern unsigned char hkbGeneratorPartitionInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorPartitionInfoClass()
{
    hkClass_ctor(hkbGeneratorPartitionInfoClass_f, "hkbGeneratorPartitionInfo", 0, 40, 0, 0, 0, 0, hkbGeneratorPartitionInfo_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5f40
