#pragma once
#include "scaleform/kernel/heappt/heappt_freebin.h"
#include "scaleform/kernel/sf_heaptypes.h"

namespace Scaleform { namespace Heap { class SegVisitor; struct HeapSegment; }}

namespace Scaleform {

namespace HeapPT {

class AllocBitSet2 {
public:
    AllocBitSet2(unsigned __int64);
    void Reset() { Bin.Reset(); }
    static unsigned long * GetBitSet(const Scaleform::Heap::HeapSegment *);
    unsigned __int64 GetBitSetWords(unsigned __int64) const;
    unsigned __int64 GetBitSetBytes(unsigned __int64) const;
    void InitSegment(Scaleform::Heap::HeapSegment *);
    void ReleaseSegment(Scaleform::Heap::HeapSegment *);
    void * Alloc(unsigned __int64, unsigned __int64, Scaleform::Heap::HeapSegment **);
    void * Alloc(unsigned __int64, Scaleform::Heap::HeapSegment **);
    void Free(Scaleform::Heap::HeapSegment *, void *);
    void * ReallocInPlace(Scaleform::Heap::HeapSegment *, void *, unsigned __int64, unsigned __int64 *);
    unsigned __int64 GetUsableSize(const Scaleform::Heap::HeapSegment *, const void *) const;
    unsigned __int64 GetAlignShift(const Scaleform::Heap::HeapSegment *, const void *, unsigned __int64) const;
    unsigned __int64 GetTotalFreeSpace() const;
    void VisitMem(Scaleform::Heap::MemVisitor *apMemVisitor, Scaleform::Heap::MemVisitor::Category aeCategory) const {
        Bin.VisitMem(apMemVisitor, MinAlignShift, aeCategory);
    }
    void VisitUnused(Scaleform::Heap::SegVisitor *apSegVisitor, unsigned int auiValue) const {
        Bin.VisitUnused(apSegVisitor, MinAlignShift, auiValue);
    }
    void CheckIntegrity() const { Bin.CheckIntegrity(MinAlignShift); }
private:
    unsigned __int64 MinAlignShift;  // 0x0
    unsigned __int64 MinAlignMask;  // 0x8
    Scaleform::HeapPT::FreeBin Bin;  // 0x10
};

}  // namespace HeapPT

}  // namespace Scaleform
