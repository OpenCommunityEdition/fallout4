#pragma once
#include "scaleform/kernel/heappt/heappt_alloclite.h"
#include "scaleform/kernel/sf_heaptypes.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

namespace Scaleform { class SysAllocPaged; }
namespace Scaleform { namespace Heap { class SegVisitor; }}
namespace Scaleform { namespace HeapPT { struct HdrPage; struct TreeSeg; }}

namespace Scaleform {

namespace HeapPT {

struct HdrPage : public Scaleform::ListNode<Scaleform::HeapPT::HdrPage> {
    unsigned __int64 UseCount;  // 0x10
    unsigned __int64 Filler[5];  // 0x18
};

class Granulator {
public:
    struct SegListAccessor {
        static void SetPrev(Scaleform::HeapPT::TreeSeg *, Scaleform::HeapPT::TreeSeg *);
        static void SetNext(Scaleform::HeapPT::TreeSeg *, Scaleform::HeapPT::TreeSeg *);
        static Scaleform::HeapPT::TreeSeg * GetPrev(Scaleform::HeapPT::TreeSeg *);
        static const Scaleform::HeapPT::TreeSeg * GetPrev(const Scaleform::HeapPT::TreeSeg *);
        static Scaleform::HeapPT::TreeSeg * GetNext(Scaleform::HeapPT::TreeSeg *);
        static const Scaleform::HeapPT::TreeSeg * GetNext(const Scaleform::HeapPT::TreeSeg *);
    };
    struct SegTreeAccessor {
        static unsigned __int64 GetKey(const Scaleform::HeapPT::TreeSeg *);
        static const Scaleform::HeapPT::TreeSeg * GetChild(const Scaleform::HeapPT::TreeSeg *, unsigned __int64);
        static Scaleform::HeapPT::TreeSeg * GetChild(Scaleform::HeapPT::TreeSeg *, unsigned __int64);
        static Scaleform::HeapPT::TreeSeg ** GetChildPtr(Scaleform::HeapPT::TreeSeg *, unsigned __int64);
        static const Scaleform::HeapPT::TreeSeg * GetParent(const Scaleform::HeapPT::TreeSeg *);
        static Scaleform::HeapPT::TreeSeg * GetParent(Scaleform::HeapPT::TreeSeg *);
        static void SetParent(Scaleform::HeapPT::TreeSeg *, Scaleform::HeapPT::TreeSeg *);
        static void SetChild(Scaleform::HeapPT::TreeSeg *, unsigned __int64, Scaleform::HeapPT::TreeSeg *);
        static void ClearLinks(Scaleform::HeapPT::TreeSeg *);
    };
    typedef Scaleform::HeapPT::TreeSeg Segment;
    typedef Scaleform::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage> HdrListType;
    typedef Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor> SegListType;
    typedef Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor> SegTreeType;
    Granulator(Scaleform::SysAllocPaged *, unsigned __int64, unsigned __int64, unsigned __int64);
    Scaleform::SysAllocPaged * GetSysAlloc() { return pSysAlloc; }
    unsigned __int64 GetGranularity();
    void * Alloc(unsigned __int64, unsigned __int64);
    bool ReallocInPlace(void *, unsigned __int64, unsigned __int64, unsigned __int64);
    bool Free(void *, unsigned __int64, unsigned __int64);
    unsigned __int64 GetFootprint() const { return Footprint; }
    unsigned __int64 GetUsedSpace() const;
    unsigned __int64 GetBase() const;
    unsigned __int64 GetSize() const;
    const Scaleform::HeapPT::TreeSeg * GetAllocSegment(const void *) const;
    void VisitMem(Scaleform::Heap::MemVisitor *, Scaleform::Heap::MemVisitor::Category, Scaleform::Heap::MemVisitor::Category) const;
    void VisitSegments(Scaleform::Heap::SegVisitor *, unsigned int, unsigned int) const;
    unsigned __int64 GetMinBase() const;
private:
    bool allocSegment(unsigned __int64, unsigned __int64);
    bool freeSegment(Scaleform::HeapPT::TreeSeg *);
    void * alloc(unsigned __int64, unsigned __int64);
    bool hasHeaders(const Scaleform::HeapPT::TreeSeg *) const;
    unsigned char * getSegBase(Scaleform::HeapPT::TreeSeg *);
    unsigned __int64 getSegSize(const Scaleform::HeapPT::TreeSeg *) const;
    void visitSegments(const Scaleform::HeapPT::TreeSeg *, Scaleform::Heap::SegVisitor *, unsigned int) const;
    Scaleform::SysAllocPaged * pSysAlloc;  // 0x0
    unsigned __int64 Granularity;  // 0x8
    unsigned __int64 HdrPageSize;  // 0x10
    unsigned __int64 HdrCapacity;  // 0x18
    unsigned __int64 MinAlign;  // 0x20
    unsigned __int64 MaxAlign;  // 0x28
    bool HasRealloc;  // 0x30
    Scaleform::List<Scaleform::HeapPT::HdrPage, Scaleform::HeapPT::HdrPage> HdrList;  // 0x38
    Scaleform::List2<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegListAccessor> FreeSeg;  // 0x48
    Scaleform::RadixTree<Scaleform::HeapPT::TreeSeg, Scaleform::HeapPT::Granulator::SegTreeAccessor> UsedSeg;  // 0x88
    unsigned __int64 Footprint;  // 0x90
    Scaleform::HeapPT::AllocLite Allocator;  // 0x98
};

}  // namespace HeapPT

}  // namespace Scaleform
