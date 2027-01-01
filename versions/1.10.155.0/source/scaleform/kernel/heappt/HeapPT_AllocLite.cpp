#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x142121460
// Scaleform::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::AddrAccessor>::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::AddrAccessor>   sf_radixtree.h:66
namespace f4m_142121470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_RadixTree_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142121470

// @f4 0x142121470
// Scaleform::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>   sf_radixtree.h:66
namespace f4m_142121480 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_RadixTree_ctor_2(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142121480

// @f4 0x142121480
// Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>::RadixTreeMulti<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>
namespace f4m_142121490 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_RadixTreeMulti_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142121490

// @f4 0x142121490
// Scaleform::HeapPT::AllocLite::AllocLite   heappt_alloclite.cpp:35
namespace f4m_1421214a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Alg {
unsigned char UpperBit(uint64_t value);
}
}

namespace Scaleform {
namespace HeapPT {

struct AllocLite
{
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    uint64_t field020;
    uint64_t field028;
};

AllocLite* HeapPT_AllocLite_ctor(AllocLite* object, uint64_t size)
{
    uint64_t upper = Scaleform::Alg::UpperBit(size);
    uint64_t power = 1ull << upper;
    object->field000 = upper;
    object->field008 = power;
    object->field010 = power - 1;
    object->field018 = 0;
    object->field020 = 0;
    object->field028 = 0;
    return object;
}

}
}
}   // namespace f4m_1421214a0

// @f4 0x1421214e0
// Scaleform::HeapPT::DualTNode::AlignmentIsOK   heappt_alloclite.h:80
namespace f4m_1421214f0 {
namespace Scaleform {
namespace HeapPT {

struct TreeSeg;

struct DualTNode
{
    DualTNode* pNext;               // 0x00
    DualTNode* pPrev;               // 0x08
    DualTNode* Parent;              // 0x10
    DualTNode* Child[2];            // 0x18
    DualTNode* AddrParent;          // 0x28
    DualTNode* AddrChild[2];        // 0x30
    TreeSeg* ParentSeg;             // 0x40
    unsigned __int64 Size;          // 0x48

    bool AlignmentIsOK(unsigned __int64 blocks, unsigned __int64 shift, unsigned __int64 alignMask) const;
};

// src: PC_PDB_2019 0x1421214f0
bool DualTNode::AlignmentIsOK(unsigned __int64 blocks, unsigned __int64 shift, unsigned __int64 alignMask) const
{
    unsigned __int64 size = blocks << shift;
    unsigned __int64 start = (unsigned __int64)this;
    unsigned __int64 aligned = (start + alignMask) & ~alignMask;
    unsigned __int64 gap = aligned - start;
    while (gap != 0 && gap < 0x80)
    {
        aligned += alignMask + 1;
        gap += alignMask + 1;
    }
    unsigned __int64 end = start + (Size << shift);
    return aligned + size <= end;
}

}
}
}   // namespace f4m_1421214f0

// @f4 0x142121540
// Scaleform::HeapPT::AllocLite::Alloc   heappt_alloclite.cpp:197
namespace f4m_142121550 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocLite.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142121550
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
template<class T, class Accessor> class RadixTreeMulti
{
};
}
namespace Scaleform {
namespace HeapPT {
struct TreeSeg
{
};
struct DualTNode : ListNode<DualTNode>
{
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg*   ParentSeg;
    static inline UByte* GetAlignedPtr(UByte* start, UPInt alignMask)
    {
        UPInt aligned = (UPInt(start) + alignMask) & ~alignMask;
        UPInt head = aligned - UPInt(start);
        while (head && head < 16*sizeof(void*))
        {
            aligned += alignMask+1;
            head    += alignMask+1;
        }
        return (UByte*)aligned;
    }
};
class AllocLite
{
    typedef DualTNode FreeNode;
public:
    struct SizeAccessor
    {
    };
public:
    void* Alloc(UPInt size, UPInt alignSize, TreeSeg** allocSeg);
private:
    FreeNode*   pullBest(UPInt blocks, UPInt alignMask);
    void        splitNode(FreeNode* node, UByte* start, UPInt size);
    UPInt           MinShift;
    UPInt           MinSize;
};
}}
namespace Scaleform { namespace HeapPT {
void* AllocLite::Alloc(UPInt size, UPInt alignSize, TreeSeg** allocSeg)
{
    if (size < MinSize)
        size = MinSize;
    if (alignSize < MinSize)
        alignSize = MinSize;
    size = (size + alignSize-1) & ~(alignSize-1);
    FreeNode* best = pullBest(size >> MinShift, alignSize-1);
    if (best)
    {
        UByte* aligned = DualTNode::GetAlignedPtr((UByte*)best, alignSize-1);
        *allocSeg = best->ParentSeg;
        splitNode(best, aligned, size);
        return aligned;
    }
    return 0;
}
}}
}   // namespace f4m_142121550

// @f4 0x142121620
// Scaleform::HeapPT::AllocLite::Extend   heappt_alloclite.cpp:344
namespace f4m_142121630 {
namespace Scaleform {

namespace HeapPT {

struct TreeSeg;

struct DualTNode
{
    DualTNode* pNext;               // 0x00
    DualTNode* pPrev;               // 0x08
    DualTNode* Parent;              // 0x10
    DualTNode* Child[2];            // 0x18
    DualTNode* AddrParent;          // 0x28
    DualTNode* AddrChild[2];        // 0x30
    TreeSeg* ParentSeg;             // 0x40
    unsigned __int64 Size;          // 0x48
};

struct TreeSeg
{
    TreeSeg* AddrParent;            // 0x00
    TreeSeg* AddrChild[2];          // 0x08
    void* Headers;                  // 0x18
    unsigned char* Buffer;          // 0x20
    unsigned __int64 Size;          // 0x28
    unsigned __int64 UseCount;      // 0x30
    unsigned long AlignShift;       // 0x38
    unsigned long HeadBytes;        // 0x3c
};

class AllocLite;

}

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindLeEq(unsigned __int64 value) const;
    void Remove(T* node);

    T* Root;
};

template <class T, class Accessor>
class RadixTreeMulti : public RadixTree<T, Accessor>
{
public:
    void Scaleform_RadixTreeMulti_Remove(T* node);       // removes node from its size list
};

namespace HeapPT {

class AllocLite
{
public:
    struct SizeAccessor {};
    struct AddrAccessor {};

    void Extend(TreeSeg* seg, unsigned __int64 incSize);
private:
    void pushNode(DualTNode* node, TreeSeg* seg, unsigned __int64 blocks);
public:

    unsigned __int64 MinShift;      // 0x00
    unsigned __int64 MinSize;       // 0x08
    unsigned __int64 MinMask;       // 0x10
    RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;   // 0x18
    RadixTree<DualTNode, AddrAccessor> AddrTree;        // 0x20
    unsigned __int64 FreeBlocks;    // 0x28
};

// src: PC_PDB_2019 0x142121630
void AllocLite::Extend(TreeSeg* seg, unsigned __int64 incSize)
{
    unsigned __int64 end = (unsigned __int64)seg->Buffer + seg->Size;
    DualTNode* node = (DualTNode*)AddrTree.FindLeEq(end - 1);
    if (node && node->ParentSeg == seg && ((node->Size << MinShift) + (unsigned __int64)node) == end)
    {
        FreeBlocks -= node->Size;
        SizeTree.Scaleform_RadixTreeMulti_Remove(node);
        AddrTree.Remove(node);
        pushNode(node, seg, (incSize >> MinShift) + node->Size);
    }
    else
    {
        pushNode((DualTNode*)end, seg, incSize >> MinShift);
    }
    seg->Size += incSize;
}

}
}
}   // namespace f4m_142121630

