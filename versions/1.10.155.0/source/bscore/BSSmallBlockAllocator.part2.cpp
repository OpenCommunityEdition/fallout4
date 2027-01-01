#include "f4_common.h"


// @f4 0x141b1c390
// BSSmallBlockAllocator::RequestDecommit   bssmallblockallocator.cpp:962
namespace f4m_141b1c3a0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

void BSSmallBlockAllocator_PopUnusedBlockPages(void* heap);

// src: reasoned; holds a critical section for its scope
struct SectionLock_141b1c3a0 {
    void* section;
    explicit SectionLock_141b1c3a0(void* section) : section(section) { EnterCriticalSection(section); }
    ~SectionLock_141b1c3a0()
    {
        if (section) {
            LeaveCriticalSection(section);
        }
    }
};

struct Heap_141b1c3a0 {
    char unk0000[0x1208];
    char section[0x28];  // 1208
};

// src: Windows import (Enter/LeaveCriticalSection); runs BSSmallBlockAllocator_PopUnusedBlockPages under the heap lock. Name unknown.
void BSSmallBlockAllocator_RequestDecommit(Heap_141b1c3a0* heap)
{
    SectionLock_141b1c3a0 lock(heap->section);
    BSSmallBlockAllocator_PopUnusedBlockPages(heap);
}
}   // namespace f4m_141b1c3a0
