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
        static UPInt GetKey(const DualTNode *node) { return node->Size; }
        static DualTNode *GetChild(DualTNode *node, UPInt i) { return node->Child[i]; }
        static const DualTNode *GetChild(const DualTNode *node, UPInt i) { return node->Child[i]; }
        static DualTNode **GetChildPtr(DualTNode *node, UPInt i) { return &node->Child[i]; }

        static DualTNode *GetParent(DualTNode *node) { return node->Parent; }
        static const DualTNode *GetParent(const DualTNode *node) { return node->Parent; }

        static void SetParent(DualTNode *node, DualTNode *parent) { node->Parent = parent; }
        static void SetChild(DualTNode *node, UPInt i, DualTNode *child) { node->Child[i] = child; }
        static void ClearLinks(DualTNode *node) { node->Parent = node->Child[0] = node->Child[1] = 0; }
    };
    struct AddrAccessor {
        static UPInt GetKey(const DualTNode *node) { return (UPInt)node; }
        static DualTNode *GetChild(DualTNode *node, UPInt i) { return node->AddrChild[i]; }
        static const DualTNode *GetChild(const DualTNode *node, UPInt i) { return node->AddrChild[i]; }
        static DualTNode **GetChildPtr(DualTNode *node, UPInt i) { return &node->AddrChild[i]; }

        static DualTNode *GetParent(DualTNode *node) { return node->AddrParent; }
        static const DualTNode *GetParent(const DualTNode *node) { return node->AddrParent; }

        static void SetParent(DualTNode *node, DualTNode *parent) { node->AddrParent = parent; }
        static void SetChild(DualTNode *node, UPInt i, DualTNode *child) { node->AddrChild[i] = child; }
        static void ClearLinks(DualTNode *node) { node->AddrParent = node->AddrChild[0] = node->AddrChild[1] = 0; }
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