// @f4 0x1421216f0
// Scaleform::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::AddrAccessor>::FindGrEq   sf_radixtree.h:203
namespace f4m_142121700 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static const DualTNode* GetChild(const DualTNode* n, UPInt i) { return n->AddrChild[i]; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the smallest key >= key, or null.
        // src: PC_PDB_2019 0x142121700
        const T* FindGrEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* rst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* rt = Accessor::GetChild(node, 1);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (rt && rt != node)
                    {
                        rst = rt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = rst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }

        T* Root;
    };

    template const HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::AddrAccessor>::FindGrEq(UPInt key) const;
}
}   // namespace f4m_142121700

// @f4 0x1421217a0
// Scaleform::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>::FindGrEq   sf_radixtree.h:203
namespace f4m_1421217b0 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static const DualTNode* GetChild(const DualTNode* n, UPInt i) { return n->AddrChild[i]; }
            };

            // Orders the size tree by the free block size.
            struct SizeAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return n->Size; }
                static const DualTNode* GetChild(const DualTNode* n, UPInt i) { return n->Child[i]; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the smallest key >= key, or null.
        // src: PC_PDB_2019 0x1421217b0
        const T* FindGrEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* rst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* rt = Accessor::GetChild(node, 1);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (rt && rt != node)
                    {
                        rst = rt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = rst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }

        T* Root;
    };

    template const HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::SizeAccessor>::FindGrEq(UPInt key) const;
}
}   // namespace f4m_1421217b0

// @f4 0x142121850
// Scaleform::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::AddrAccessor>::FindLeEq   sf_radixtree.h:266
namespace f4m_142121860 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static const DualTNode* GetChild(const DualTNode* n, UPInt i) { return n->AddrChild[i]; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the largest key <= key, or null.
        // src: PC_PDB_2019 0x142121860
        const T* FindLeEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* lst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* lt = Accessor::GetChild(node, 0);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (lt && lt != node)
                    {
                        lst = lt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = lst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 1) != 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }

        T* Root;
    };

    template const HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::AddrAccessor>::FindLeEq(UPInt key) const;
}
}   // namespace f4m_142121860

// @f4 0x142121900
// Scaleform::HeapPT::AllocLite::Free   heappt_alloclite.cpp:225
namespace f4m_142121910 {
// src: PC_PDB_2019 0x142121910 (function name, class names, parameter names)
// src: PDB 1.10.155 (members, layouts, methods of the stand-in types)
namespace Scaleform
{
    namespace HeapPT
    {
        struct HdrPage;

        // src: PDB 1.10.155 (members and layout)
        struct TreeSeg
        {
            TreeSeg* AddrParent;
            TreeSeg* AddrChild[2];
            HdrPage* Headers;
            unsigned char* Buffer;
            unsigned __int64 Size;
            unsigned __int64 UseCount;
            unsigned long AlignShift;
            unsigned long HeadBytes;
        };

        struct DualTNode;
    }

    // src: PDB 1.10.155 (members)
    template <class Elem>
    struct ListNode
    {
        Elem* pPrev;
        Elem* pNext;
    };

    namespace HeapPT
    {
        // src: PDB 1.10.155 (base and members)
        struct DualTNode : public ListNode<DualTNode>
        {
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg* ParentSeg;
            unsigned __int64 Size;
        };
    }

    // src: PDB 1.10.155 (class template: the root, Remove, FindGrEq and FindLeEq)
    template <class Item, class Policy>
    class RadixTree
    {
    public:
        void Remove(Item* node);
        const Item* FindGrEq(unsigned __int64 key) const;
        const Item* FindLeEq(unsigned __int64 key) const;

        Item* Root;
    };

    // src: PDB 1.10.155 (class template: the tree and Remove)
    template <class Item, class Policy>
    class RadixTreeMulti
    {
    public:
        // src: PDB 1.10.155 RadixTreeMulti<DualTNode, SizeAccessor>::Remove (no name in the shared map)
        void Scaleform_RadixTreeMulti_Remove(Item* node);

        RadixTree<Item, Policy> Tree;
    };

    namespace HeapPT
    {
        // src: PDB 1.10.155 (class: the members, Free, pushNode and pullNode)
        class AllocLite
        {
        public:
            struct SizeAccessor
            {
            };

            struct AddrAccessor
            {
            };

            void Free(TreeSeg* seg, void* ptr, unsigned __int64 size, unsigned __int64 alignSize);

        private:
            void pushNode(DualTNode* node, TreeSeg* seg, unsigned __int64 blocks);
            void pullNode(DualTNode* node);

            unsigned __int64 MinShift;
            unsigned __int64 MinSize;
            unsigned __int64 MinMask;
            RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;
            RadixTree<DualTNode, AddrAccessor> AddrTree;
            unsigned __int64 FreeBlocks;
        };

        // src: PDB 1.10.155 (AllocLite::pullNode: the body, proven at its own address)
        // @f4-second-body 0x1421224b0
        inline void AllocLite::pullNode(DualTNode* node)
        {
            FreeBlocks -= node->Size;
            SizeTree.Scaleform_RadixTreeMulti_Remove(node);
            AddrTree.Remove(node);
        }

        void AllocLite::Free(TreeSeg* seg, void* ptr, unsigned __int64 size, unsigned __int64 alignSize)
        {
            if (size < MinSize)
                size = MinSize;

            if (alignSize < MinSize)
                alignSize = MinSize;

            size = (size + alignSize - 1) & ~(alignSize - 1);

            DualTNode* prev = (DualTNode*)AddrTree.FindLeEq((unsigned __int64)ptr);
            DualTNode* next = (DualTNode*)AddrTree.FindGrEq((unsigned __int64)ptr + size);

            if ((unsigned char*)prev == 0 || prev->ParentSeg != seg ||
                (unsigned char*)prev + (prev->Size << MinShift) != (unsigned char*)ptr)
            {
                prev = 0;
            }

            if ((unsigned char*)next == 0 || next->ParentSeg != seg ||
                (unsigned char*)next != (unsigned char*)ptr + size)
            {
                next = 0;
            }

            DualTNode* node = (DualTNode*)ptr;
            node->Size = size >> MinShift;
            node->ParentSeg = seg;

            unsigned __int64 mergeSize = node->Size;
            DualTNode* mergeNode = node;
            if (prev)
            {
                mergeNode = prev;
                mergeSize += prev->Size;
                pullNode(prev);
            }
            if (next)
            {
                mergeSize += next->Size;
                pullNode(next);
            }
            pushNode(mergeNode, seg, mergeSize);
        }
    }
}
}   // namespace f4m_142121910

// @f4 0x142121b30
// Scaleform::HeapPT::AllocLite::InitSegment   heappt_alloclite.cpp:167
namespace f4m_142121b40 {
namespace Scaleform
{
	namespace HeapPT
	{
		struct DualTNode;

		struct TreeSeg
		{
			uint8_t unk00[0x20];
			uint8_t* Buffer;  // 20
			size_t Size;      // 28
		};

		class AllocLite
		{
		public:
			void InitSegment(TreeSeg* seg);

		private:
			void pushNode(DualTNode* node, TreeSeg* seg, size_t blocks);

		public:
			size_t MinAlignShift;  // 00
		};

		// src: PC_PDB_2019 0x142121b40
		void AllocLite::InitSegment(TreeSeg* seg)
		{
			pushNode(reinterpret_cast<DualTNode*>(seg->Buffer), seg, seg->Size >> MinAlignShift);
		}
	}
}
}   // namespace f4m_142121b40

