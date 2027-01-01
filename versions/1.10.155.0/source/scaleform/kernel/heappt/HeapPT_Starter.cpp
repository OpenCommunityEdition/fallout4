#include "scaleform/kernel/heappt/heappt_starter.h"
#include "scaleform/kernel/sf_heaptypes.h"

namespace Scaleform { namespace HeapPT {

Starter::Starter(SysAllocPaged *apSysAllocPaged, unsigned __int64 aiValue, unsigned __int64 aiValue2) : Allocator(apSysAllocPaged, 256,
                 aiValue, aiValue2) {}

void *Starter::Alloc(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return Allocator.Alloc(aiValue, aiValue2);
}

void Starter::Free(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    Allocator.Free(apBuffer, aiValue, aiValue2);
}

void Starter::VisitMem(Heap::MemVisitor *apMemVisitor) const {
    Allocator.VisitMem(apMemVisitor, Heap::MemVisitor::Cat_Starter, Heap::MemVisitor::Cat_StarterFree);
}

void Starter::VisitSegments(Heap::SegVisitor *apSegVisitor) const {
    Allocator.VisitSegments(apSegVisitor, 2, 130);
}

}}  // namespace Scaleform::HeapPT
