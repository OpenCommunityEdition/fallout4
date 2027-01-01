#pragma once
#include "scaleform/kernel/heappt/heappt_freebin.h"
#include "scaleform/kernel/sf_heaptypes.h"

namespace Scaleform { namespace Heap { class SegVisitor; struct HeapSegment; }}

namespace Scaleform {

namespace HeapPT {

class AllocBitSet1 {
public:
    AllocBitSet1(unsigned __int64);
    static unsigned long * GetBitSet(const Scaleform::Heap::HeapSegment *);
    unsigned __int64 GetBitSetWords(unsigned __int64) const;
    unsigned __int64 GetBitSetBytes(unsigned __int64) const;
    void InitSegment(Scaleform::Heap::HeapSegment *);
    void ReleaseSegment(Scaleform::Heap::HeapSegment *);
    unsigned __int64 AlignSize(unsigned __int64) const;
    void * Alloc(unsigned __int64, Scaleform::Heap::HeapSegment **);
    void Free(Scaleform::Heap::HeapSegment *, void *, unsigned __int64);
    unsigned __int64 GetTotalFreeSpace() const;
    void VisitMem(Scaleform::Heap::MemVisitor *, Scaleform::Heap::MemVisitor::Category) const;
    void VisitUnused(Scaleform::Heap::SegVisitor *, unsigned int) const;
private:
    static void clrBit(unsigned long *, unsigned __int64);
    static void setBit(unsigned long *, unsigned __int64);
    static void markBusy(unsigned long *, unsigned __int64, unsigned __int64);
    static void markFree(unsigned long *, unsigned __int64, unsigned __int64);
    static bool isZero(const unsigned long *, unsigned __int64);
    unsigned __int64 MinAlignShift;  // 0x0
    unsigned __int64 MinAlignMask;  // 0x8
    Scaleform::HeapPT::FreeBin Bin;  // 0x10
};

}  // namespace HeapPT

}  // namespace Scaleform
