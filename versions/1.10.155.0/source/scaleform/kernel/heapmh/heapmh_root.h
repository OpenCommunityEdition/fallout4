#pragma once
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_radixtree.h"

namespace Scaleform { class MemoryHeapMH; class SysAlloc; }
namespace Scaleform { namespace HeapMH { struct DebugDataMH; struct MagicHeader; struct NodeMH; struct PageMH; struct TreeNodeAccessor; }}

namespace Scaleform {

namespace HeapMH {

struct PageMH : public Scaleform::ListNode<Scaleform::HeapMH::PageMH> {
    Scaleform::MemoryHeapMH * pHeap;  // 0x10
    unsigned char * Start;  // 0x18
};

struct PageTableMH {
    struct Level0Entry {
        Scaleform::HeapMH::PageMH * FirstPage;  // 0x0
        unsigned __int64 SizeMask;  // 0x8
    };
    Scaleform::HeapMH::PageTableMH::Level0Entry Entries[128];  // 0x0
};

struct MagicHeader {
    unsigned long GetIndex0() const { return Index & 0x7F; }
    unsigned long GetIndex1() const { return Index >> 7; }
    unsigned short Magic;  // 0x0
    unsigned short UseCount;  // 0x2
    unsigned long Index;  // 0x4
    Scaleform::HeapMH::DebugDataMH * DebugHeader;  // 0x8
};

struct NodeMH {
    static unsigned __int64 GetNodeSize(unsigned __int64);
    Scaleform::MemoryHeapMH * GetHeap() const { return reinterpret_cast<Scaleform::MemoryHeapMH *>(pHeap & ~0x3); }
    unsigned __int64 GetAlign() const;
    void SetHeap(Scaleform::MemoryHeapMH *, unsigned __int64);
    Scaleform::HeapMH::NodeMH * Parent;  // 0x0
    Scaleform::HeapMH::NodeMH * Child[2];  // 0x8
    unsigned __int64 pHeap;  // 0x18
    unsigned __int64 Align;  // 0x20
};

struct TreeNodeAccessor {
    static unsigned __int64 GetKey(const Scaleform::HeapMH::NodeMH *);
    static const Scaleform::HeapMH::NodeMH * GetChild(const Scaleform::HeapMH::NodeMH *, unsigned __int64);
    static Scaleform::HeapMH::NodeMH * GetChild(Scaleform::HeapMH::NodeMH *, unsigned __int64);
    static Scaleform::HeapMH::NodeMH ** GetChildPtr(Scaleform::HeapMH::NodeMH *, unsigned __int64);
    static const Scaleform::HeapMH::NodeMH * GetParent(const Scaleform::HeapMH::NodeMH *);
    static Scaleform::HeapMH::NodeMH * GetParent(Scaleform::HeapMH::NodeMH *);
    static void SetParent(Scaleform::HeapMH::NodeMH *, Scaleform::HeapMH::NodeMH *);
    static void SetChild(Scaleform::HeapMH::NodeMH *, unsigned __int64, Scaleform::HeapMH::NodeMH *);
    static void ClearLinks(Scaleform::HeapMH::NodeMH *);
};

struct MagicHeadersInfo {
    Scaleform::HeapMH::MagicHeader * Header1;  // 0x0
    Scaleform::HeapMH::MagicHeader * Header2;  // 0x8
    unsigned long * BitSet;  // 0x10
    unsigned char * AlignedStart;  // 0x18
    unsigned char * AlignedEnd;  // 0x20
    unsigned char * Bound;  // 0x28
    Scaleform::HeapMH::PageMH * Page;  // 0x30
};

struct PageInfoMH {
    Scaleform::HeapMH::PageMH * Page;  // 0x0
    Scaleform::HeapMH::NodeMH * Node;  // 0x8
    unsigned __int64 UsableSize;  // 0x10
};

class RootMH {
public:
    typedef Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor> HeapTreeType;
    RootMH(Scaleform::SysAlloc *);
    ~RootMH();
    void FreeTables();
    Scaleform::SysAlloc * GetSysAlloc() { return pSysAlloc; }
    Scaleform::MemoryHeapMH * CreateHeap(const char *, Scaleform::MemoryHeapMH *, const Scaleform::MemoryHeap::HeapDesc &);
    void DestroyHeap(Scaleform::MemoryHeapMH *);
    Scaleform::LockSafe * GetLock() { return &RootLock; }
    Scaleform::HeapMH::PageMH * AllocPage(Scaleform::MemoryHeapMH *);
    void FreePage(Scaleform::HeapMH::PageMH *);
    unsigned long GetPageIndex(const Scaleform::HeapMH::PageMH *) const;
    Scaleform::HeapMH::PageMH * ResolveAddress(unsigned __int64) const;
    Scaleform::HeapMH::NodeMH * AddToGlobalTree(unsigned char *, unsigned __int64, unsigned __int64, Scaleform::MemoryHeapMH *);
    Scaleform::HeapMH::NodeMH * FindNodeInGlobalTree(unsigned char *);
    void RemoveFromGlobalTree(Scaleform::HeapMH::NodeMH *);
private:
    bool allocPagePool();
    static void setMagic(unsigned char *, unsigned int);
    static void clearMagic(unsigned char *);
public:
    static Scaleform::MemoryHeap::HeapTracer * pTracer;
private:
    Scaleform::SysAlloc * pSysAlloc;  // 0x0
    Scaleform::LockSafe RootLock;  // 0x8
    Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH> FreePages;  // 0x30
    unsigned int TableCount;  // 0x40
    Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor> HeapTree;  // 0x48
};

}  // namespace HeapMH

}  // namespace Scaleform
