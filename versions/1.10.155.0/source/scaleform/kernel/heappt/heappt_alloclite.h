#pragma once
#include "scaleform/kernel/sf_heaptypes.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

namespace Scaleform { namespace Heap { class SegVisitor; struct HeapSegment; }}
namespace Scaleform { namespace HeapPT { struct DualTNode; struct HdrPage; struct TreeSeg; }}

namespace Scaleform {

namespace HeapPT {

struct TreeSeg {
    Scaleform::HeapPT::TreeSeg * AddrParent;  // 0x0
    Scaleform::HeapPT::TreeSeg * AddrChild[2];  // 0x8
    Scaleform::HeapPT::HdrPage * Headers;  // 0x18
    unsigned char * Buffer;  // 0x20
    unsigned __int64 Size;  // 0x28
    unsigned __int64 UseCount;  // 0x30
    unsigned long AlignShift;  // 0x38
    unsigned long HeadBytes;  // 0x3c
};

struct DualTNode : public Scaleform::ListNode<Scaleform::HeapPT::DualTNode> {
    static unsigned char * GetAlignedPtr(unsigned char *, unsigned __int64);
    bool AlignmentIsOK(unsigned __int64, unsigned __int64, unsigned __int64) const;
    Scaleform::HeapPT::DualTNode * Parent;  // 0x10
    Scaleform::HeapPT::DualTNode * Child[2];  // 0x18
    Scaleform::HeapPT::DualTNode * AddrParent;  // 0x28
    Scaleform::HeapPT::DualTNode * AddrChild[2];  // 0x30
    Scaleform::HeapPT::TreeSeg * ParentSeg;  // 0x40
    unsigned __int64 Size;  // 0x48
};

class AllocLite {
public:
    enum ReallocResult {
        ReallocSucceeded,
        ReallocShrinkedAtTail,
        ReallocFailed,
        ReallocFailedAtTail,
    };
    struct SizeAccessor {
        static unsigned __int64 GetKey(const Scaleform::HeapPT::DualTNode *);
        static const Scaleform::HeapPT::DualTNode * GetChild(const Scaleform::HeapPT::DualTNode *, unsigned __int64);
        static Scaleform::HeapPT::DualTNode * GetChild(Scaleform::HeapPT::DualTNode *, unsigned __int64);
        static Scaleform::HeapPT::DualTNode ** GetChildPtr(Scaleform::HeapPT::DualTNode *, unsigned __int64);
        static const Scaleform::HeapPT::DualTNode * GetParent(const Scaleform::HeapPT::DualTNode *);
        static Scaleform::HeapPT::DualTNode * GetParent(Scaleform::HeapPT::DualTNode *);
        static void SetParent(Scaleform::HeapPT::DualTNode *, Scaleform::HeapPT::DualTNode *);
        static void SetChild(Scaleform::HeapPT::DualTNode *, unsigned __int64, Scaleform::HeapPT::DualTNode *);
        static void ClearLinks(Scaleform::HeapPT::DualTNode *);
    };
    struct AddrAccessor {
        static unsigned __int64 GetKey(const Scaleform::HeapPT::DualTNode *);
        static const Scaleform::HeapPT::DualTNode * GetChild(const Scaleform::HeapPT::DualTNode *, unsigned __int64);
        static Scaleform::HeapPT::DualTNode * GetChild(Scaleform::HeapPT::DualTNode *, unsigned __int64);
        static Scaleform::HeapPT::DualTNode ** GetChildPtr(Scaleform::HeapPT::DualTNode *, unsigned __int64);
        static const Scaleform::HeapPT::DualTNode * GetParent(const Scaleform::HeapPT::DualTNode *);
        static Scaleform::HeapPT::DualTNode * GetParent(Scaleform::HeapPT::DualTNode *);
        static void SetParent(Scaleform::HeapPT::DualTNode *, Scaleform::HeapPT::DualTNode *);
        static void SetChild(Scaleform::HeapPT::DualTNode *, unsigned __int64, Scaleform::HeapPT::DualTNode *);
        static void ClearLinks(Scaleform::HeapPT::DualTNode *);
    };
    typedef Scaleform::HeapPT::DualTNode FreeNode;
    typedef Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor> SizeTreeType;
    typedef Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor> AddrTreeType;
    AllocLite(unsigned __int64);
    void InitSegment(Scaleform::HeapPT::TreeSeg *);
    void ReleaseSegment(Scaleform::HeapPT::TreeSeg *);
    void * Alloc(unsigned __int64, unsigned __int64, Scaleform::HeapPT::TreeSeg **);
    void Free(Scaleform::HeapPT::TreeSeg *, void *, unsigned __int64, unsigned __int64);
    Scaleform::HeapPT::AllocLite::ReallocResult ReallocInPlace(Scaleform::HeapPT::TreeSeg *, void *, unsigned __int64, unsigned __int64, unsigned __int64);
    void Extend(Scaleform::HeapPT::TreeSeg *, unsigned __int64);
    bool TrimAt(Scaleform::HeapPT::TreeSeg *, unsigned char *);
    unsigned __int64 GetMinSize() const { return MinSize; }
    unsigned __int64 GetFreeBytes() const { return FreeBlocks << MinShift; }
    void VisitMem(Scaleform::Heap::MemVisitor *, Scaleform::Heap::MemVisitor::Category) const;
    void VisitUnused(Scaleform::Heap::SegVisitor *, unsigned int) const;
private:
    void pushNode(Scaleform::HeapPT::DualTNode *, Scaleform::HeapPT::TreeSeg *, unsigned __int64);
    void pullNode(Scaleform::HeapPT::DualTNode *);
    Scaleform::HeapPT::DualTNode * pullBest(unsigned __int64, unsigned __int64);
    Scaleform::HeapPT::DualTNode * pullBest(unsigned __int64);
    void splitNode(Scaleform::HeapPT::DualTNode *, unsigned char *, unsigned __int64);
    void visitTree(const Scaleform::HeapPT::DualTNode *, Scaleform::Heap::HeapSegment *, Scaleform::Heap::MemVisitor *, Scaleform::Heap::MemVisitor::Category) const;
    void visitUnusedNode(const Scaleform::HeapPT::DualTNode *, Scaleform::Heap::SegVisitor *, unsigned int) const;
    void visitUnusedInTree(const Scaleform::HeapPT::DualTNode *, Scaleform::Heap::SegVisitor *, unsigned int) const;
    unsigned __int64 MinShift;  // 0x0
    unsigned __int64 MinSize;  // 0x8
    unsigned __int64 MinMask;  // 0x10
    Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::SizeAccessor> SizeTree;  // 0x18
    Scaleform::RadixTree<Scaleform::HeapPT::DualTNode, Scaleform::HeapPT::AllocLite::AddrAccessor> AddrTree;  // 0x20
    unsigned __int64 FreeBlocks;  // 0x28
};

}  // namespace HeapPT

}  // namespace Scaleform
