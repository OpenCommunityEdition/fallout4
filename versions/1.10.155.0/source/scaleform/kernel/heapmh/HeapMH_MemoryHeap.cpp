#include "bscore/memoryheap.h"
#include "scaleform/kernel/heapmh/heapmh_allocengine.h"
#include "scaleform/kernel/heapmh/heapmh_memoryheap.h"
#include "scaleform/kernel/heapmh/heapmh_root.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_sysalloc.h"

namespace Scaleform { namespace HeapMH { extern RootMH *GlobalRootMH; } }

namespace Scaleform {

void MemoryHeap::CleanUpMH() {
    if (HeapMH::GlobalRootMH) {
        HeapMH::GlobalRootMH->~RootMH();
        HeapMH::GlobalRootMH = 0;
    }
}

MemoryHeapMH::MemoryHeapMH() : pEngine(0), pDebugStorage(0) {}

void MemoryHeapMH::CreateArena(unsigned __int64 aiValue, SysAllocPaged *apSysAllocPaged) {}

void MemoryHeapMH::DestroyArena(unsigned __int64 aiValue) {}

bool MemoryHeapMH::ArenaIsEmpty(unsigned __int64 aiValue) {
    return true;
}

bool MemoryHeapMH::dumpMemoryLeaks() {
    return false;
}

void *MemoryHeapMH::allocMem(unsigned __int64 aiValue, const AllocInfo *apAllocInfo, bool abValue) {
    HeapMH::PageInfoMH kPageInfoMH;
    return pEngine->Alloc(aiValue, &kPageInfoMH, abValue);
}

void *MemoryHeapMH::allocMem(unsigned __int64 aiValue, unsigned __int64 aiValue2, const AllocInfo *apAllocInfo, bool abValue) {
    HeapMH::PageInfoMH kPageInfoMH;
    return pEngine->Alloc(aiValue, aiValue2, &kPageInfoMH, abValue);
}

void *MemoryHeapMH::allocMem(HeapMH::PageInfoMH *apPageInfoMH, const void *apBuffer, unsigned __int64 aiValue,
                             const AllocInfo *apAllocInfo, bool abValue) {
    HeapMH::PageInfoMH kPageInfoMH;
    return pEngine->Alloc(aiValue, &kPageInfoMH, abValue);
}

void *MemoryHeapMH::allocMem(HeapMH::PageInfoMH *apPageInfoMH, const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2,
                             const AllocInfo *apAllocInfo, bool abValue) {
    HeapMH::PageInfoMH kPageInfoMH;
    return pEngine->Alloc(aiValue, aiValue2, &kPageInfoMH, abValue);
}

void MemoryHeapMH::freeMem(HeapMH::PageMH *apPageMH, void *apBuffer, bool abValue) {
    pEngine->Free(apPageMH, apBuffer, abValue);
}

void MemoryHeapMH::freeMem(HeapMH::NodeMH *apNodeMH, void *apBuffer, bool abValue) {
    pEngine->Free(apNodeMH, apBuffer, abValue);
}

void *MemoryHeapMH::reallocMem(HeapMH::NodeMH *apNodeMH, void *apBuffer, unsigned __int64 aiValue, bool abValue) {
    HeapMH::PageInfoMH kPageInfoMH;
    return pEngine->ReallocInNode(apNodeMH, apBuffer, aiValue, &kPageInfoMH, abValue);
}

void MemoryHeapMH::VisitMem(Heap::MemVisitor *apMemVisitor, unsigned int auiValue) {}

void MemoryHeapMH::VisitHeapSegments(Heap::SegVisitor *apSegVisitor) const {}

void MemoryHeapMH::VisitRootSegments(Heap::SegVisitor *apSegVisitor) {}

void MemoryHeapMH::SetTracer(MemoryHeap::HeapTracer *apHeapTracer) {}

void MemoryHeapMH::ultimateCheck() {}

void MemoryHeapMH::checkIntegrity() const {}

void MemoryHeapMH::releaseCachedMem() {}

bool SysAlloc::shutdownHeapEngine() {
    bool bReleaseRootHeapMH = MemoryHeap::ReleaseRootHeapMH();
    if (HeapMH::GlobalRootMH) {
        HeapMH::GlobalRootMH->~RootMH();
        HeapMH::GlobalRootMH = 0;
    }
    return bReleaseRootHeapMH;
}

}  // namespace Scaleform
