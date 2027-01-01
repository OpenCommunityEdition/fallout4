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
        static UPInt GetKey(const AllocAddrNode *node) { return node->Size; }
        static AllocAddrNode *GetChild(AllocAddrNode *node, UPInt i) { return node->SizeChild[i]; }
        static const AllocAddrNode *GetChild(const AllocAddrNode *node, UPInt i) { return node->SizeChild[i]; }
        static AllocAddrNode **GetChildPtr(AllocAddrNode *node, UPInt i) { return &node->SizeChild[i]; }

        static AllocAddrNode *GetParent(AllocAddrNode *node) { return node->SizeParent; }
        static const AllocAddrNode *GetParent(const AllocAddrNode *node) { return node->SizeParent; }

        static void SetParent(AllocAddrNode *node, AllocAddrNode *parent) { node->SizeParent = parent; }
        static void SetChild(AllocAddrNode *node, UPInt i, AllocAddrNode *child) { node->SizeChild[i] = child; }
        static void ClearLinks(AllocAddrNode *node) { node->SizeParent = node->SizeChild[0] = node->SizeChild[1] = 0; }
    };
    struct AddrAccessor {
        static UPInt GetKey(const AllocAddrNode *node) { return node->Addr; }
        static AllocAddrNode *GetChild(AllocAddrNode *node, UPInt i) { return node->AddrChild[i]; }
        static const AllocAddrNode *GetChild(const AllocAddrNode *node, UPInt i) { return node->AddrChild[i]; }
        static AllocAddrNode **GetChildPtr(AllocAddrNode *node, UPInt i) { return &node->AddrChild[i]; }

        static AllocAddrNode *GetParent(AllocAddrNode *node) { return node->AddrParent; }
        static const AllocAddrNode *GetParent(const AllocAddrNode *node) { return node->AddrParent; }

        static void SetParent(AllocAddrNode *node, AllocAddrNode *parent) { node->AddrParent = parent; }
        static void SetChild(AllocAddrNode *node, UPInt i, AllocAddrNode *child) { node->AddrChild[i] = child; }
        static void ClearLinks(AllocAddrNode *node) { node->AddrParent = node->AddrChild[0] = node->AddrChild[1] = 0; }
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
