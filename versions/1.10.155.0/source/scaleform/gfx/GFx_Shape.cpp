#include "bscore/memoryheap.h"
#include "scaleform/gfx/gfx_shape.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform { namespace GFx {

PathAllocator::PathAllocator(unsigned int auiValue) : pFirstPage(0), pLastPage(0), FreeBytes(0),
                             DefaultPageSize(static_cast<unsigned short>(auiValue)) {}

}}  // namespace Scaleform::GFx

Scaleform::GFx::PathAllocator::~PathAllocator() {
    Page *item = pFirstPage;
    while (item) {
        Page *next = item->pNext;
        Memory::pGlobalHeap->Free(item);
        item = next;
    }
    pFirstPage = 0;
    pLastPage = 0;
    FreeBytes = 0;
}

void Scaleform::GFx::PathAllocator::Clear() {
    Page *page = pFirstPage;
    while (page) {
        MemoryHeap *manager = Memory::pGlobalHeap;
        Page *next = page->pNext;
        manager->Free(page);
        page = next;
    }
    pFirstPage = 0;
    pLastPage = 0;
    FreeBytes = 0;
}

namespace Scaleform { namespace GFx {

unsigned char *PathAllocator::AllocRawPath(unsigned long aiValue) {
    return AllocMemoryBlock(aiValue, aiValue);
}

void PathAllocator::SetDefaultPageSize(unsigned int auiValue) {
    if (!pFirstPage)
        DefaultPageSize = auiValue;
}

}}  // namespace Scaleform::GFx