// @f4 0x142121b50
// Scaleform::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::AddrAccessor>::Insert   sf_radixtree.h:74
namespace f4m_142121b60 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->AddrChild[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->AddrParent = p; }
                static void ClearLinks(DualTNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
            };

            // Orders the size tree by the free block size.
            struct SizeAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return n->Size; }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->Child[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->Parent = p; }
                static void ClearLinks(DualTNode* n) { n->Parent = n->Child[0] = n->Child[1] = 0; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // Links node in; returns the node already holding its key (node is then left out), or null.
        // src: PC_PDB_2019 0x142121b60
        T* Insert(T* node)
        {
            Accessor::ClearLinks(node);
            if (Root == 0)
            {
                Root = node;
                Accessor::SetParent(node, (T*)&Root);
                return 0;
            }
            UPInt key = Accessor::GetKey(node);
            UPInt bits = key;
            T* head = Root;
            while (Accessor::GetKey(head) != key)
            {
                T** link = Accessor::GetChildPtr(head, bits >> (8 * sizeof(UPInt) - 1));
                bits <<= 1;
                T* child = *link;
                if (child == 0)
                {
                    *link = node;
                    Accessor::SetParent(node, head);
                    return 0;
                }
                head = child;
            }
            return head;
        }

        T* Root;
    };

    template HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::AddrAccessor>::Insert(HeapPT::DualTNode* node);
}
}   // namespace f4m_142121b60

// @f4 0x142121bb0
// Scaleform::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>::Insert   sf_radixtree.h:74
namespace f4m_142121bc0 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->AddrChild[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->AddrParent = p; }
                static void ClearLinks(DualTNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
            };

            // Orders the size tree by the free block size.
            struct SizeAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return n->Size; }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->Child[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->Parent = p; }
                static void ClearLinks(DualTNode* n) { n->Parent = n->Child[0] = n->Child[1] = 0; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // Links node in; returns the node already holding its key (node is then left out), or null.
        // src: PC_PDB_2019 0x142121bc0
        T* Insert(T* node)
        {
            Accessor::ClearLinks(node);
            if (Root == 0)
            {
                Root = node;
                Accessor::SetParent(node, (T*)&Root);
                return 0;
            }
            UPInt key = Accessor::GetKey(node);
            UPInt bits = key;
            T* head = Root;
            while (Accessor::GetKey(head) != key)
            {
                T** link = Accessor::GetChildPtr(head, bits >> (8 * sizeof(UPInt) - 1));
                bits <<= 1;
                T* child = *link;
                if (child == 0)
                {
                    *link = node;
                    Accessor::SetParent(node, head);
                    return 0;
                }
                head = child;
            }
            return head;
        }

        T* Root;
    };

    template HeapPT::DualTNode* RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::SizeAccessor>::Insert(HeapPT::DualTNode* node);
}
}   // namespace f4m_142121bc0

// @f4 0x142121c10
// Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>::Insert   sf_radixtree.h:334
namespace f4m_142121c20 {
// src: reasoned name unknown; kept as the placeholder (Scaleform::RadixTreeMulti<HeapPT::DualTNode, ...>::Insert).
// Inserts a free-block node into the radix tree keyed by block size; equal sizes share a ring list.

struct DualTNode142121c20
{
    DualTNode142121c20* pPrev;
    DualTNode142121c20* pNext;
    DualTNode142121c20* Parent;
    DualTNode142121c20* Child[2];
    uint8_t unk28[0x48 - 0x28];
    size_t Size;
};

struct RadixTree142121c20
{
    void Scaleform_RadixTreeMulti_Insert(DualTNode142121c20* node);

    DualTNode142121c20* Root;
};

void RadixTree142121c20::Scaleform_RadixTreeMulti_Insert(DualTNode142121c20* node)
{
    node->pNext = node->pPrev = node;
    node->Parent = node->Child[0] = node->Child[1] = 0;
    DualTNode142121c20* parent = Root;
    if (parent == 0)
    {
        Root = node;
        node->Parent = (DualTNode142121c20*)&Root;
        return;
    }
    size_t size = node->Size;
    size_t key = size;
    while (parent->Size != size)
    {
        DualTNode142121c20** link = &parent->Child[key >> 63];
        key <<= 1;
        DualTNode142121c20* child = *link;
        if (child == 0)
        {
            *link = node;
            node->Parent = parent;
            return;
        }
        parent = child;
    }
    node->pNext = parent->pNext;
    node->pPrev = parent;
    parent->pNext = node;
    node->pNext->pPrev = node;
}
}   // namespace f4m_142121c20

// @f4 0x142121c90
// Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>::PullBestGrEq   sf_radixtree.h:386
namespace f4m_142121ca0 {
// Scaleform_RadixTreeMulti_PullBestGrEq: RadixTreeMulti::PullBestGrEq — pull the best node at or above a key.
extern "C"
{
    struct DualTNode_142121ca0;
    DualTNode_142121ca0 const* Scaleform_RadixTree_FindGrEq(void const* tree, unsigned __int64 key);
    void Scaleform_RadixTreeMulti_Remove(void* tree, DualTNode_142121ca0* node);
}

struct DualTNode_142121ca0
{
    void* unk00;
    void* unk08;
};

struct PullResult_142121ca0
{
    DualTNode_142121ca0* m_node;
};

PullResult_142121ca0 Scaleform_RadixTreeMulti_PullBestGrEq(void* self, unsigned __int64 key)
{
    PullResult_142121ca0 result;
    DualTNode_142121ca0 const* found = Scaleform_RadixTree_FindGrEq(self, key);
    result.m_node = (DualTNode_142121ca0*)found;
    if (found != 0)
    {
        DualTNode_142121ca0* node = (DualTNode_142121ca0*)found->unk08;
        Scaleform_RadixTreeMulti_Remove(self, node);
        result.m_node = node;
    }
    return result;
}
}   // namespace f4m_142121ca0

// @f4 0x142121cd0
// Scaleform::HeapPT::AllocLite::ReallocInPlace   heappt_alloclite.cpp:287
namespace f4m_142121ce0 {
// src: PC_PDB_2019 0x142121ce0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (FindGrEq)
    template <class NodeType, class KeyAccess>
    class RadixTree
    {
    public:
        const NodeType* FindGrEq(unsigned __int64 key) const;

        NodeType* Root;
    };

    // src: PDB 1.10.155 (layout)
    template <class NodeType, class KeyAccess>
    class RadixTreeMulti
    {
    public:
        NodeType* Root;
    };

    namespace HeapPT
    {
        struct HdrPage;

        // src: PDB 1.10.155 (members)
        struct TreeSeg
        {
            TreeSeg* AddrParent;
            TreeSeg* AddrChild[2];
            HdrPage* Headers;
            unsigned char* Buffer;
            unsigned __int64 Size;
            unsigned __int64 UseCount;
            unsigned long AlignShift;
            unsigned long HeadBytes;
        };

        // src: PDB 1.10.155 (members; the list node base as an offset gap)
        struct DualTNode
        {
            uint8_t unknown000[0x10];
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg* ParentSeg;
            unsigned __int64 Size;
        };

        // src: PDB 1.10.155 (members, ReallocResult, SizeAccessor, AddrAccessor, Free, pullNode, splitNode, ReallocInPlace)
        class AllocLite
        {
        public:
            enum ReallocResult
            {
                ReallocSucceeded = 0,
                ReallocShrinkedAtTail = 1,
                ReallocFailed = 2,
                ReallocFailedAtTail = 3
            };

            struct SizeAccessor;
            struct AddrAccessor;

            void Free(TreeSeg* seg, void* ptr, unsigned __int64 size, unsigned __int64 alignSize);
            ReallocResult ReallocInPlace(TreeSeg* seg, void* ptr, unsigned __int64 oldSize, unsigned __int64 newSize,
                                         unsigned __int64 alignSize);

        private:
            void pullNode(DualTNode* node);
            void splitNode(DualTNode* node, unsigned char* start, unsigned __int64 size);

            unsigned __int64 MinShift;
            unsigned __int64 MinSize;
            unsigned __int64 MinMask;
            RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;
            RadixTree<DualTNode, AddrAccessor> AddrTree;
            unsigned __int64 FreeBlocks;
        };

