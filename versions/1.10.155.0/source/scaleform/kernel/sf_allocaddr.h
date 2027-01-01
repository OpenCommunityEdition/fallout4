#pragma once
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

namespace Scaleform { class MemoryHeap; struct AllocAddrNode; }

namespace Scaleform {

struct AllocAddrNode : public Scaleform::ListNode<Scaleform::AllocAddrNode> {
    Scaleform::AllocAddrNode * AddrParent;  // 0x10
    Scaleform::AllocAddrNode * AddrChild[2];  // 0x18
    Scaleform::AllocAddrNode * SizeParent;  // 0x28
    Scaleform::AllocAddrNode * SizeChild[2];  // 0x30
    unsigned __int64 Addr;  // 0x40
    unsigned __int64 Size;  // 0x48
};

class AllocAddr {
public:
    struct SizeAccessor {
        static unsigned __int64 GetKey(const Scaleform::AllocAddrNode *);
        static const Scaleform::AllocAddrNode * GetChild(const Scaleform::AllocAddrNode *, unsigned __int64);
        static Scaleform::AllocAddrNode * GetChild(Scaleform::AllocAddrNode *, unsigned __int64);
        static Scaleform::AllocAddrNode ** GetChildPtr(Scaleform::AllocAddrNode *, unsigned __int64);
        static const Scaleform::AllocAddrNode * GetParent(const Scaleform::AllocAddrNode *);
        static Scaleform::AllocAddrNode * GetParent(Scaleform::AllocAddrNode *);
        static void SetParent(Scaleform::AllocAddrNode *, Scaleform::AllocAddrNode *);
        static void SetChild(Scaleform::AllocAddrNode *, unsigned __int64, Scaleform::AllocAddrNode *);
        static void ClearLinks(Scaleform::AllocAddrNode *);
    };
    struct AddrAccessor {
        static unsigned __int64 GetKey(const Scaleform::AllocAddrNode *);
        static const Scaleform::AllocAddrNode * GetChild(const Scaleform::AllocAddrNode *, unsigned __int64);
        static Scaleform::AllocAddrNode * GetChild(Scaleform::AllocAddrNode *, unsigned __int64);
        static Scaleform::AllocAddrNode ** GetChildPtr(Scaleform::AllocAddrNode *, unsigned __int64);
        static const Scaleform::AllocAddrNode * GetParent(const Scaleform::AllocAddrNode *);
        static Scaleform::AllocAddrNode * GetParent(Scaleform::AllocAddrNode *);
        static void SetParent(Scaleform::AllocAddrNode *, Scaleform::AllocAddrNode *);
        static void SetChild(Scaleform::AllocAddrNode *, unsigned __int64, Scaleform::AllocAddrNode *);
        static void ClearLinks(Scaleform::AllocAddrNode *);
    };
    typedef Scaleform::AllocAddrNode FreeNode;
    typedef Scaleform::RadixTreeMulti<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor> SizeTreeType;
    typedef Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor> AddrTreeType;
    AllocAddr(Scaleform::MemoryHeap *, unsigned __int64, unsigned __int64);
    AllocAddr(Scaleform::MemoryHeap *);
    ~AllocAddr();
    void AddSegment(unsigned __int64, unsigned __int64);
    void RemoveSegment(unsigned __int64, unsigned __int64);
    unsigned __int64 Alloc(unsigned __int64, unsigned __int64);
    unsigned __int64 Alloc(unsigned __int64);
    unsigned __int64 Free(unsigned __int64, unsigned __int64);
    unsigned __int64 GetLargestAvailable();
    unsigned __int64 GetFreeSize() const;
private:
    void destroyAll();
    void pushNode(Scaleform::AllocAddrNode *, unsigned __int64, unsigned __int64);
    void pullNode(Scaleform::AllocAddrNode *);
    Scaleform::AllocAddrNode * pullBest(unsigned __int64);
    void splitNode(Scaleform::AllocAddrNode *, unsigned __int64, unsigned __int64);
    unsigned __int64 mergeNodes(Scaleform::AllocAddrNode *, Scaleform::AllocAddrNode *, unsigned __int64, unsigned __int64);
    Scaleform::MemoryHeap * pNodeHeap;  // 0x0
    Scaleform::RadixTreeMulti<Scaleform::AllocAddrNode, Scaleform::AllocAddr::SizeAccessor> SizeTree;  // 0x8
    Scaleform::RadixTree<Scaleform::AllocAddrNode, Scaleform::AllocAddr::AddrAccessor> AddrTree;  // 0x10
};

}  // namespace Scaleform
