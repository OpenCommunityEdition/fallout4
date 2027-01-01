#pragma once
#include "scaleform/kernel/heappt/heappt_allocbitset2.h"
#include "scaleform/kernel/sf_list.h"

namespace Scaleform { class MemoryHeapPT; class SysAllocPaged; }
namespace Scaleform { namespace Heap { class MemVisitor; class SegVisitor; struct HeapSegment; }}
namespace Scaleform { namespace HeapPT { class Bookkeeper; struct HeapOtherStats; }}

namespace Scaleform {

namespace HeapPT {

struct HeapOtherStats {
    unsigned __int64 Segments;  // 0x0
    unsigned __int64 Bookkeeping;  // 0x8
    unsigned __int64 DynamicGranularity;  // 0x10
    unsigned __int64 SysDirectSpace;  // 0x18
};

class AllocEngine {
public:
    struct TinyBlock : public Scaleform::ListNode<Scaleform::HeapPT::AllocEngine::TinyBlock> {
        Scaleform::Heap::HeapSegment * pSegment;  // 0x10
    };
    typedef Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment> SegmentListType;
    typedef Scaleform::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock> TinyListType;
    AllocEngine(Scaleform::SysAllocPaged *, Scaleform::MemoryHeapPT *, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    ~AllocEngine();
    bool IsValid() const { return Valid; }
    unsigned __int64 SetLimit(unsigned __int64);
    void SetLimitHandler(void *apBuffer) { pLimHandler = apBuffer; }
    void FreeAll();
    void * Alloc(unsigned __int64, unsigned __int64);
    void * Alloc(unsigned __int64);
    void * Realloc(void *, unsigned __int64);
    void * Realloc(Scaleform::Heap::HeapSegment *, void *, unsigned __int64);
    void Free(void *);
    void Free(Scaleform::Heap::HeapSegment *, void *);
    unsigned __int64 GetUsableSize(Scaleform::Heap::HeapSegment *, const void *);
    unsigned __int64 GetUsableSize(const void *);
    unsigned __int64 GetFootprint() const;
    unsigned __int64 GetUsedSpace() const;
    void ReleaseCachedMem();
    void VisitMem(Scaleform::Heap::MemVisitor *, unsigned int) const;
    void VisitSegments(Scaleform::Heap::SegVisitor *) const;
    void GetHeapOtherStats(Scaleform::HeapPT::HeapOtherStats *) const;
    void CheckIntegrity() const { Allocator.CheckIntegrity(); }
private:
    static void compilerAsserts();
    Scaleform::Heap::HeapSegment * allocSegment(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, bool *);
    Scaleform::Heap::HeapSegment * allocSegmentNoGranulator(unsigned __int64, unsigned __int64, bool *);
    Scaleform::Heap::HeapSegment * allocSegmentLocked(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, bool *);
    void freeSegment(Scaleform::Heap::HeapSegment *);
    void freeSegmentLocked(Scaleform::Heap::HeapSegment *);
    unsigned __int64 calcDynaSize() const;
    Scaleform::Heap::HeapSegment * allocSegmentBitSet(unsigned __int64, unsigned __int64, bool *);
    Scaleform::Heap::HeapSegment * allocSegmentBitSet(unsigned __int64, unsigned __int64, unsigned __int64, bool *);
    void freeSegmentBitSet(Scaleform::Heap::HeapSegment *);
    void * allocSysDirect(unsigned __int64, unsigned __int64);
    void * reallocSysDirect(Scaleform::Heap::HeapSegment *, void *, unsigned __int64);
    void * reallocGeneral(Scaleform::Heap::HeapSegment *, void *, unsigned __int64, unsigned __int64, unsigned __int64);
    void * allocBitSet(unsigned __int64, unsigned __int64);
    void * allocBitSet(unsigned __int64);
    void * allocSegmentTiny(unsigned int);
    void releaseSegmentTiny(Scaleform::Heap::HeapSegment *);
    void freeSegmentTiny(Scaleform::Heap::HeapSegment *);
    void * allocTiny(unsigned int);
    void freeTiny(Scaleform::Heap::HeapSegment *, Scaleform::HeapPT::AllocEngine::TinyBlock *);
    Scaleform::MemoryHeapPT * pHeap;  // 0x0
    Scaleform::SysAllocPaged * pSysAlloc;  // 0x8
    Scaleform::HeapPT::Bookkeeper * pBookkeeper;  // 0x10
    unsigned __int64 MinAlignShift;  // 0x18
    unsigned __int64 MinAlignMask;  // 0x20
    Scaleform::HeapPT::AllocBitSet2 Allocator;  // 0x28
    Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment> SegmentList;  // 0x658
    Scaleform::List<Scaleform::HeapPT::AllocEngine::TinyBlock, Scaleform::HeapPT::AllocEngine::TinyBlock> TinyBlocks[8];  // 0x668
    bool AllowTinyBlocks;  // 0x6e8
    bool AllowDynaSize;  // 0x6e9
    bool Valid;  // 0x6ea
    bool HasRealloc;  // 0x6eb
    unsigned __int64 SysGranularity;  // 0x6f0
    unsigned __int64 Granularity;  // 0x6f8
    unsigned __int64 Reserve;  // 0x700
    unsigned __int64 Threshold;  // 0x708
    unsigned __int64 SysDirectThreshold;  // 0x710
    unsigned __int64 Footprint;  // 0x718
    unsigned __int64 TinyFreeSpace;  // 0x720
    unsigned __int64 SysDirectSpace;  // 0x728
    Scaleform::Heap::HeapSegment * pCachedBSeg;  // 0x730
    Scaleform::Heap::HeapSegment * pCachedTSeg;  // 0x738
    unsigned __int64 Limit;  // 0x740
    void * pLimHandler;  // 0x748
};

}  // namespace HeapPT

}  // namespace Scaleform
