#pragma once
#include "scaleform/kernel/heappt/heappt_allocbitset1.h"
#include "scaleform/kernel/sf_list.h"

namespace Scaleform { class SysAllocPaged; }
namespace Scaleform { namespace Heap { class MemVisitor; class SegVisitor; struct HeapSegment; }}

namespace Scaleform {

namespace HeapPT {

class Bookkeeper {
public:
    typedef Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment> SegmentListType;
    Bookkeeper(Scaleform::SysAllocPaged *, unsigned __int64);
    Scaleform::SysAllocPaged * GetSysAlloc();
    void * Alloc(unsigned __int64);
    void Free(void *, unsigned __int64);
    void VisitMem(Scaleform::Heap::MemVisitor *, unsigned int) const;
    void VisitSegments(Scaleform::Heap::SegVisitor *) const;
    unsigned __int64 GetFootprint() const { return Footprint; }
    unsigned __int64 GetUsedSpace() const;
private:
    unsigned __int64 getHeaderSize(unsigned __int64) const;
    Scaleform::Heap::HeapSegment * allocSegment(unsigned __int64);
    void freeSegment(Scaleform::Heap::HeapSegment *);
    Scaleform::SysAllocPaged * pSysAlloc;  // 0x0
    unsigned __int64 Granularity;  // 0x8
    Scaleform::List<Scaleform::Heap::HeapSegment, Scaleform::Heap::HeapSegment> SegmentList;  // 0x10
    Scaleform::HeapPT::AllocBitSet1 Allocator;  // 0x20
    unsigned __int64 Footprint;  // 0x650
};

}  // namespace HeapPT

}  // namespace Scaleform
