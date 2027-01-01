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
    unsigned __int64 GetBitSetWords(unsigned __int64 aiValue) const { return (MinAlignMask + aiValue >> MinAlignShift) + 31 >> 5; }
    unsigned __int64 GetBitSetBytes(unsigned __int64) const;
    void InitSegment(Scaleform::Heap::HeapSegment *);
    void ReleaseSegment(Scaleform::Heap::HeapSegment *);
    unsigned __int64 AlignSize(unsigned __int64 aiValue) const { return MinAlignMask + aiValue & ~MinAlignMask; }
    void * Alloc(unsigned __int64, Scaleform::Heap::HeapSegment **);
    void Free(Scaleform::Heap::HeapSegment *, void *, unsigned __int64);
    unsigned __int64 GetTotalFreeSpace() const;
    void VisitMem(Scaleform::Heap::MemVisitor *apMemVisitor, Scaleform::Heap::MemVisitor::Category aeCategory) const {
        Bin.VisitMem(apMemVisitor, MinAlignShift, aeCategory);
    }
    void VisitUnused(Scaleform::Heap::SegVisitor *apSegVisitor, unsigned int auiValue) const {
        Bin.VisitUnused(apSegVisitor, MinAlignShift, auiValue);
    }
private:
    static void clrBit(unsigned long *apValue, unsigned __int64 aiValue) { apValue[aiValue >> 5] &= ~(1 << (aiValue & 0x1F)); }
    static void setBit(unsigned long *apValue, unsigned __int64 aiValue) { apValue[aiValue >> 5] |= 1 << (aiValue & 0x1F); }
    static void markBusy(unsigned long *apValue, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
        apValue[aiValue >> 5] |= 1 << (aiValue & 0x1F);
        apValue[aiValue + (aiValue2 - 1) >> 5] |= 1 << (aiValue + (aiValue2 - 1) & 0x1F);
    }
    static void markFree(unsigned long *apValue, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
        apValue[aiValue >> 5] &= ~(1 << (aiValue & 0x1F));
        apValue[aiValue + (aiValue2 - 1) >> 5] &= ~(1 << (aiValue + (aiValue2 - 1) & 0x1F));
    }
    static bool isZero(const unsigned long *apValue, unsigned __int64 aiValue) {
        return (apValue[aiValue >> 5] & (1 << (aiValue & 0x1F))) == 0;
    }
    unsigned __int64 MinAlignShift;  // 0x0
    unsigned __int64 MinAlignMask;  // 0x8
    Scaleform::HeapPT::FreeBin Bin;  // 0x10
};

}  // namespace HeapPT

}  // namespace Scaleform
