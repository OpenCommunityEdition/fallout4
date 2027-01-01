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
    // Segments that are not in the tree use its links for a list.
    struct SegListAccessor {
        static void SetPrev(TreeSeg *self, TreeSeg *what) { self->AddrChild[0] = what; }
        static void SetNext(TreeSeg *self, TreeSeg *what) { self->AddrChild[1] = what; }
        static const TreeSeg *GetPrev(const TreeSeg *self) { return self->AddrChild[0]; }
        static const TreeSeg *GetNext(const TreeSeg *self) { return self->AddrChild[1]; }
        static TreeSeg *GetPrev(TreeSeg *self) { return self->AddrChild[0]; }
        static TreeSeg *GetNext(TreeSeg *self) { return self->AddrChild[1]; }
    };
    struct SegTreeAccessor {
        static UPInt GetKey(const TreeSeg *node) { return (UPInt)node->Buffer; }
        static TreeSeg *GetChild(TreeSeg *node, UPInt i) { return node->AddrChild[i]; }
        static const TreeSeg *GetChild(const TreeSeg *node, UPInt i) { return node->AddrChild[i]; }
        static TreeSeg **GetChildPtr(TreeSeg *node, UPInt i) { return &node->AddrChild[i]; }

        static TreeSeg *GetParent(TreeSeg *node) { return node->AddrParent; }
        static const TreeSeg *GetParent(const TreeSeg *node) { return node->AddrParent; }

        static void SetParent(TreeSeg *node, TreeSeg *parent) { node->AddrParent = parent; }
        static void SetChild(TreeSeg *node, UPInt i, TreeSeg *child) { node->AddrChild[i] = child; }
        static void ClearLinks(TreeSeg *node) { node->AddrParent = node->AddrChild[0] = node->AddrChild[1] = 0; }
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
