#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <windows.h>
#include <intrin.h>

// @f4 0x141b47f40
// BSStreamer::ScrapAllocator::Allocate   bsbasicstreamer.cpp:34
namespace f4m_141b47f50 {
struct ScrapHeap;

// The game's memory manager; hands out per-thread scrap heaps.
struct MemoryManager
{
    ScrapHeap* MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Returns the memory manager, setting it up first if needed.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

void* ScrapHeap_Allocate(ScrapHeap* heap, uint32_t size, uint32_t alignment);

// Buffer allocated from the thread's scrap heap.
struct ScrapBuffer
{
    void* data;
    uint32_t size;  // 0x08

    void BSStreamer_ScrapAllocator_Allocate();
};

// Allocates the buffer's block (8-byte aligned) from the scrap heap, setting the heap up first if needed.
void ScrapBuffer::BSStreamer_ScrapAllocator_Allocate()
{
    MemoryManager* manager = GetMemoryManager();
    uint32_t count = size;
    data = ScrapHeap_Allocate(manager->MemoryManager_GetThreadScrapHeap(), count, 8);
}
}   // namespace f4m_141b47f50

// @f4 0x141b47fa0
// BSStreamer::ScrapAllocator::Free   bsbasicstreamer.cpp:43
namespace f4m_141b47fb0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_141b47fb0 {
    void* ptr;
};

extern "C" void BSStreamer_ScrapAllocator_Free(Cls_141b47fb0* self)
{
    if (self->ptr == nullptr) {
        return;
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* p = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(p, self->ptr);
}
}   // namespace f4m_141b47fb0
