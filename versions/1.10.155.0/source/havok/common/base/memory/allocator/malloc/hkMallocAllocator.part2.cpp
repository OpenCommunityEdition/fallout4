#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1417fb0f0
// hkMallocAllocator::blockAlloc   hkmallocallocator.cpp:170
namespace f4m_1417fb100 {
struct Object_1417fb100 {
    uint32_t unk00;
    uint32_t unk04;
    int32_t size;          
    int32_t used;          
    int32_t peak;          
};

void* hkMallocAllocator_blockAlloc(Object_1417fb100* allocator, int32_t size)
{
    int32_t previous = _InterlockedExchangeAdd((long*)&allocator->used, size);
    uint32_t total = (uint32_t)previous + (uint32_t)size;
    if (total > (uint32_t)allocator->peak)
        allocator->peak = allocator->used;

    return _aligned_malloc(size, allocator->size);
}
}   // namespace f4m_1417fb100

// @f4 0x1417fb120
// hkMallocAllocator::blockFree   hkmallocallocator.cpp:181
namespace f4m_1417fb130 {
extern "C" __declspec(dllimport) void _aligned_free(void* p);

struct hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMallocAllocator : hkMemoryAllocator {
    virtual void blockFree(void* p, int numBytes);

    int m_align;
    long m_currentUsed;
    unsigned int m_peakUse;
};

// src: PC_PDB_2019 0x1417fb130
void hkMallocAllocator::blockFree(void* p, int numBytes) {
    _InterlockedExchangeAdd(&m_currentUsed, -numBytes);
    _aligned_free(p);
}
}   // namespace f4m_1417fb130

// @f4 0x142ae1e90
// `dynamic initializer for 's_defaultMallocAllocator''   hkmallocallocator.cpp:11
namespace f4m_142ae1ea0 {
void destroy_s_defaultMallocAllocator();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_s_defaultMallocAllocator()
{
    atexit_f(destroy_s_defaultMallocAllocator);
}
}   // namespace f4m_142ae1ea0

// @f4 0x142bfcaa0
// `dynamic atexit destructor for 's_defaultMallocAllocator''
namespace f4m_142bfcab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char s_defaultMallocAllocator_f;
void hkMemoryAllocator_dtor(void *object);

void destroy_s_defaultMallocAllocator() { hkMemoryAllocator_dtor(&s_defaultMallocAllocator_f); }
}   // namespace f4m_142bfcab0
