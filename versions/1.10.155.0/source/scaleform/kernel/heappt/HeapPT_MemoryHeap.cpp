#include "bscore/memoryheap.h"
#include "scaleform/kernel/heappt/heappt_allocengine.h"
#include "scaleform/kernel/heappt/heappt_memoryheap.h"
#include "scaleform/kernel/heappt/heappt_pagetable.h"
#include "scaleform/kernel/heappt/heappt_root.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_sysalloc.h"

namespace Scaleform { namespace HeapPT { extern HeapRoot *GlobalRoot; } }
namespace Scaleform { namespace HeapPT { extern PageTable *GlobalPageTable; } }

namespace Scaleform {

void MemoryHeap::CleanUpPT() {
    if (HeapPT::GlobalPageTable && HeapPT::GlobalRoot) {
        HeapPT::GlobalRoot->DestroyAllArenas();
        HeapPT::GlobalPageTable = 0;
        HeapPT::GlobalRoot->~HeapRoot();
        HeapPT::GlobalRoot = 0;
    }
}

MemoryHeapPT::MemoryHeapPT() : pEngine(0), pDebugStorage(0) {}

void MemoryHeapPT::CreateArena(unsigned __int64 aiValue, SysAllocPaged *apSysAllocPaged) {
    HeapPT::GlobalRoot->CreateArena(aiValue, apSysAllocPaged);
}

void MemoryHeapPT::DestroyArena(unsigned __int64 aiValue) {
    HeapPT::GlobalRoot->DestroyArena(aiValue);
}

bool MemoryHeapPT::ArenaIsEmpty(unsigned __int64 aiValue) {
    return HeapPT::GlobalRoot->ArenaIsEmpty(aiValue);
}

bool MemoryHeapPT::dumpMemoryLeaks() {
    return false;
}

void *MemoryHeapPT::allocMem(unsigned __int64 aiValue, const AllocInfo *apAllocInfo) {
    return pEngine->Alloc(aiValue);
}

void *MemoryHeapPT::allocMem(unsigned __int64 aiValue, unsigned __int64 aiValue2, const AllocInfo *apAllocInfo) {
    return pEngine->Alloc(aiValue, aiValue2);
}

void *MemoryHeapPT::allocMem(const void *apBuffer, unsigned __int64 aiValue, const AllocInfo *apAllocInfo) {
    return pEngine->Alloc(aiValue);
}

void *MemoryHeapPT::allocMem(const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2, const AllocInfo *apAllocInfo) {
    return pEngine->Alloc(aiValue, aiValue2);
}

void *MemoryHeapPT::reallocMem(Heap::HeapSegment *apHeapSegment, void *apBuffer, unsigned __int64 aiValue) {
    return pEngine->Realloc(apHeapSegment, apBuffer, aiValue);
}

void *MemoryHeapPT::AllocSysDirect(unsigned __int64 aiValue) {
    return HeapPT::GlobalRoot->AllocSysDirect(aiValue);
}

void MemoryHeapPT::FreeSysDirect(void *apBuffer, unsigned __int64 aiValue) {
    HeapPT::GlobalRoot->FreeSysDirect(apBuffer, aiValue);
}

void MemoryHeapPT::ultimateCheck() {}

void MemoryHeapPT::VisitRootSegments(Heap::SegVisitor *apSegVisitor) {
    HeapPT::GlobalRoot->VisitSegments(apSegVisitor);
}

void MemoryHeapPT::SetTracer(MemoryHeap::HeapTracer *apHeapTracer) {}

bool SysAllocPaged::shutdownHeapEngine() {
    bool bReleaseRootHeapPT = MemoryHeap::ReleaseRootHeapPT();
    if (HeapPT::GlobalPageTable && HeapPT::GlobalRoot) {
        HeapPT::GlobalRoot->DestroyAllArenas();
        HeapPT::GlobalPageTable = 0;
        HeapPT::GlobalRoot->~HeapRoot();
        HeapPT::GlobalRoot = 0;
    }
    return bReleaseRootHeapPT;
}

}  // namespace Scaleform