        // grows the block into the free block right after it, or gives back its tail when it shrinks
        AllocLite::ReallocResult AllocLite::ReallocInPlace(TreeSeg* seg, void* ptr, unsigned __int64 oldSize,
                                                           unsigned __int64 newSize, unsigned __int64 alignSize)
        {
            if (alignSize < MinSize)
            {
                alignSize = MinSize;
            }
            oldSize = (oldSize + alignSize - 1) & ~(alignSize - 1);
            newSize = (newSize + alignSize - 1) & ~(alignSize - 1);

            if (newSize == oldSize)
            {
                return ReallocSucceeded;
            }

            unsigned char* block = static_cast<unsigned char*>(ptr);
            if (newSize > oldSize)
            {
                DualTNode* next = const_cast<DualTNode*>(AddrTree.FindGrEq(reinterpret_cast<unsigned __int64>(block) + oldSize));
                if (next && next->ParentSeg == seg && reinterpret_cast<unsigned char*>(next) == block + oldSize)
                {
                    unsigned __int64 nextBytes = next->Size << MinShift;
                    if (block + newSize <= reinterpret_cast<unsigned char*>(next) + nextBytes)
                    {
                        pullNode(next);
                        splitNode(next, reinterpret_cast<unsigned char*>(next), newSize - oldSize);
                        return ReallocSucceeded;
                    }
                    if (reinterpret_cast<unsigned char*>(next) + nextBytes == seg->Buffer + seg->Size)
                    {
                        return ReallocFailedAtTail;
                    }
                }
                if (block + oldSize == seg->Buffer + seg->Size)
                {
                    return ReallocFailedAtTail;
                }
                return ReallocFailed;
            }

            Free(seg, block + newSize, oldSize - newSize, alignSize);

            unsigned __int64 tailBytes = reinterpret_cast<DualTNode*>(block + newSize)->Size << MinShift;
            unsigned char* segEnd = seg->Buffer + seg->Size;
            return (block + newSize + tailBytes == segEnd) ? ReallocShrinkedAtTail : ReallocSucceeded;
        }
    }
}
}   // namespace f4m_142121ce0

// @f4 0x142121e20
// Scaleform::HeapPT::AllocLite::ReleaseSegment   heappt_alloclite.cpp:174
namespace f4m_142121e30 {
extern void Scaleform_RadixTree_Remove(uint64_t, uint64_t);
extern void Scaleform_RadixTreeMulti_Remove(uint64_t, uint64_t);

void HeapPT_AllocLite_ReleaseSegment(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument2 + 0x20);
  *(int64_t *)(argument1 + 0x28) = *(int64_t *)(argument1 + 0x28) - *(int64_t *)(value1 + 0x48);
  Scaleform_RadixTreeMulti_Remove((uint64_t)(argument1 + 0x18), (uint64_t)(value1));
  Scaleform_RadixTree_Remove((uint64_t)(argument1 + 0x20), (uint64_t)(value1));
  return;
}
}   // namespace f4m_142121e30

// @f4 0x142121ec0
// Scaleform::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::AddrAccessor>::Remove   sf_radixtree.h:157
namespace f4m_142121ed0 {
namespace Scaleform {
template <class T> struct ListNode { T* pPrev; T* pNext; };
namespace HeapPT {
struct DualTNode : ListNode<DualTNode> {
    DualTNode* Parent;       // 10
    DualTNode* Child[2];     // 18
    DualTNode* AddrParent;   // 28
    DualTNode* AddrChild[2]; // 30
    uintptr_t Size;          // 40
    uintptr_t unk48;
};
class AllocLite {
public:
    struct AddrAccessor {
        static DualTNode* GetChild(DualTNode* n, uintptr_t i) { return n->AddrChild[i]; }
        static DualTNode** GetChildPtr(DualTNode* n, uintptr_t i) { return &n->AddrChild[i]; }
        static DualTNode* GetParent(DualTNode* n) { return n->AddrParent; }
        static void SetParent(DualTNode* n, DualTNode* p) { n->AddrParent = p; }
        static void SetChild(DualTNode* n, uintptr_t i, DualTNode* c) { n->AddrChild[i] = c; }
        static void ClearLinks(DualTNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
    };
};
}
template <class T, class Accessor>
class RadixTree {
public:
    void Remove(T* node);
    T* Root;
};
}

using namespace Scaleform;
using namespace Scaleform::HeapPT;

// src: PC_PDB_2019 0x142121ed0
template <>
void RadixTree<DualTNode, AllocLite::AddrAccessor>::Remove(DualTNode* node) {
    typedef AllocLite::AddrAccessor A;
    DualTNode* r;
    DualTNode** rp;
    if (((r = *(rp = A::GetChildPtr(node, 1))) != 0) ||
        ((r = *(rp = A::GetChildPtr(node, 0))) != 0)) {
        DualTNode** cp;
        while ((*(cp = A::GetChildPtr(r, 1)) != 0) ||
               (*(cp = A::GetChildPtr(r, 0)) != 0)) {
            r = *(rp = cp);
        }
        *rp = 0;
    }
    DualTNode* xp = A::GetParent(node);
    if (xp != 0) {
        if (node == Root)
            Root = r;
        else
            A::SetChild(xp, A::GetChild(xp, 0) != node, r);
        if (r != 0) {
            DualTNode* c0;
            DualTNode* c1;
            A::SetParent(r, xp);
            if ((c0 = A::GetChild(node, 0)) != 0) {
                A::SetChild(r, 0, c0);
                A::SetParent(c0, r);
            }
            if ((c1 = A::GetChild(node, 1)) != 0) {
                A::SetChild(r, 1, c1);
                A::SetParent(c1, r);
            }
        }
    }
    A::ClearLinks(node);
}
}   // namespace f4m_142121ed0

// @f4 0x142121fe0
// Scaleform::RadixTree<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>::Remove   sf_radixtree.h:157
namespace f4m_142121ff0 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct TreeSeg;

        struct DualTNode
        {
            DualTNode* pPrev;
            DualTNode* pNext;
            DualTNode* Parent;
            DualTNode* Child[2];
            DualTNode* AddrParent;
            DualTNode* AddrChild[2];
            TreeSeg*   ParentSeg;
            UPInt      Size;
        };

        class AllocLite
        {
        public:
            // Orders the address tree by the node address itself.
            struct AddrAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return UPInt(n); }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->AddrChild[i]; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->AddrParent = p; }
                static void ClearLinks(DualTNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
            };

            // Orders the size tree by the free block size.
            struct SizeAccessor
            {
                static UPInt GetKey(const DualTNode* n) { return n->Size; }
                static DualTNode** GetChildPtr(DualTNode* n, UPInt i) { return &n->Child[i]; }
                static DualTNode* GetChild(DualTNode* n, UPInt i) { return n->Child[i]; }
                static DualTNode* GetParent(DualTNode* n) { return n->Parent; }
                static void SetParent(DualTNode* n, DualTNode* p) { n->Parent = p; }
                static void SetChild(DualTNode* n, UPInt i, DualTNode* c) { n->Child[i] = c; }
                static void ClearLinks(DualTNode* n) { n->Parent = n->Child[0] = n->Child[1] = 0; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // Unlinks node, moving a leaf of its subtree into its place.
        // src: PC_PDB_2019 0x142121ff0
        void Remove(T* node)
        {
            T** link = Accessor::GetChildPtr(node, 1);
            T* repl = *link;
            if (repl == 0)
            {
                link = Accessor::GetChildPtr(node, 0);
                repl = *link;
            }
            if (repl)
            {
                for (;;)
                {
                    T** next = Accessor::GetChildPtr(repl, 1);
                    T* child = *next;
                    if (child == 0)
                    {
                        next = Accessor::GetChildPtr(repl, 0);
                        child = *next;
                        if (child == 0)
                        {
                            break;
                        }
                    }
                    link = next;
                    repl = child;
                }
                *link = 0;
            }
            T* parent = Accessor::GetParent(node);
            if (parent)
            {
                if (node == Root)
                {
                    Root = repl;
                }
                else
                {
                    Accessor::SetChild(parent, Accessor::GetChild(parent, 0) != node, repl);
                }
                if (repl)
                {
                    Accessor::SetParent(repl, parent);
                    T* child = Accessor::GetChild(node, 0);
                    if (child)
                    {
                        Accessor::SetChild(repl, 0, child);
                        Accessor::SetParent(child, repl);
                    }
                    child = Accessor::GetChild(node, 1);
                    if (child)
                    {
                        Accessor::SetChild(repl, 1, child);
                        Accessor::SetParent(child, repl);
                    }
                }
            }
            Accessor::ClearLinks(node);
        }

        T* Root;
    };

    template void RadixTree<HeapPT::DualTNode, HeapPT::AllocLite::SizeAccessor>::Remove(HeapPT::DualTNode* node);
}
}   // namespace f4m_142121ff0

