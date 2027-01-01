#include "scaleform/kernel/heappt/heappt_alloclite.h"
#include "scaleform/kernel/sf_heaptypes.h"
#include "scaleform/kernel/sf_sysalloc.h"
#include "scaleform/src/kernel/sf_sysalloc.h"

namespace Scaleform {

void SysAllocStatic::GetInfo(SysAllocPaged::Info *apInfo) const {
    unsigned __int64 uiMinSize = pAllocator->GetMinSize();
    apInfo->HasRealloc = true;
    apInfo->MaxAlign = 0;
    apInfo->Granularity = 0;
    apInfo->MinAlign = uiMinSize;
}

void *SysAllocStatic::Alloc(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    HeapPT::TreeSeg *pTreeSeg;
    return pAllocator->Alloc(aiValue, aiValue2, &pTreeSeg);
}

void SysAllocStatic::VisitMem(Heap::MemVisitor *apMemVisitor) const {
    pAllocator->VisitMem(apMemVisitor, Heap::MemVisitor::Cat_SysAllocFree);
}

unsigned __int64 SysAllocStatic::GetFootprint() const {
    return TotalSpace;
}

}  // namespace Scaleform
