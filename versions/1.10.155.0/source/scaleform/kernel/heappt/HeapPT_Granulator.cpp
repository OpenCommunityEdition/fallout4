#include "scaleform/kernel/heappt/heappt_granulator.h"
#include "scaleform/kernel/sf_radixtree.h"

namespace Scaleform { namespace HeapPT {

void Granulator::VisitMem(Heap::MemVisitor *apMemVisitor, Heap::MemVisitor::Category aeCategory,
                          Heap::MemVisitor::Category aeCategory2) const {
    Allocator.VisitMem(apMemVisitor, aeCategory2);
}

void Granulator::VisitSegments(Heap::SegVisitor *apSegVisitor, unsigned int auiValue, unsigned int auiValue2) const {
    visitSegments(UsedSeg.Root, apSegVisitor, auiValue);
    Allocator.VisitUnused(apSegVisitor, auiValue2);
}

}}  // namespace Scaleform::HeapPT
