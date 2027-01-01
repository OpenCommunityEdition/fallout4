#include "scaleform/kernel/heappt/heappt_granulator.h"
#include "scaleform/kernel/heappt/heappt_root.h"
#include "scaleform/kernel/sf_heaptypes.h"
#include "scaleform/kernel/sf_sysalloc.h"

namespace Scaleform { namespace HeapPT {

SysAllocGranulator::SysAllocGranulator() : pGranulator(0), SysDirectThreshold(0), MinAlign(0), MaxAlign(0), SysDirectFootprint(0) {}

SysAllocGranulator::SysAllocGranulator(SysAllocPaged *apSysAllocPaged) : pGranulator(0), SysDirectThreshold(0), MaxHeapGranularity(0),
                                       MinAlign(0), MaxAlign(0), SysDirectFootprint(0) {
    Init(apSysAllocPaged);
}

void SysAllocGranulator::GetInfo(SysAllocPaged::Info *apInfo) const {
    apInfo->MinAlign = 0;
    apInfo->MaxAlign = 0;
    apInfo->Granularity = 0;
    apInfo->SysDirectThreshold = SysDirectThreshold;
    unsigned __int64 uiMaxHeapGranularity = MaxHeapGranularity;
    apInfo->HasRealloc = true;
    apInfo->MaxHeapGranularity = uiMaxHeapGranularity;
}

void *SysAllocGranulator::Alloc(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return pGranulator->Alloc(aiValue, aiValue2);
}

bool SysAllocGranulator::ReallocInPlace(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2, unsigned __int64 aiValue3) {
    return pGranulator->ReallocInPlace(apBuffer, aiValue, aiValue2, aiValue3);
}

bool SysAllocGranulator::Free(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return pGranulator->Free(apBuffer, aiValue, aiValue2);
}

void *SysAllocGranulator::AllocSysDirect(unsigned __int64 aiValue, unsigned __int64 aiValue2, unsigned __int64 *apValue,
                                         unsigned __int64 *apValue2) {
    unsigned __int64 uiValue = aiValue2 < 0x1000 ? 0x1000 : aiValue2;
    unsigned __int64 uiValue2 = aiValue2 < MinAlign ? MinAlign : aiValue2;
    unsigned __int64 uiValue3 = uiValue2 > MaxAlign ? MaxAlign : uiValue2;
    unsigned __int64 uiValue4 = uiValue3 < uiValue ? aiValue + uiValue : aiValue;
    *apValue = uiValue4;
    *apValue2 = uiValue3;
    SysDirectFootprint += uiValue4;
    return pGranulator->GetSysAlloc()->Alloc(uiValue4, uiValue3);
}

bool SysAllocGranulator::FreeSysDirect(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    SysDirectFootprint -= aiValue;
    return pGranulator->GetSysAlloc()->Free(apBuffer, aiValue, aiValue2);
}

void SysAllocGranulator::VisitMem(Heap::MemVisitor *apMemVisitor) const {
    pGranulator->VisitMem(apMemVisitor, Heap::MemVisitor::Cat_SysAlloc, Heap::MemVisitor::Cat_SysAllocFree);
}

void SysAllocGranulator::VisitSegments(Heap::SegVisitor *apSegVisitor, unsigned __int64 aiValue, unsigned __int64 aiValue2) const {
    pGranulator->VisitSegments(apSegVisitor, static_cast<unsigned int>(aiValue), static_cast<unsigned int>(aiValue2));
}

unsigned __int64 SysAllocGranulator::GetFootprint() const {
    return pGranulator->GetFootprint() + SysDirectFootprint;
}

unsigned __int64 SysAllocGranulator::GetBase() const {
    return pGranulator->GetSysAlloc()->GetBase();
}

unsigned __int64 SysAllocGranulator::GetSize() const {
    return pGranulator->GetSysAlloc()->GetSize();
}

void *SysAllocWrapper::Alloc(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    UsedSpace += aiValue;
    return pSysAlloc->Alloc(aiValue, aiValue2);
}

bool SysAllocWrapper::Free(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    UsedSpace -= aiValue;
    return pSysAlloc->Free(apBuffer, aiValue, aiValue2);
}

bool SysAllocWrapper::ReallocInPlace(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2, unsigned __int64 aiValue3) {
    UsedSpace += aiValue2 - aiValue;
    return pSysAlloc->ReallocInPlace(apBuffer, aiValue, aiValue2, aiValue3);
}

void *SysAllocWrapper::AllocSysDirect(unsigned __int64 aiValue, unsigned __int64 aiValue2, unsigned __int64 *apValue,
                                      unsigned __int64 *apValue2) {
    UsedSpace += aiValue;
    return pSysAlloc->AllocSysDirect(aiValue, aiValue2, apValue, apValue2);
}

bool SysAllocWrapper::FreeSysDirect(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    UsedSpace -= aiValue;
    return pSysAlloc->FreeSysDirect(apBuffer, aiValue, aiValue2);
}

void SysAllocWrapper::VisitMem(Heap::MemVisitor *apMemVisitor) const {
    pSysAlloc->VisitMem(apMemVisitor);
}

void SysAllocWrapper::VisitSegments(Heap::SegVisitor *apSegVisitor, unsigned __int64 aiValue, unsigned __int64 aiValue2) const {
    pSysAlloc->VisitSegments(apSegVisitor, aiValue, aiValue2);
}

void *SysAllocWrapper::AllocSysDirect(unsigned __int64 aiValue) {
    UsedSpace += (aiValue - 1 + SysGranularity) / SysGranularity * SysGranularity;
    return pSrcAlloc->Alloc((aiValue - 1 + SysGranularity) / SysGranularity * SysGranularity, MinAlign);
}

void SysAllocWrapper::FreeSysDirect(void *apBuffer, unsigned __int64 aiValue) {
    UsedSpace -= (aiValue - 1 + SysGranularity) / SysGranularity * SysGranularity;
    pSrcAlloc->Free(apBuffer, (aiValue - 1 + SysGranularity) / SysGranularity * SysGranularity, MinAlign);
}

unsigned __int64 SysAllocWrapper::GetFootprint() const {
    return pSysAlloc->GetFootprint();
}

unsigned __int64 SysAllocWrapper::GetUsedSpace() const {
    return UsedSpace;
}

HeapRoot::~HeapRoot() {}

}}  // namespace Scaleform::HeapPT