// @f4 0x1421220a0
// Scaleform::RadixTreeMulti<Scaleform::HeapPT::DualTNode,Scaleform::HeapPT::AllocLite::SizeAccessor>::Remove   sf_radixtree.h:353
namespace f4m_1421220b0 {
// src: PC_PDB_2019 0x1421220b0 (declaration types; members are read and written at byte offsets)

void Scaleform_RadixTree_Remove_2(uint8_t*, uint8_t*);

void Scaleform_RadixTreeMulti_Remove(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    t0 = *(uint64_t*)(a1);
    if ((t0 != (uint64_t)a1)) {
        t1 = *(uint64_t*)(a1 + 0x8);
        *(uint64_t*)((uint8_t*)(uint8_t*)t1) = t0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = t1;
        t2 = *(uint64_t*)(a1 + 0x10);
        if ((t2 != (uint64_t)0)) {
            if (((uint64_t)a1 == *(uint64_t*)(a0))) {
                *(uint64_t*)(a0) = t0;
                v0 = t1;
            } else {
                t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x18);
                *(uint64_t*)(((uint8_t*)(uint8_t*)t2 + (t3 != (uint64_t)a1) * 8) + 0x18) = t0;
                v0 = (uint64_t)(t3 != (uint64_t)a1);
            }
            *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = t2;
            t4 = *(uint64_t*)(a1 + 0x18);
            if ((t4 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x18) = t4;
                *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x10) = t0;
                v1 = t4;
            } else {
                v1 = (uint64_t)0;
            }
            t5 = *(uint64_t*)(a1 + 0x20);
            if ((t5 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20) = t5;
                *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x10) = t0;
                v2 = t5;
            } else {
                v2 = (uint64_t)0;
            }
            v3 = v2;
        } else {
            v3 = t1;
        }
        *(uint64_t*)(a1 + 0x20) = (uint64_t)0;
        *(uint64_t*)(a1 + 0x18) = (uint64_t)0;
        *(uint64_t*)(a1 + 0x10) = (uint64_t)0;
        return;
    } else {
        Scaleform_RadixTree_Remove_2(a0, a1);
        return;
    }
}
}   // namespace f4m_1421220b0

// @f4 0x142122110
// Scaleform::HeapPT::AllocLite::AddrAccessor::SetChild   heappt_alloclite.h:121
namespace f4m_142122120 {
struct SlotOwner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned long long slots[1];
};

void AllocLite_AddrAccessor_SetChild(SlotOwner* owner, unsigned long long index, unsigned long long value)
{
    owner->slots[index] = value;
}
}   // namespace f4m_142122120

// @f4 0x142122120
// Scaleform::HeapPT::AllocLite::SizeAccessor::SetChild   heappt_alloclite.h:105
namespace f4m_142122130 {
namespace Scaleform { namespace HeapPT {
struct DualTNode { unsigned __int64 prefix[3]; DualTNode* children[2]; };
class AllocLite { public: class SizeAccessor { public: static void SetChild(DualTNode* n, unsigned __int64 i, DualTNode* c); }; };
// src: PC_PDB_2019 0x142122130
void AllocLite::SizeAccessor::SetChild(DualTNode* n, unsigned __int64 i, DualTNode* c) { n->children[i] = c; }
} }
}   // namespace f4m_142122130

// @f4 0x142122130
// Scaleform::HeapPT::AllocLite::AddrAccessor::SetParent   heappt_alloclite.h:120
namespace f4m_142122140 {
struct Obj_142122140
{
    char pad[40];
    __int64 f;
};

void AllocLite_AddrAccessor_SetParent(Obj_142122140* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_142122140

// @f4 0x142122140
// Scaleform::HeapPT::AllocLite::SizeAccessor::SetParent   heappt_alloclite.h:104
namespace f4m_142122150 {
// src: PC_PDB_2019 0x142122150
struct DualTNode
{
    void* pPrev;
    void* pNext;
    DualTNode* Parent;
};

void AllocLite_SizeAccessor_SetParent(DualTNode* n, DualTNode* p)
{
    n->Parent = p;
}
}   // namespace f4m_142122150

// @f4 0x142122150
// Scaleform::HeapPT::AllocLite::TrimAt   heappt_alloclite.cpp:365
namespace f4m_142122160 {
namespace Scaleform {

namespace HeapPT {

struct TreeSeg;

struct DualTNode
{
    DualTNode* pNext;               // 0x00
    DualTNode* pPrev;               // 0x08
    DualTNode* Parent;              // 0x10
    DualTNode* Child[2];            // 0x18
    DualTNode* AddrParent;          // 0x28
    DualTNode* AddrChild[2];        // 0x30
    TreeSeg* ParentSeg;             // 0x40
    unsigned __int64 Size;          // 0x48
};

struct TreeSeg
{
    TreeSeg* AddrParent;            // 0x00
    TreeSeg* AddrChild[2];          // 0x08
    void* Headers;                  // 0x18
    unsigned char* Buffer;          // 0x20
    unsigned __int64 Size;          // 0x28
    unsigned __int64 UseCount;      // 0x30
    unsigned long AlignShift;       // 0x38
    unsigned long HeadBytes;        // 0x3c
};

class AllocLite;

}

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindLeEq(unsigned __int64 value) const;

    T* Root;
};

namespace HeapPT {

class AllocLite
{
public:
    struct SizeAccessor {};
    struct AddrAccessor {};

    bool TrimAt(TreeSeg* seg, unsigned char* ptrAt);
private:
    void pullNode(DualTNode* node);
    void pushNode(DualTNode* node, TreeSeg* seg, unsigned __int64 blocks);
public:

    unsigned __int64 MinShift;      // 0x00
    unsigned __int64 MinSize;       // 0x08
    unsigned __int64 MinMask;       // 0x10
    void* SizeTree;                 // 0x18
    RadixTree<DualTNode, AddrAccessor> AddrTree;        // 0x20
    unsigned __int64 FreeBlocks;    // 0x28
};

// src: PC_PDB_2019 0x142122160
bool AllocLite::TrimAt(TreeSeg* seg, unsigned char* ptrAt)
{
    DualTNode* node = (DualTNode*)AddrTree.FindLeEq((unsigned __int64)ptrAt);
    if (node && node->ParentSeg == seg && ptrAt >= (unsigned char*)node
        && ptrAt < (unsigned char*)node + (node->Size << MinShift))
    {
        pullNode(node);
        unsigned __int64 trimSize = (node->Size << MinShift) - (unsigned __int64)ptrAt + (unsigned __int64)node;
        if ((unsigned char*)node < ptrAt)
        {
            pushNode(node, seg, (ptrAt - (unsigned char*)node) >> MinShift);
            DualTNode* tail = (DualTNode*)ptrAt;
            tail->ParentSeg = seg;
            tail->Size = trimSize >> MinShift;
        }
        seg->Size -= trimSize;
        return true;
    }
    return false;
}

}
}
}   // namespace f4m_142122160

// @f4 0x142122220
// Scaleform::HeapPT::AllocLite::VisitMem   heappt_alloclite.cpp:413
namespace f4m_142122230 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Heap
    {
        class MemVisitor
        {
        public:
            enum Category
            {
                Segment_Free = 0
            };

