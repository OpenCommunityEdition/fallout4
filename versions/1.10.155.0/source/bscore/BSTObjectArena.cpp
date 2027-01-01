#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141b13780
// BSTObjectArenaHeapAlloc::Allocate   bstobjectarena.cpp:37
namespace f4m_141b13790 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_141b13790

// @f4 0x141b137d0
// BSTObjectArenaHeapAlloc::Deallocate   bstobjectarena.cpp:41
namespace f4m_141b137e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTObjectArenaHeapAlloc_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b137e0

// @f4 0x141b13820
// BSTObjectArenaScrapAllocBase::BSTObjectArenaScrapAllocBase   bstobjectarena.cpp:17
namespace f4m_141b13830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTObjectArenaScrapAllocBase_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141b13830

// @f4 0x141b13880
// BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase   bstobjectarena.cpp:25
namespace f4m_141b13890 {
// Does nothing (an empty override or callback).
void BSTObjectArenaScrapAllocBase_dtor()
{
}
}   // namespace f4m_141b13890

// @f4 0x141b13890
// BSTObjectArenaScrapAlloc::Allocate   bstobjectarena.cpp:28
namespace f4m_141b138a0 {
// The scrap heap that backs the allocation.  src: reasoned name
struct ScrapHeap {
    char pad00[0x08];
};

extern "C" void* ScrapHeap_Allocate(ScrapHeap* heap, uint64_t count, uint64_t itemSize);

// A holder of the thread scrap heap.  src: reasoned name
struct ScrapHeapRef {
    ScrapHeap* heap;   // +0x00
};

// Allocates an array from the holder's scrap heap.
void* BSTObjectArenaScrapAlloc_Allocate(ScrapHeapRef* self, uint32_t count)
{
    return ScrapHeap_Allocate(self->heap, count, 8);
}
}   // namespace f4m_141b138a0

// @f4 0x141b138b0
// BSTObjectArenaScrapAlloc::Deallocate   bstobjectarena.cpp:32
namespace f4m_141b138c0 {
void ScrapHeap_Deallocate(void*);

void BSTObjectArenaScrapAlloc_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace f4m_141b138c0
