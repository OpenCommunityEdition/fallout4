#pragma once
#include "scaleform/kernel/sf_heaptypes.h"

namespace Scaleform { namespace Heap { class SegVisitor; struct HeapSegment; }}
namespace Scaleform { namespace HeapPT { struct BinLNode; struct BinTNode; }}

namespace Scaleform {

namespace HeapPT {

struct BinLNode {
    Scaleform::HeapPT::BinLNode * pPrev;  // 0x0
    Scaleform::HeapPT::BinLNode * pNext;  // 0x8
    Scaleform::Heap::HeapSegment * pSegment;  // 0x10
    unsigned long ShortSize;  // 0x18
    unsigned long Filler;  // 0x1c
};

struct BinTNode : public Scaleform::HeapPT::BinLNode {
    unsigned __int64 Size;  // 0x20
    Scaleform::HeapPT::BinTNode * Parent;  // 0x28
    Scaleform::HeapPT::BinTNode * Child[2];  // 0x30
    unsigned __int64 Index;  // 0x40
};

struct ListBin {
    ListBin();
    void Reset();
    void PushNode(unsigned __int64, Scaleform::HeapPT::BinLNode *);
    void PullNode(unsigned __int64, Scaleform::HeapPT::BinLNode *);
    Scaleform::HeapPT::BinLNode * PullBest(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    Scaleform::HeapPT::BinLNode * PullBest(unsigned __int64);
    Scaleform::HeapPT::BinLNode * FindAligned(Scaleform::HeapPT::BinLNode *, unsigned __int64, unsigned __int64, unsigned __int64);
    static unsigned char * GetAlignedPtr(unsigned char *, unsigned __int64);
    static bool AlignmentIsOK(const Scaleform::HeapPT::BinLNode *, unsigned __int64, unsigned __int64, unsigned __int64);
    unsigned __int64 Mask;  // 0x0
    Scaleform::HeapPT::BinLNode * Roots[64];  // 0x8
};

struct TreeBin {
    TreeBin();
    void Reset();
    static unsigned __int64 ShiftForTreeIndex(unsigned __int64);
    static unsigned __int64 ComputeTreeIndex(unsigned __int64);
    void PushNode(Scaleform::HeapPT::BinTNode *);
    void PullNode(Scaleform::HeapPT::BinTNode *);
    Scaleform::HeapPT::BinTNode * FindBest(unsigned __int64);
    Scaleform::HeapPT::BinTNode * PullBest(unsigned __int64);
    const Scaleform::HeapPT::BinTNode * FindExactSize(unsigned __int64) const;
    unsigned __int64 Mask;  // 0x0
    Scaleform::HeapPT::BinTNode * Roots[64];  // 0x8
};

class FreeBin {
public:
    FreeBin();
    void Reset();
    static unsigned long * GetBitSet(const Scaleform::Heap::HeapSegment *);
    static unsigned __int64 GetSize(const void *);
    static unsigned __int64 GetBytes(const void *, unsigned __int64);
    static void SetSize(unsigned char *, unsigned __int64, unsigned __int64);
    static void MakeNode(Scaleform::Heap::HeapSegment *, unsigned char *, unsigned __int64, unsigned __int64);
    unsigned char * PullBest(unsigned __int64, unsigned __int64, unsigned __int64);
    unsigned char * PullBest(unsigned __int64);
    void Push(Scaleform::Heap::HeapSegment *, unsigned char *, unsigned __int64, unsigned __int64);
    void Push(unsigned char *);
    void Pull(unsigned char *);
    void Merge(unsigned char *, unsigned __int64, bool, bool);
    unsigned __int64 GetTotalFreeSpace(unsigned __int64 aiValue) const { return FreeBlocks << aiValue; }
    void VisitMem(Scaleform::Heap::MemVisitor *, unsigned __int64, Scaleform::Heap::MemVisitor::Category) const;
    void VisitUnused(Scaleform::Heap::SegVisitor *, unsigned __int64, unsigned int) const;
    void CheckIntegrity(unsigned __int64) const;
private:
    static void compilerAsserts();
    static Scaleform::HeapPT::BinLNode * getPrevAdjacent(unsigned char *, unsigned __int64);
    static Scaleform::HeapPT::BinLNode * getNextAdjacent(unsigned char *, unsigned __int64);
    void visitTree(const Scaleform::HeapPT::BinTNode *, Scaleform::Heap::MemVisitor *, unsigned __int64, Scaleform::Heap::MemVisitor::Category) const;
    void visitUnusedNode(const Scaleform::HeapPT::BinLNode *, Scaleform::Heap::SegVisitor *, unsigned __int64, unsigned int) const;
    void visitUnusedInTree(const Scaleform::HeapPT::BinTNode *, Scaleform::Heap::SegVisitor *, unsigned __int64, unsigned int) const;
    void checkBlockIntegrity(const Scaleform::HeapPT::BinLNode *, unsigned __int64) const;
    void checkTreeIntegrity(const Scaleform::HeapPT::BinTNode *, unsigned __int64) const;
    Scaleform::HeapPT::ListBin ListBin1;  // 0x0
    Scaleform::HeapPT::ListBin ListBin2;  // 0x208
    Scaleform::HeapPT::TreeBin TreeBin1;  // 0x410
    unsigned __int64 FreeBlocks;  // 0x618
};

}  // namespace HeapPT

}  // namespace Scaleform