            virtual ~MemVisitor();
        };

        struct HeapSegment : public ListNode<HeapSegment>
        {
            UPInt  SelfSize;
            UPInt  Alignment;
            UPInt  UseCount;
            void*  pHeap;
            UPInt  DataSize;
            void*  pData;
        };
    }

    namespace HeapPT
    {
        struct DualTNode;
        struct AllocAddr;

        template<class T, class Accessor>
        struct RadixTreeMulti
        {
            T* Root;
        };

        template<class T, class Accessor>
        struct RadixTree
        {
            T* Root;
        };

        struct TreeSizeAccessor;
        struct TreeAddrAccessor;

        class AllocLite
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor, Heap::MemVisitor::Category cat) const;

        private:
            void visitTree(const DualTNode* root, Heap::HeapSegment* seg, Heap::MemVisitor* visitor, Heap::MemVisitor::Category cat) const;

            UPInt                                       MinShift;
            UPInt                                       MinSize;
            UPInt                                       MinMask;
            RadixTreeMulti<DualTNode, TreeSizeAccessor> SizeTree;
            RadixTree<DualTNode, TreeAddrAccessor>      AddrTree;
            UPInt                                       FreeBlocks;
        };

        // Reports the free blocks as one pseudo segment.
        // src: PC_PDB_2019 0x142122230
        void AllocLite::VisitMem(Heap::MemVisitor* visitor, Heap::MemVisitor::Category cat) const
        {
            Heap::HeapSegment seg;
            seg.SelfSize  = 0;
            seg.Alignment = 16;
            seg.UseCount  = 0;
            seg.pHeap     = 0;
            seg.DataSize  = 0;
            seg.pData     = 0;
            visitTree(SizeTree.Root, &seg, visitor, cat);
        }
    }
}
}   // namespace f4m_142122230

// @f4 0x142122260
// Scaleform::HeapPT::AllocLite::VisitUnused   heappt_alloclite.cpp:461
namespace f4m_142122270 {
// src: PC_PDB_2019 0x142122270
//
// Scaleform::HeapPT::AllocLite::VisitUnused: the allocator hands its size tree's
// root node to the walk that reports the unused blocks to the visitor.

namespace Scaleform
{
namespace Heap
{
class SegVisitor;
}

namespace HeapPT
{
struct DualTNode;

class AllocLite
{
public:
	void VisitUnused(Heap::SegVisitor* visitor, unsigned int cat) const;

private:
	void visitUnusedInTree(const DualTNode* proot, Heap::SegVisitor* pvisitor, unsigned int cat) const;

	unsigned __int64 MinShift;    // +0
	unsigned __int64 MinSize;     // +8
	unsigned __int64 MinMask;     // +0x10
	DualTNode* SizeTree;          // +0x18: root of the size tree
	DualTNode* AddrTree;          // +0x20: root of the address tree
	unsigned __int64 FreeBlocks;  // +0x28
};

void AllocLite::VisitUnused(Heap::SegVisitor* visitor, unsigned int cat) const
{
	visitUnusedInTree(SizeTree, visitor, cat);
}
}
}
}   // namespace f4m_142122270

// @f4 0x142122270
// Scaleform::HeapPT::AllocLite::pullBest   heappt_alloclite.cpp:86
namespace f4m_142122280 {
namespace Scaleform {

typedef size_t UPInt;

// A node of an intrusive circular list.
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

// A binary radix tree keyed by the accessor's key.
template <class T, class Accessor>
class RadixTree {
public:
    void Remove(T* node);
    const T* FindGrEq(UPInt key) const;

    T* Root;
};

// A radix tree whose nodes each head a circular list of nodes with the same key.
template <class T, class Accessor>
class RadixTreeMulti {
public:
    // Takes the node out of its list; when it is the one linked into the tree, its list neighbour takes its place.
    void Remove(T* node)
    {
        T* head = node->pPrev;
        if (head != node) {
            T* next = node->pNext;
            next->pPrev = head;
            head->pNext = next;
            T* parent = Accessor::GetParent(node);
            if (parent) {
                if (node == Tree.Root) {
                    Tree.Root = head;
                } else {
                    Accessor::SetChild(parent, Accessor::GetChild(parent, 0) != node, head);
                }
                Accessor::SetParent(head, parent);
                T* child;
                if ((child = Accessor::GetChild(node, 0)) != 0) {
                    Accessor::SetChild(head, 0, child);
                    Accessor::SetParent(child, head);
                }
                if ((child = Accessor::GetChild(node, 1)) != 0) {
                    Accessor::SetChild(head, 1, child);
                    Accessor::SetParent(child, head);
                }
            }
            Accessor::ClearLinks(node);
        } else {
            Tree.Remove(node);
        }
    }

    // The same removal, compiled out of line.
    void Scaleform_RadixTreeMulti_Remove(T* node);

    const T* FindBestGrEq(UPInt key) const { return Tree.FindGrEq(key); }

    // Finds the smallest node whose key is at least the given one and removes a node of its list.
    T* PullBestGrEq(UPInt key)
    {
        T* best = const_cast<T*>(Tree.FindGrEq(key));
        if (best) {
            best = best->pNext;
            Scaleform_RadixTreeMulti_Remove(best);
        }
        return best;
    }

    RadixTree<T, Accessor> Tree;
};

namespace HeapPT {

struct TreeSeg;

// A free block, linked into the size tree and the address tree at once.
struct DualTNode : ListNode<DualTNode> {
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg* ParentSeg;
    UPInt Size;
};

enum { Heap_MinSize = 0x80 };

class AllocLite {
public:
    struct SizeAccessor {
        static UPInt GetKey(const DualTNode* node) { return node->Size; }
        static DualTNode* GetParent(DualTNode* node) { return node->Parent; }
        static DualTNode* GetChild(DualTNode* node, UPInt index) { return node->Child[index]; }
        static void SetParent(DualTNode* node, DualTNode* parent) { node->Parent = parent; }
        static void SetChild(DualTNode* node, UPInt index, DualTNode* child) { node->Child[index] = child; }
        static void ClearLinks(DualTNode* node) { node->Parent = node->Child[0] = node->Child[1] = 0; }
    };

    struct AddrAccessor {
        static UPInt GetKey(const DualTNode* node) { return reinterpret_cast<UPInt>(node); }
    };

private:
    // Whether the block can hold the request once its start is rounded up to the alignment, leaving either
    // no gap in front or one large enough to stay a free block.
    static bool alignmentIsOK(const DualTNode* node, UPInt size, UPInt shift, UPInt alignMask)
    {
        UPInt aligned = (reinterpret_cast<UPInt>(node) + alignMask) & ~alignMask;
        UPInt headBytes = aligned - reinterpret_cast<UPInt>(node);
        while (headBytes && headBytes < Heap_MinSize) {
            aligned += alignMask + 1;
            headBytes += alignMask + 1;
        }
        return aligned + size <= reinterpret_cast<UPInt>(node) + (node->Size << shift);
    }

    DualTNode* pullBest(UPInt blocks)
    {
        DualTNode* best = SizeTree.PullBestGrEq(blocks);
        if (best) {
            AddrTree.Remove(best);
            FreeBlocks -= best->Size;
        }
        return best;
    }

