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

// @f4 0x1419cbdb0
// hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo   hkbgeneratorpartitioninfo.h:33
namespace f4m_1419cbdc0 {
// src: PC_PDB_2019 0x1419cbdc0  hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo(hkFinishLoadedObjectFlag flag)
struct hkbGeneratorPartitionInfo_ctor
{
    hkbGeneratorPartitionInfo_ctor();
};

hkbGeneratorPartitionInfo_ctor::hkbGeneratorPartitionInfo_ctor()
{
}
}   // namespace f4m_1419cbdc0

// @f4 0x1419cbdc0
// hkbGeneratorPartitionInfo::operator delete   hkbgeneratorpartitioninfo.h:18
namespace f4m_1419cbdd0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_1419cbdd0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1419cbdd0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkbGeneratorPartitionInfo_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_1419cbdd0* threadData = (ThreadData_1419cbdd0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1419cbdd0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1419cbdd0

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