    DualTNode* pullBest(UPInt blocks, UPInt alignMask);

    UPInt MinShift;
    UPInt MinSize;
    UPInt MinMask;
    RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;
    RadixTree<DualTNode, AddrAccessor> AddrTree;
    UPInt FreeBlocks;
};

// Takes the smallest free block that fits the request at the given alignment out of both trees.
// src: PC_PDB_2019 0x142122280
DualTNode* AllocLite::pullBest(UPInt blocks, UPInt alignMask)
{
    if (alignMask <= MinMask) {
        return pullBest(blocks);
    }

    DualTNode* node = const_cast<DualTNode*>(SizeTree.FindBestGrEq(blocks));
    DualTNode* head = node;
    if (node) {
        UPInt shift = MinShift;
        UPInt size = blocks << shift;
        do {
            do {
                if (alignmentIsOK(node, size, shift, alignMask)) {
                    SizeTree.Remove(node);
                    AddrTree.Remove(node);
                    FreeBlocks -= node->Size;
                    return node;
                }
                node = node->pNext;
            } while (node != head);
            node = const_cast<DualTNode*>(SizeTree.FindBestGrEq(node->Size + 1));
            head = node;
        } while (node);
    }
    return node;
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace f4m_142122280

// @f4 0x142122440
// Scaleform::HeapPT::AllocLite::pullBest   heappt_alloclite.cpp:72
namespace f4m_142122450 {
namespace Scaleform {

namespace HeapPT {

struct TreeSeg;

template <class T>
struct ListNode_;

struct DualTNode
{
    DualTNode* pNext;               // 0x00
    DualTNode* pPrev;               // 0x08
    DualTNode* Parent;              // 0x10
    DualTNode* Child[2];            // 0x18
    DualTNode* AddrParent;          // 0x28
    DualTNode* AddrChild[2];        // 0x30
    TreeSeg* ParentSeg;             // 0x40
    unsigned __int64 Size;          // 0x48
};

class AllocLite;

}

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindGrEq(unsigned __int64 value) const;
    void Remove(T* node);

    T* Root;
};

template <class T, class Accessor>
class RadixTreeMulti : public RadixTree<T, Accessor>
{
public:
    void Scaleform_RadixTreeMulti_Remove(T* node);       // removes node from its size list
};

namespace HeapPT {

class AllocLite
{
public:
    struct SizeAccessor {};
    struct AddrAccessor {};

    DualTNode* pullBest(unsigned __int64 blocks);

    unsigned __int64 MinShift;      // 0x00
    unsigned __int64 MinSize;       // 0x08
    unsigned __int64 MinMask;       // 0x10
    RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;   // 0x18
    RadixTree<DualTNode, AddrAccessor> AddrTree;        // 0x20
    unsigned __int64 FreeBlocks;    // 0x28
};

// src: PC_PDB_2019 0x142122450
DualTNode* AllocLite::pullBest(unsigned __int64 blocks)
{
    DualTNode* node = (DualTNode*)SizeTree.FindGrEq(blocks);
    if (node)
    {
        node = node->pPrev;
        SizeTree.Scaleform_RadixTreeMulti_Remove(node);
        if (node)
        {
            AddrTree.Remove(node);
            FreeBlocks -= node->Size;
        }
    }
    return node;
}

}
}
}   // namespace f4m_142122450

// @f4 0x1421224a0
// Scaleform::HeapPT::AllocLite::pullNode   heappt_alloclite.cpp:63
namespace f4m_1421224b0 {
void Scaleform_RadixTreeMulti_Remove(void* self);
void Scaleform_RadixTree_Remove(void* self, void* arg);

struct Source_1421224b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct Target_1421224b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void HeapPT_AllocLite_pullNode(Target_1421224b0* self, Source_1421224b0* source)
{
    uint64_t delta = source->unk48;
    self->unk28 -= delta;
    Scaleform_RadixTreeMulti_Remove(&self->unk18);
    Scaleform_RadixTree_Remove(&self->unk20, source);
}
}   // namespace f4m_1421224b0

// @f4 0x1421224e0
// Scaleform::HeapPT::AllocLite::pushNode   heappt_alloclite.cpp:52
namespace f4m_1421224f0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocLite.cpp, AllocLite::pushNode
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RadixTree.h, RadixTree::Insert and RadixTreeMulti::Insert
// src: PC_PDB_2019 0x1421224f0
namespace Scaleform {

typedef unsigned __int64 UPInt;

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};

namespace HeapPT {

struct TreeSeg;
struct DualTNode;
extern "C" void Scaleform_RadixTreeMulti_Insert(void* tree, DualTNode* node);

struct DualTNode : ListNode<DualTNode>
{
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg*   ParentSeg;
    UPInt      Size;
};

template<class T, class Accessor> class RadixTree
{
    enum { KeyBits  = 8*sizeof(UPInt) };

public:
    RadixTree() : Root(0) {}

    // Insert node. Returns NULL on success, or the pointer to the
    // node if the node with the same key already exists in the tree.
    T* Insert(T* node)
    {
        T** root = &Root;

        Accessor::ClearLinks(node);

        if (Root == 0)
        {
            *root = node;
            Accessor::SetParent(node, (T*)root);
        }
        else
        {
            UPInt key  = Accessor::GetKey(node);
            UPInt bits = key;
            T*    head = *root;
            for (;;)
            {
                if (Accessor::GetKey(head) == key)
                {
                    return head;
                }
                T** link = Accessor::GetChildPtr(head, (bits >> (KeyBits-1)) & 1);
                bits <<= 1;

                if (*link != 0)
                {
                    head = *link;
                }
                else
                {
                    *link = node;
                    Accessor::SetParent(node, head);
                    break;
                }
            }
        }
        return 0;
    }

private:
    T*  Root;
};

template<class T, class Accessor> class RadixTreeMulti
{
public:
    void Insert(T* node)
    {
        node->pPrev = node;
        node->pNext = node;
        T* head = Tree.Insert(node);
        if (head)
        {
            node->pNext = head->pNext;
            node->pPrev = head;
            head->pNext = node;
            node->pNext->pPrev = node;
        }
    }

private:
    RadixTree<T, Accessor> Tree;
};

class AllocLite
{
    typedef DualTNode FreeNode;
    struct SizeAccessor
    {
        static       UPInt      GetKey     (const FreeNode* n)          { return  n->Size;     }
        static       FreeNode*  GetChild   (      FreeNode* n, UPInt i) { return  n->Child[i]; }
        static const FreeNode*  GetChild   (const FreeNode* n, UPInt i) { return  n->Child[i]; }
        static       FreeNode** GetChildPtr(      FreeNode* n, UPInt i) { return &n->Child[i]; }
        static       FreeNode*  GetParent  (      FreeNode* n)          { return n->Parent; }
        static const FreeNode*  GetParent  (const FreeNode* n)          { return n->Parent; }
        static void SetParent (FreeNode* n, FreeNode* p)                { n->Parent   = p; }
        static void SetChild  (FreeNode* n, UPInt i, FreeNode* c)       { n->Child[i] = c; }
        static void ClearLinks(FreeNode* n) { n->Parent = n->Child[0] = n->Child[1] = 0; }
    };
    struct AddrAccessor
    {
        static       UPInt      GetKey     (const FreeNode* n)          { return  UPInt(n); }
        static       FreeNode*  GetChild   (      FreeNode* n, UPInt i) { return  n->AddrChild[i]; }
        static const FreeNode*  GetChild   (const FreeNode* n, UPInt i) { return  n->AddrChild[i]; }
        static       FreeNode** GetChildPtr(      FreeNode* n, UPInt i) { return &n->AddrChild[i]; }
        static       FreeNode*  GetParent  (      FreeNode* n)          { return n->AddrParent; }
        static const FreeNode*  GetParent  (const FreeNode* n)          { return n->AddrParent; }
        static void SetParent (FreeNode* n, FreeNode* p)                { n->AddrParent   = p; }
        static void SetChild  (FreeNode* n, UPInt i, FreeNode* c)       { n->AddrChild[i] = c; }
        static void ClearLinks(FreeNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
    };
    typedef RadixTreeMulti<FreeNode, SizeAccessor>   SizeTreeType;
    typedef RadixTree     <FreeNode, AddrAccessor>   AddrTreeType;

public:
    void pushNode(FreeNode* node, TreeSeg* seg, UPInt blocks);

private:
    UPInt           MinShift;
    UPInt           MinSize;
    UPInt           MinMask;
    SizeTreeType    SizeTree;
    AddrTreeType    AddrTree;
    UPInt           FreeBlocks;
};

void AllocLite::pushNode(FreeNode* node, TreeSeg* seg, UPInt blocks)
{
    node->Size = blocks;
    node->ParentSeg = seg;
    Scaleform_RadixTreeMulti_Insert(&SizeTree, node);
    AddrTree.Insert(node);
    FreeBlocks += blocks;
}

}}
}   // namespace f4m_1421224f0

// @f4 0x142122570
// Scaleform::HeapPT::AllocLite::splitNode   heappt_alloclite.cpp:149
namespace f4m_142122580 {
struct Context_142122580
{
    uint64_t shift;                      
};

struct Info_142122580
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
};

void HeapPT_AllocLite_pushNode(Context_142122580* context, void* location, uint64_t data, uint64_t count);

void HeapPT_AllocLite_splitNode(Context_142122580* context, Info_142122580* info, uintptr_t start, uintptr_t length)
{
    uint64_t capacity = info->unk48;
    uint64_t data = info->unk40;
    uint64_t shift = context->shift;
    uintptr_t infoAddress = reinterpret_cast<uintptr_t>(info);

    uintptr_t offset = start - infoAddress;
    uintptr_t tail = (capacity << shift) - start - length + infoAddress;

    if (offset != 0)
    {
        HeapPT_AllocLite_pushNode(context, info, data, offset >> shift);
    }

    if (tail != 0)
    {
        HeapPT_AllocLite_pushNode(context, reinterpret_cast<void*>(start + length), data, tail >> context->shift);
    }
}
}   // namespace f4m_142122580

// @f4 0x142122600
// Scaleform::HeapPT::AllocLite::visitTree   heappt_alloclite.cpp:393
namespace f4m_142122610 {
// src: PC_PDB_2019 0x142122610
//
// Scaleform::HeapPT::AllocLite::visitTree: walks the size tree recursively and
// reports every block of the circular sibling list through the memory visitor.

class TreeSeg;
class HeapSegment;
class MemVisitor;

struct ListNodeBase {
    void* m_pPrev;
    void* m_pNext;
};

struct DualTNode : ListNodeBase {
    DualTNode* Parent;         // 0x10
    DualTNode* Child[2];       // 0x18
    DualTNode* AddrParent;     // 0x28
    DualTNode* AddrChild[2];   // 0x30
    TreeSeg* ParentSeg;        // 0x40
    unsigned long long Size;   // 0x48
};

class TreeSeg {
public:
    char m_pad[0x20];
    unsigned long long m_data;  // 0x20
    unsigned long long m_used;  // 0x28
};

class MemVisitor {
public:
    enum Category {
        CATEGORY_DEFAULT = 0
    };

    virtual void unused();
    virtual void visit(HeapSegment* pSegment, DualTNode const* pNode, unsigned long long size, Category cat);
};

class HeapSegment {
public:
    char m_pad0[0x10];              // 0x00
    unsigned long long SelfSize;    // 0x10
    unsigned long SegType;          // 0x18
    unsigned long Alignment;        // 0x1c
    unsigned long long UseCount;    // 0x20
    void* pHeap;                    // 0x28
    unsigned long long DataSize;    // 0x30
    unsigned char* pData;           // 0x38
};

class AllocLite {
public:
    unsigned long long MinShift;  // 0x00
};

void HeapPT_AllocLite_visitTree(AllocLite const* self, DualTNode const* root, HeapSegment* seg, MemVisitor* visitor, MemVisitor::Category cat)
{
    if (!root)
        return;

    do {
        HeapPT_AllocLite_visitTree(self, root->Child[0], seg, visitor, cat);

        DualTNode const* pNode = root;
        do {
            seg->DataSize = pNode->ParentSeg->m_used;
            seg->pData = (unsigned char*)pNode->ParentSeg->m_data;
            visitor->visit(seg, pNode, pNode->Size << self->MinShift, cat);
            pNode = (DualTNode const*)pNode->m_pNext;
        } while (pNode != root);

        root = root->Child[1];
    } while (root);
}
}   // namespace f4m_142122610

// @f4 0x1421226c0
// Scaleform::HeapPT::AllocLite::visitUnusedInTree   heappt_alloclite.cpp:443
namespace f4m_1421226d0 {
// src: PC_PDB_2019 0x1421226d0
namespace Scaleform {

typedef unsigned __int64 UPInt;

enum { Heap_PageShift = 12, Heap_PageSize = 1 << Heap_PageShift, Heap_PageMask = Heap_PageSize - 1 };

namespace Heap {
class HeapSegment;
class SegVisitor
{
public:
    virtual ~SegVisitor() {}
    virtual void Visit(unsigned cat, HeapSegment* heap, UPInt addr, UPInt size) = 0;
};
}

template<class T> struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace HeapPT {

class TreeSeg;

struct DualTNode : public ListNode<DualTNode>
{
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg* ParentSeg;
    UPInt Size;
};

class AllocLite
{
    void visitUnusedInTree(const DualTNode* root, Heap::SegVisitor* visitor, unsigned cat) const;

    UPInt MinShift;
    UPInt MinSize;
    UPInt MinMask;
};

void AllocLite::visitUnusedInTree(const DualTNode* root, Heap::SegVisitor* visitor, unsigned cat) const
{
    if (root)
    {
        visitUnusedInTree(root->Child[0], visitor, cat);
        const DualTNode* node = root;
        do
        {
            UPInt start = (UPInt(node) + Heap_PageMask) & ~UPInt(Heap_PageMask);
            UPInt end   = (UPInt(node) + (node->Size << MinShift)) & ~UPInt(Heap_PageMask);
            if (start + Heap_PageSize <= end)
                visitor->Visit(cat, 0, start, end - start);
            node = node->pNext;
        }
        while (node != root);
        visitUnusedInTree(root->Child[1], visitor, cat);
    }
}

}
}
}   // namespace f4m_1421226d0

// @f4 0x142122790
// Scaleform::HeapPT::AllocLite::visitUnusedNode   heappt_alloclite.cpp:430
namespace f4m_1421227a0 {
struct ShiftArg_1421227a0 {
    uint64_t shiftCount;                 
};

struct RangeSource_1421227a0 {
    uint8_t unk00[0x48];                 
    uint64_t elementCount;               
};

struct RangeTarget_1421227a0 {
    virtual void unk00() = 0;
    virtual void unk08(uint32_t first, uint32_t second, void* begin, uint64_t length) = 0;
};

void HeapPT_AllocLite_visitUnusedNode(ShiftArg_1421227a0* shiftArg, RangeSource_1421227a0* source, RangeTarget_1421227a0* target, uint32_t first)
{
    uint64_t shift = shiftArg->shiftCount;
    uint64_t base = (uint64_t)source;
    uint64_t byteCount = source->elementCount << shift;
    uint64_t begin = (base + 0xfff) & ~0xfffULL;
    uint64_t end = (base + byteCount) & ~0xfffULL;
    if (begin + 0x1000 > end)
        return;
    target->unk08(first, 0, (void*)begin, end - begin);
}
}   // namespace f4m_1421227a0
