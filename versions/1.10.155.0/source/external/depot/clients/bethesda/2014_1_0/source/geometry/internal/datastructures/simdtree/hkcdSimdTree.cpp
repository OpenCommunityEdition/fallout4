#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141837e20
// hkMath::pow   hkmathfuncs.h:100
namespace f4m_141837e30 {
void powf_f();

void hkMath_pow(void)
{
    powf_f();
    return;
}
}   // namespace f4m_141837e30

// @f4 0x141837e30
// hkcdSimdTree::hkcdSimdTree   hkcdsimdtree.cpp:904
namespace f4m_141837e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142dbdf48[];
void hkcdSimdTree_clear(Object*, int);

void* hkcdSimdTree_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dbdf48;
    if (apArg2 != 0)
    {
        if (apArg1->m10 < 2)
        {
            hkcdSimdTree_clear(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace f4m_141837e40

// @f4 0x141838580
// hkcdSimdTree::buildFromAabbs   hkcdsimdtree.cpp:923
namespace f4m_141838590 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142dcbb78[];
void hkcdSimdTreeUtils_Build_build(void*, void*, void*);

void hkcdSimdTree_buildFromAabbs(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = DAT_142dcbb78;
    hkcdSimdTreeUtils_Build_build(apArg2, apArg1, &tmp);
}
}   // namespace f4m_141838590

// @f4 0x1418385c0
// hkcdSimdTree::buildFromAabbs   hkcdsimdtree.cpp:935
namespace f4m_1418385d0 {
// hkcdSimdTree::buildFromAabbs, Havok SimdTree builder entry point.
// src: PC_PDB_2019 0x1418385d0

__declspec(align(16)) struct hkVector4f
{
    float x, y, z, w;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkAabb16
{
    unsigned short m_min[6];
    unsigned short m_key;
    unsigned short m_max[6];
    unsigned short m_key1;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdSimdTree
{

    struct Node;
    struct BuildContext;

    void buildFromAabbs(BuildContext& buildContext, const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride);
};

class hkcdSimdTreeUtils
{
public:
    struct Build
    {
        struct IRefit
        {
            virtual void refitBranch(const hkVector4f* leaves, int numLeaves, unsigned int* keys, hkcdSimdTree::Node& node, int level, int numLevels) const = 0;
            virtual void refitNode(const hkVector4f* leaves, int numLeaves, const hkcdSimdTree::Node* nodes, unsigned int* keys, hkcdSimdTree::Node& out) const = 0;
        };

        struct GetLeafAabbFromAabbs16
        {
            hkIntSpaceUtil m_intSpace;
            const hkAabb16* m_aabbs;
            int m_stride;

            GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride)
                : m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
        };

        template<class T>
        struct RefitT : IRefit
        {
            T m_getLeaf;

            RefitT(const T& getLeaf) : m_getLeaf(getLeaf) {}

            virtual void refitBranch(const hkVector4f*, int, unsigned int*, hkcdSimdTree::Node&, int, int) const;
            virtual void refitNode(const hkVector4f*, int, const hkcdSimdTree::Node*, unsigned int*, hkcdSimdTree::Node&) const;
        };

        static void build(hkcdSimdTree::BuildContext& buildContext, hkcdSimdTree& tree, const IRefit* refit);
    };
};

void hkcdSimdTree::buildFromAabbs(BuildContext& buildContext, const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride)
{
    hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16 getLeafAabb(intSpace, aabbs, stride);
    hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> refit(getLeafAabb);
    hkcdSimdTreeUtils::Build::build(buildContext, *this, &refit);
}
}   // namespace f4m_1418385d0

// @f4 0x141838660
// hkcdSimdTree::buildFromSpheres   hkcdsimdtree.cpp:947
namespace f4m_141838670 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142dcbbb8[];
void hkcdSimdTreeUtils_Build_build(void*, void*, void*);

void hkcdSimdTree_buildFromSpheres(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = DAT_142dcbbb8;
    hkcdSimdTreeUtils_Build_build(apArg2, apArg1, &tmp);
}
}   // namespace f4m_141838670

// @f4 0x1418386a0
// hkcdSimdTree::buildCustom   hkcdsimdtree.cpp:959
namespace f4m_1418386b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142dcbbd8[];
void hkcdSimdTreeUtils_Build_build(void*, void*, void*);

void hkcdSimdTree_buildCustom(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = DAT_142dcbbd8;
    hkcdSimdTreeUtils_Build_build(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1418386b0

// @f4 0x1418386e0
// hkcdSimdTree::countLeaves   hkcdsimdtree.cpp:1068
namespace f4m_1418386f0 {
struct hkcdSimdTreeNode
{
    char pad[0x60];
    uint32_t m_data[4];             // 0x60
};

template <class T>
struct hkArray
{
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkcdSimdTree : public hkBaseObject
{
public:
    int countLeaves(int nodeIndex, bool recurse) const;

    hkArray<hkcdSimdTreeNode> m_nodes;     // 0x08
};

// src: PC_PDB_2019 0x1418386f0
int hkcdSimdTree::countLeaves(int nodeIndex, bool recurse) const
{
    const hkcdSimdTreeNode& node = m_nodes[nodeIndex];
    int count = 0;
    for (int i = 0; i < 4; i++)
    {
        uint32_t child = node.m_data[i];
        if (child & 1)
        {
            count++;
        }
        else if (child && recurse)
        {
            count += countLeaves(child >> 1, true);
        }
    }
    return count;
}
}   // namespace f4m_1418386f0

// @f4 0x141838760
// hkcdSimdTree::countLeaves   hkcdsimdtree.cpp:1087
namespace f4m_141838770 {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator;
class hkContainerHeapAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkArrayUtil
{
    hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* begin() { return m_data; }
    void clear() { m_size = 0; }

    void _setSize(int n)
    {
        int cap = getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(T));
        }
    }

    void setSize(int n, const T& fill)
    {
        _setSize(n);
        int old = m_size;
        int diff = n - old;
        T* p = m_data + old;
        for (int i = 0; i < diff; ++i)
            p[i] = fill;
        m_size = n;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct hkcdSimdTreeNodes { char pad[0x70]; };

int hkcdSimdTreeUtils_countLeavesRecurse(const hkcdSimdTreeNodes* nodes, int nodeIndex, int* counters);   // hkcdSimdTreeUtils::countLeavesRecurse

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkcdSimdTree : public hkBaseObject
{
public:
    void countLeaves(hkArray<int>& counters) const;

    hkArray<hkcdSimdTreeNodes> m_nodes;     // 0x08
};

// src: PC_PDB_2019 0x141838770
void hkcdSimdTree::countLeaves(hkArray<int>& counters) const
{
    counters.clear();
    int numNodes = m_nodes.m_size;
    counters.setSize(numNodes, 0);
    int* data = counters.begin();
    *data = hkcdSimdTreeUtils_countLeavesRecurse(m_nodes.m_data, 1, data);
}
}   // namespace f4m_141838770

// @f4 0x141838ab0
// hkcdDynamicSimdTree::clear   hkcdsimdtree.cpp:1140
namespace f4m_141838ac0 {
struct HashSlot_141837080;
struct HashTable_141837080;

struct State_141838ac0 {
    uint32_t* data;  
    int32_t count;           
    int32_t flags;           
};

struct Owner_141838ac0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint32_t unk20;          
    uint32_t unk24;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    uint64_t unk40;          
    uint64_t unk48;          
    uint64_t unk50;          
    uint64_t unk58;          
    uint64_t unk60;          
    uint64_t unk68;          
    uint64_t unk70;          
    uint64_t unk78;          
    uint64_t unk80;          
    uint64_t unk88;          
    uint64_t unk90;          
    uint64_t unk98;          
    uint64_t unka0;          
    uint64_t unka8;          
    uint64_t unkb0;          
    uint64_t unkb8;          
    uint64_t unkc0;          
    uint64_t unkc8;          
    uint64_t unkd0;          
    uint64_t unkd8;          
    uint64_t unke0;          
    uint64_t unke8;          
    uint64_t unkf0;          
    uint64_t unkf8;          
    uint64_t unk100;         
    uint64_t unk108;         
    uint64_t unk110;         
    uint64_t unk118;         
    uint64_t unk120;         
    uint64_t unk128;         
    uint32_t unk130;         
    uint32_t unk134;         
    uint64_t unk138;         
    uint64_t unk140;         
    uint64_t unk148;         
    uint64_t unk150;         
    uint64_t unk158;         
    uint64_t unk160;         
    uint64_t unk168;         
    uint64_t unk170;         
    uint64_t unk178;         
    uint64_t unk180;         
    uint64_t unk188;         
    uint64_t unk190;         
    uint64_t unk198;         
    uint64_t unk1a0;         
    uint64_t unk1a8;         
    uint64_t unk1b0;         
    uint64_t unk1b8;         
    uint64_t unk1c0;         
    uint64_t unk1c8;         
    uint64_t unk1d0;         
    uint64_t unk1d8;         
    uint64_t unk1e0;         
    uint64_t unk1e8;         
    uint64_t unk1f0;         
    uint64_t unk1f8;         
    uint64_t unk200;         
    uint64_t unk208;         
    uint64_t unk210;         
    uint64_t unk218;         
    uint64_t unk220;         
    uint64_t unk228;         
    uint64_t unk230;         
    State_141838ac0* state;  
    uint64_t unk240;         
    uint32_t* array;         
    int32_t arrayCount;      
    uint32_t unk254;         
    uint64_t unk258;         
    uint64_t unk260;         
    uint64_t unk268;         
    uint64_t unk270;         
    uint64_t unk278;         
    uint32_t unk280;         
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkcdSimdTree_clear(Owner_141838ac0* owner);
void hkArrayUtil_reserve(HashSlot_141837080*,void*,HashTable_141837080*,int,int);

void hkcdDynamicSimdTree_clear(Owner_141838ac0* owner, bool flag)
{
    hkcdSimdTree_clear(owner);

    owner->unk130 = 0;
    State_141838ac0* state = (State_141838ac0 *)(&owner->state);
    state->count = 0;

    int32_t flags = (&state->flags)[0] & 0x3fffffff;
    if (flags < 2) {
        int32_t doubled = flags * 2;
        int32_t count = 2;
        if (doubled > count)
            count = doubled;
        uint32_t local;
        hkArrayUtil_reserve((HashSlot_141837080*)&local, reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc), (HashTable_141837080*)state, count, 4);
    }

    (&state->count)[0] = 2;
    uint32_t* buffer = state->data;
    *buffer = 0;
    buffer = state->data;
    buffer[1] = 0;

    if (!flag) {
        owner->arrayCount = 0;
        owner->unk20 = 0;
    }

    for (int32_t i = 0; i < owner->arrayCount; i++)
        owner->array[i] = 0;

    owner->unk280 = 0;
}
}   // namespace f4m_141838ac0

// @f4 0x141838b90
// hkcdDynamicSimdTree::reserveLeaves   hkcdsimdtree.cpp:1163
namespace f4m_141838ba0 {
struct Elem70_838ba0 {
    char pad[0x70];
};

struct Obj_141838ba0 {
    char pad[8];
    hkArray<Elem70_838ba0> m_arr8;
    char pad2[0x238 - 0x18];
    hkArray<int> m_arr238;
    hkArray<int> m_arr248;

    void hkcdDynamicSimdTree_reserveLeaves(int n, bool resizeFlag);
};

void Obj_141838ba0::hkcdDynamicSimdTree_reserveLeaves(int n, bool resizeFlag) {
    m_arr8.reserve(n + 2);
    m_arr238.reserve(m_arr8.getCapacity());
    int oldSize = m_arr248.getSize();
    if (resizeFlag) {
        m_arr248.setSize(n);
    } else {
        m_arr248.reserve(n);
    }
    for (int i = oldSize; i < m_arr248.getSize(); ++i) {
        m_arr248[i] = 0;
    }
}
}   // namespace f4m_141838ba0

// @f4 0x141838cf0
// hkcdDynamicSimdTree::allocateLeaf   hkcdsimdtree.cpp:1179
namespace f4m_141838d00 {
// src: PC_PDB_2019 0x141838d00

template <int N>
struct hkIntInplaceArray : hkArray<int, hkContainerHeapAllocator> {
    int storage[N];
};

struct hkcdDynamicSimdTree {
    char pad[0x18];
    hkIntInplaceArray<64> m_freeLeaves;
    hkIntInplaceArray<64> m_freeNodes;
    hkArray<int, hkContainerHeapAllocator> m_nodesParents;
    hkArray<int, hkContainerHeapAllocator> m_leavesLocations;

    int allocateLeaf();
};

int hkcdDynamicSimdTree::allocateLeaf()
{
    int index;
    if (m_freeLeaves.getSize()) {
        index = m_freeLeaves.back();
        m_freeLeaves.popBack();
    } else {
        index = m_leavesLocations.getSize();
        m_leavesLocations.expandOne();
    }
    m_leavesLocations[index] = 0;
    return index;
}
}   // namespace f4m_141838d00

// @f4 0x141838d80
// hkcdDynamicSimdTree::releaseLeaf   hkcdsimdtree.cpp:1197
namespace f4m_141838d90 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    static void construct(T* p, int n, const T& e)
    {
        for (int i = 0; i < n; ++i)
            p[i] = e;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        construct(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];
};

class hkcdSimdTree {
public:
    void* m_nodes[2];
    int m_root;
    int m_pad;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
public:
    // Where a node or leaf sits in the tree: zero means nowhere.
    struct Location {
        void clear() { m_data = 0; }
        unsigned int m_data;
    };

    void releaseLeaf(int leaf);

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;             // 18
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;              // 128
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;                 // 238
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;              // 248
    char m_allocationLock[0x28];                                                // 258
    int m_numAllocations;                                                       // 280
};

// src: PC_PDB_2019 0x141838d90
void hkcdDynamicSimdTree::releaseLeaf(int leaf)
{
    m_leavesLocations[leaf].clear();
    m_freeLeaves.pushBack(leaf);
}
}   // namespace f4m_141838d90

// @f4 0x14183abc0
// hkcdDynamicSimdTree::releaseThreadContexts   hkcdsimdtree.cpp:1558
namespace f4m_14183abd0 {
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T> struct hkArrayBase {
    void _append(hkMemoryAllocator& alloc, const T* src, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int N> struct hkInplaceArray : public hkArrayBase<T> {
    T m_storage[N];
};

struct hkcdSimdTree { char pad[0x18]; };

struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    struct ThreadContext : public hkInplaceArray<int, 64> {};
    void releaseThreadContexts(ThreadContext* contexts, int numContexts);
    char pad0[0x128 - 0x18];
    hkInplaceArray<int, 64> m_freeNodes;
};

// src: PC_PDB_2019 0x14183abd0
void hkcdDynamicSimdTree::releaseThreadContexts(ThreadContext* contexts, int numContexts)
{
    for (int i = 0; i < numContexts; i++)
    {
        m_freeNodes._append(hkContainerHeapAllocator_s_alloc, contexts[i].m_data, contexts[i].m_size);
        contexts[i].m_size = 0;
    }
}
}   // namespace f4m_14183abd0

// @f4 0x14183ae20
// hkcdSimdTreeUtils::countLeavesRecurse   hkcdsimdtree.cpp:195
namespace f4m_14183ae30 {
struct Object_14183ae30
{
    uint32_t flags;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
};

struct Table_14183ae30
{
    uint8_t unk00[0x60];
    Object_14183ae30 entries[1];
};

int hkcdSimdTreeUtils_countLeavesRecurse(Table_14183ae30* table, int index, int* out);

int hkcdSimdTreeUtils_countLeavesRecurse(Table_14183ae30* table, int index, int* out)
{
    int total = 0;
    Object_14183ae30* entry = &table->entries[index];
    for (int i = 0; i < 4; ++i)
    {
        uint32_t flags = entry->flags;
        if (flags != 0)
        {
            if ((flags & 1) != 0)
            {
                ++total;
            }
            else
            {
                total += hkcdSimdTreeUtils_countLeavesRecurse(table, (int)(flags >> 1), out);
            }
        }
        entry = (Object_14183ae30*)((uint32_t*)entry + 1);
    }
    out[index] = total;
    return total;
}
}   // namespace f4m_14183ae30

// @f4 0x14183aea0
// hkcdSimdTreeUtils::getMaxDepth   hkcdsimdtree.cpp:216
namespace f4m_14183aeb0 {
namespace hkcdSimdTree {
struct Node {
    unsigned char data[112];
};
}

struct hkcdSimdTreeUtils {
    static int getMaxDepth(hkcdSimdTree::Node const* nodes, int nodeIndex, int depth);
};

int hkcdSimdTreeUtils::getMaxDepth(hkcdSimdTree::Node const* nodes, int nodeIndex, int depth)
{
    hkcdSimdTree::Node const* node = nodes + nodeIndex;
    int32_t maxDepth = depth;
    for (int i = 0; i < 4; ++i) {
        uint32_t child = *(uint32_t const*)((uint8_t const*)node + 0x60 + i * 4);
        if (child == 0)
            continue;
        if (0U != (1U & child))
            continue;
        int childDepth = getMaxDepth(nodes, (int)(child >> 1), depth + 1);
        maxDepth = maxDepth > childDepth ? maxDepth : childDepth;
    }
    return maxDepth;
}
}   // namespace f4m_14183aeb0

// @f4 0x14183af30
// hkcdSimdTreeUtils::Build::IRefit::_getAabb<1,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >   hkcdsimdtree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183af40 {
// src: PC_PDB_2019 0x14183af40
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<1,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace f4m_14183af40
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183b2d0
// hkcdSimdTreeUtils::Build::IRefit::_getAabb<1,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >   hkcdsimdtree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183b2e0 {
// src: PC_PDB_2019 0x14183b2e0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<1,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace f4m_14183b2e0
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183bb50
// hkcdSimdTreeUtils::Build::IRefit::_getAabb<2,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >   hkcdsimdtree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183bb60 {
// src: PC_PDB_2019 0x14183bb60
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<2,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace f4m_14183bb60
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183bef0
// hkcdSimdTreeUtils::Build::IRefit::_getAabb<2,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >   hkcdsimdtree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183bf00 {
// src: PC_PDB_2019 0x14183bf00
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<2,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace f4m_14183bf00
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183c770
// hkcdSimdTreeUtils::Build::IRefit::_getAabb<3,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >   hkcdsimdtree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183c780 {
// src: PC_PDB_2019 0x14183c780
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<3,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace f4m_14183c780
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183cb10
// hkcdSimdTreeUtils::Build::IRefit::_getAabb<3,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >   hkcdsimdtree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183cb20 {
// src: PC_PDB_2019 0x14183cb20
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<3,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace f4m_14183cb20
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183d390
// hkcdSimdTreeUtils::Build::IRefit::_getAabb<0,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >   hkcdsimdtree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183d3a0 {
// src: PC_PDB_2019 0x14183d3a0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<0,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace f4m_14183d3a0
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183d730
// hkcdSimdTreeUtils::Build::IRefit::_getAabb<0,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >   hkcdsimdtree.cpp:352
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183d740 {
// src: PC_PDB_2019 0x14183d740
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<0,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace f4m_14183d740
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183dfb0
// hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >   hkcdsimdtree.cpp:388
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183dfc0 {
// src: PC_PDB_2019 0x14183dfc0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    __forceinline void setFromAabbs(const hkAabb& aabb0, const hkAabb& aabb1, const hkAabb& aabb2, const hkAabb& aabb3)
    {
        hkVector4f lx = aabb0.m_min;
        hkVector4f ly = aabb1.m_min;
        hkVector4f lz = aabb2.m_min;
        hkVector4f lw = aabb3.m_min;
        hkVector4UtilImpl<float>::transpose(lx, ly, lz, lw);
        m_lx = lx;
        m_ly = ly;
        m_lz = lz;

        hkVector4f hx = aabb0.m_max;
        hkVector4f hy = aabb1.m_max;
        hkVector4f hz = aabb2.m_max;
        hkVector4f hw = aabb3.m_max;
        hkVector4UtilImpl<float>::transpose(hx, hy, hz, hw);
        m_hx = hx;
        m_hy = hy;
        m_hz = hz;
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f& s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace f4m_14183dfc0
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183e840
// hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> >   hkcdsimdtree.cpp:388
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183e850 {
// src: PC_PDB_2019 0x14183e850
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    __forceinline void setFromAabbs(const hkAabb& aabb0, const hkAabb& aabb1, const hkAabb& aabb2, const hkAabb& aabb3)
    {
        hkVector4f lx = aabb0.m_min;
        hkVector4f ly = aabb1.m_min;
        hkVector4f lz = aabb2.m_min;
        hkVector4f lw = aabb3.m_min;
        hkVector4UtilImpl<float>::transpose(lx, ly, lz, lw);
        m_lx = lx;
        m_ly = ly;
        m_lz = lz;

        hkVector4f hx = aabb0.m_max;
        hkVector4f hy = aabb1.m_max;
        hkVector4f hz = aabb2.m_max;
        hkVector4f hw = aabb3.m_max;
        hkVector4UtilImpl<float>::transpose(hx, hy, hz, hw);
        m_hx = hx;
        m_hy = hy;
        m_hz = hz;
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f& s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> &, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace f4m_14183e850
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183f710
// hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> >   hkcdsimdtree.cpp:388
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183f720 {
// src: PC_PDB_2019 0x14183f720
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();
    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const = 0;
    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const = 0;

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        __forceinline GetClusterAabb(const TGetLeafAabb& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
            : m_getLeafAabb(getLeafAabb)
            , m_points(points)
            , m_log2ClusterSize(log2ClusterSize)
            , m_clusterSizeMask(static_cast<hkUint32>((1 << log2ClusterSize) - 1))
        {
        }

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

template <typename TGetLeafAabb>
struct RefitT : public IRefit {
    const TGetLeafAabb m_getLeafAabb;

    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const
    {
        if (log2ClusterSize != 0) {
            const GetClusterAabb<TGetLeafAabb> getClusterAabb(m_getLeafAabb, points, log2ClusterSize);
            _refitNode(getClusterAabb, nodes, node);
        } else {
            _refitNode(m_getLeafAabb, nodes, node);
        }
    }

    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const;
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> &, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace f4m_14183f720
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183fe70
// hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>   hkcdsimdtree.cpp:388
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14183fe80 {
// src: PC_PDB_2019 0x14183fe80
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector zero;
        zero.setZero();
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();
    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const = 0;
    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const = 0;

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        __forceinline GetClusterAabb(const TGetLeafAabb& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
            : m_getLeafAabb(getLeafAabb)
            , m_points(points)
            , m_log2ClusterSize(log2ClusterSize)
            , m_clusterSizeMask(static_cast<hkUint32>((1 << log2ClusterSize) - 1))
        {
        }

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

template <typename TGetLeafAabb>
struct RefitT : public IRefit {
    const TGetLeafAabb m_getLeafAabb;

    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const
    {
        if (log2ClusterSize != 0) {
            const GetClusterAabb<TGetLeafAabb> getClusterAabb(m_getLeafAabb, points, log2ClusterSize);
            _refitNode(getClusterAabb, nodes, node);
        } else {
            _refitNode(m_getLeafAabb, nodes, node);
        }
    }

    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const;
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>(const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16&, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace f4m_14183fe80
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141840480
// hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>   hkcdsimdtree.cpp:388
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141840490 {
// src: PC_PDB_2019 0x141840490
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    __forceinline void setFromAabbs(const hkAabb& aabb0, const hkAabb& aabb1, const hkAabb& aabb2, const hkAabb& aabb3)
    {
        hkVector4f lx = aabb0.m_min;
        hkVector4f ly = aabb1.m_min;
        hkVector4f lz = aabb2.m_min;
        hkVector4f lw = aabb3.m_min;
        hkVector4UtilImpl<float>::transpose(lx, ly, lz, lw);
        m_lx = lx;
        m_ly = ly;
        m_lz = lz;

        hkVector4f hx = aabb0.m_max;
        hkVector4f hy = aabb1.m_max;
        hkVector4f hz = aabb2.m_max;
        hkVector4f hw = aabb3.m_max;
        hkVector4UtilImpl<float>::transpose(hx, hy, hz, hw);
        m_hx = hx;
        m_hy = hy;
        m_hz = hz;
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f& s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>(const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs&, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace f4m_141840490
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141840fe0
// hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres>   hkcdsimdtree.cpp:388
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141840ff0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkcdFourAabb
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    // Reasoned name for reducing the four stored boxes to their enclosing box.
    void getAabb(hkAabb &bounds) const {
        bounds.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        bounds.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    }
};

struct hkcdSimdTree {
    struct Node : hkcdFourAabb {
        unsigned int m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {
// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres
struct GetLeafAabbFromSpheres {
    const hkVector4f *m_spheres;

    // The functor interface is reconstructed from the leaf branch.
    void operator()(unsigned int index, hkAabb *bounds) const {
        const hkVector4f &sphere = m_spheres[index];
        bounds->m_max.setBroadcast<3>(sphere);
        bounds->m_min.setSub(sphere, bounds->m_max);
        bounds->m_max.add(sphere);
    }
};

// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::IRefit
struct IRefit {
    virtual ~IRefit();

  protected:
    // The generic signature is also mapped for the GetClusterAabb instantiations.
    template <int I, class GetLeafAabb>
    static void _getAabb(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                         hkcdSimdTree::Node *__restrict node, hkAabb *__restrict bounds) {
        unsigned int data = node->m_data[I];
        if (data) {
            if (data & 1)
                getLeafAabb(data >> 1, bounds);
            else {
                const hkcdSimdTree::Node *child = nodes + (data >> 1);
                child->getAabb(*bounds);
            }
        } else {
            bounds->setEmpty();
        }
    }

    template <class GetLeafAabb>
    static void _refitNode(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                           hkcdSimdTree::Node *__restrict node);

    template <class GetLeafAabb>
    static void _refitBranch(const GetLeafAabb &getLeafAabb, hkcdSimdTree::Node *__restrict nodes,
                             int firstNode, int numNodes);
};

// src: PC_PDB_2019 0x141840ff0
template <>
void IRefit::_refitBranch<GetLeafAabbFromSpheres>(const GetLeafAabbFromSpheres &getLeafAabb,
                                                  hkcdSimdTree::Node *__restrict nodes,
                                                  int firstNode, int numNodes) {
    if (numNodes) {
        hkcdSimdTree::Node *stopNode = nodes + firstNode;
        hkcdSimdTree::Node *currentNode = nodes + firstNode + numNodes - 1;
        do {
            hkcdSimdTree::Node *node = currentNode;

            hkAabb aabb0, aabb1, aabb2, aabb3;
            _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
            _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
            _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
            _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

            {
                // Shared SDK four-vector transpose, retaining all four output lanes.
                __m128 tmp3, tmp2, tmp1, tmp0;
                tmp0 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0x44);
                tmp2 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0xee);
                tmp1 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0x44);
                tmp3 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0xee);
                aabb0.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
                aabb1.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
                aabb2.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
                aabb3.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
            }
            {
                // Shared SDK four-vector transpose, retaining all four output lanes.
                __m128 tmp3, tmp2, tmp1, tmp0;
                tmp0 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0x44);
                tmp2 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0xee);
                tmp1 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0x44);
                tmp3 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0xee);
                aabb0.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
                aabb1.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
                aabb2.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
                aabb3.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
            }
            node->m_lx = aabb0.m_min;
            node->m_hx = aabb0.m_max;
            node->m_ly = aabb1.m_min;
            node->m_hy = aabb1.m_max;
            node->m_lz = aabb2.m_min;
            node->m_hz = aabb2.m_max;

            --currentNode;
        } while (currentNode >= stopNode);
    }
}
} // namespace Build
} // namespace hkcdSimdTreeUtils

static_assert(sizeof(hkAabb) == 32, "shared box layout");
static_assert(sizeof(hkcdFourAabb) == 96, "four-box layout");
static_assert(sizeof(hkcdSimdTree::Node) == 112, "tree node layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::IRefit) == 8, "refit interface layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres) == 8,
              "sphere functor layout");
}   // namespace f4m_141840ff0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141841580
// hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >   hkcdsimdtree.cpp:370
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141841590 {
// src: PC_PDB_2019 0x141841590
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace f4m_141841590
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141841d90
// hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> >   hkcdsimdtree.cpp:370
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141841da0 {
// src: PC_PDB_2019 0x141841da0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace f4m_141841da0
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141842b50
// hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> >   hkcdsimdtree.cpp:370
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141842b60 {
// src: PC_PDB_2019 0x141842b60
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace f4m_141842b60
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141843800
// hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>   hkcdsimdtree.cpp:370
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141843810 {
// src: PC_PDB_2019 0x141843810
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>(const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs&, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace f4m_141843810
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141844280
// hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres>   hkcdsimdtree.cpp:370
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141844290 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkcdFourAabb
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    // Reasoned name for reducing the four stored boxes to their enclosing box.
    void getAabb(hkAabb &bounds) const {
        bounds.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        bounds.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    }
};

struct hkcdSimdTree {
    struct Node : hkcdFourAabb {
        unsigned int m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {
// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres
struct GetLeafAabbFromSpheres {
    const hkVector4f *m_spheres;

    // The functor interface is reconstructed from the leaf branch.
    void operator()(unsigned int index, hkAabb *bounds) const {
        const hkVector4f &sphere = m_spheres[index];
        bounds->m_max.setBroadcast<3>(sphere);
        bounds->m_min.setSub(sphere, bounds->m_max);
        bounds->m_max.add(sphere);
    }
};

// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::IRefit
struct IRefit {
    virtual ~IRefit();

  protected:
    // The generic signature is also mapped for the GetClusterAabb instantiations.
    template <int I, class GetLeafAabb>
    static void _getAabb(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                         hkcdSimdTree::Node *__restrict node, hkAabb *__restrict bounds) {
        unsigned int data = node->m_data[I];
        if (data) {
            if (data & 1)
                getLeafAabb(data >> 1, bounds);
            else {
                const hkcdSimdTree::Node *child = nodes + (data >> 1);
                child->getAabb(*bounds);
            }
        } else {
            bounds->setEmpty();
        }
    }

    template <class GetLeafAabb>
    static void _refitNode(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                           hkcdSimdTree::Node *__restrict node);
};

// src: PC_PDB_2019 0x141844290
template <>
void IRefit::_refitNode<GetLeafAabbFromSpheres>(const GetLeafAabbFromSpheres &getLeafAabb,
                                                const hkcdSimdTree::Node *nodes,
                                                hkcdSimdTree::Node *__restrict node) {
    hkAabb aabb0, aabb1, aabb2, aabb3;
    _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
    _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
    _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
    _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

    {
        // Shared SDK four-vector transpose, retaining all four output lanes.
        __m128 tmp3, tmp2, tmp1, tmp0;
        tmp0 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0x44);
        tmp2 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0xee);
        tmp1 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0x44);
        tmp3 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0xee);
        aabb0.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
        aabb1.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
        aabb2.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
        aabb3.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
    }
    {
        // Shared SDK four-vector transpose, retaining all four output lanes.
        __m128 tmp3, tmp2, tmp1, tmp0;
        tmp0 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0x44);
        tmp2 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0xee);
        tmp1 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0x44);
        tmp3 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0xee);
        aabb0.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
        aabb1.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
        aabb2.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
        aabb3.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
    }
    node->m_lx = aabb0.m_min;
    node->m_hx = aabb0.m_max;
    node->m_ly = aabb1.m_min;
    node->m_hy = aabb1.m_max;
    node->m_lz = aabb2.m_min;
    node->m_hz = aabb2.m_max;
}
} // namespace Build
} // namespace hkcdSimdTreeUtils

static_assert(sizeof(hkAabb) == 32, "shared box layout");
static_assert(sizeof(hkcdFourAabb) == 96, "four-box layout");
static_assert(sizeof(hkcdSimdTree::Node) == 112, "tree node layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::IRefit) == 8, "refit interface layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres) == 8,
              "sphere functor layout");
}   // namespace f4m_141844290
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141844c30
// hkArray<bool,hkContainerHeapAllocator>::~hkArray<bool,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141844c40 {
// src: PC_PDB_2019 0x141844c40

extern char hkContainerHeapAllocator_s_alloc[];

class HeapAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class BoolArray {
public:
    bool* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_dtor(BoolArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(bool)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141844c40

// @f4 0x141844ca0
// hkInplaceArray<int,64,hkContainerHeapAllocator>::~hkInplaceArray<int,64,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141844cb0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141844cb0

// @f4 0x141844d40
// hkcdSimdTree::IParallelBuild::IRunnable::operator delete   hkcdsimdtree.h:152
namespace f4m_141844d50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void IParallelBuild_IRunnable_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141844d50

// @f4 0x141844df0
// hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>::operator()   hkcdsimdtree.cpp:331
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141844e00 {
// src: PC_PDB_2019 0x141844e00
#define IREFIT_OP_INLINE
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>::operator()(hkUint32, hkAabb* __restrict) const;
}   // namespace f4m_141844e00
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141844f70
// hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>::operator()   hkcdsimdtree.cpp:331
namespace f4m_141844f80 {
struct hkVector4f
{
    __m128 m_quad;
    int getInt24W() const { return ((const int*)&m_quad)[3] & 0xc0ffffff; }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
    void includeAabb(const hkAabb& a)
    {
        m_min.m_quad = _mm_min_ps(m_min.m_quad, a.m_min.m_quad);
        m_max.m_quad = _mm_max_ps(m_max.m_quad, a.m_max.m_quad);
    }
};

class hkcdSimdTreeICustomRefit
{
public:
    virtual void Slot0();
    virtual void getLeafAabb(unsigned int leaf, hkAabb& aabb) const = 0;
};

namespace hkcdSimdTreeUtils { namespace Build {

struct GetLeafAabbFromICustomRefit
{
    void operator()(unsigned int leaf, hkAabb& aabb) const { m_refit->getLeafAabb(leaf, aabb); }
    const hkcdSimdTreeICustomRefit* m_refit;
};

class IRefit
{
public:
    template<class GetLeafAabb>
    struct GetClusterAabb
    {
        // src: PC_PDB_2019 0x141844f80
        void operator()(unsigned int cluster, hkAabb* __restrict aabb) const;

        GetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const unsigned int m_clusterSizeMask;
    };
};

template<class GetLeafAabb>
void IRefit::GetClusterAabb<GetLeafAabb>::operator()(unsigned int cluster, hkAabb* __restrict aabb) const
{
    int clusterSize = (cluster & m_clusterSizeMask) + 1;
    int clusterOrigin = (int)(cluster >> m_log2ClusterSize);
    m_getLeafAabb(m_points[clusterOrigin].getInt24W(), *aabb);
    for (long long i = 1; i < clusterSize; i++)
    {
        hkAabb tmp_aabb;
        m_getLeafAabb(m_points[clusterOrigin + i].getInt24W(), tmp_aabb);
        aabb->includeAabb(tmp_aabb);
    }
}

template struct IRefit::GetClusterAabb<GetLeafAabbFromICustomRefit>;

}}
}   // namespace f4m_141844f80

// @f4 0x141845170
// hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>::`scalar deleting destructor'
namespace f4m_141845180 {
void op_delete(void *object);

extern void *DAT_142dcbac8;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Build_RefitT_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142dcbac8;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_141845180

// @f4 0x1418451a0
// hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>::`scalar deleting destructor'
namespace f4m_1418451b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcbac8[];
void op_delete(Object*, unsigned char);

void* Build_RefitT_scalar_deleting_destructor_2(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dcbac8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1418451b0

// @f4 0x1418451d0
// hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>::`scalar deleting destructor'
namespace f4m_1418451e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcbac8[];
void op_delete(Object*, unsigned char);

void* Build_RefitT_scalar_deleting_destructor_3(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dcbac8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1418451e0

// @f4 0x141845200
// hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres>::`scalar deleting destructor'
namespace f4m_141845210 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcbac8[];
void op_delete(Object*, unsigned char);

void* Build_RefitT_scalar_deleting_destructor_4(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dcbac8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141845210

// @f4 0x141845230
// hkcdSimdTreeUtils::Build::EmptyRunnable::`scalar deleting destructor'
namespace f4m_141845240 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dcba98[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * Build_EmptyRunnable_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcba98);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_141845240

// @f4 0x141845270
// hkcdSimdTreeUtils::Build::IRefit::`scalar deleting destructor'
namespace f4m_141845280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcbac8[];
void op_delete(Object*, unsigned char);

void* Build_IRefit_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dcbac8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141845280

// @f4 0x1418452a0
// hkcdSimdTree::IParallelBuild::IRunnable::`scalar deleting destructor'
namespace f4m_1418452b0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dcba98[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * IParallelBuild_IRunnable_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcba98);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1418452b0

// @f4 0x1418452e0
// hkcdSimdTreeUtils::Build::Task::`scalar deleting destructor'
namespace f4m_1418452f0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dcba98[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * Build_Task_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcba98);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1418452f0

// @f4 0x141845320
// hkArrayBase<bool>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141845330 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x141845330 (void hkArrayBase<bool>::_clearAndDeallocate(class hkMemoryAllocator &))

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    // src: PC_PDB_2019 0x14174c9b0 (hkMemoryAllocator::bufFree)
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<bool>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141845330

// @f4 0x141845380
// hkArrayBase<hkcdDynamicSimdTree::Location>::_expandBy   hkarray.inl:351
namespace f4m_141845390 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141845390
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicSimdTree { 
struct Location
{
    uint32_t unk00;
};
} 

template hkcdDynamicSimdTree::Location* hkArrayBase<hkcdDynamicSimdTree::Location>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141845390

// @f4 0x1418453f0
// hkArrayBase<hkcdSimdTree::Node>::_expandBy   hkarray.inl:351
namespace f4m_141845400 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141845400
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdSimdTree { 
struct Node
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};
} 

template hkcdSimdTree::Node* hkArrayBase<hkcdSimdTree::Node>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141845400

// @f4 0x141845460
// hkArrayBase<hkcdDynamicSimdTree::Location>::_expandOne   hkarray.inl:361
namespace f4m_141845470 {
struct IntArray_141846f30;

struct IntArray_141845470
{
    int32_t* data;      
    int32_t size;       
    uint32_t flags;     
};
void hkArrayUtil_reserveMore(void*,IntArray_141846f30*,uint32_t);

int32_t* hkArrayBase_expandOne(IntArray_141845470* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_141846f30*)array, 4);

    return array->data + array->size++;
}
}   // namespace f4m_141845470

// @f4 0x1418454b0
// hkArrayBase<hkcdDynamicSimdTree::Location>::_reserve   hkarray.inl:76
namespace f4m_1418454c0 {
struct HashSlot_14184a9c0;
struct HashTable_14184a9c0;

struct HashSlot_1418454c0
{
    uint32_t value;
};

struct HashTable_1418454c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_14184a9c0*,void*,HashTable_14184a9c0*,int,int);

HashSlot_1418454c0* hkArrayBase_reserve(HashTable_1418454c0* table, HashSlot_1418454c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14184a9c0*)slot, key, (HashTable_14184a9c0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418454c0

// @f4 0x141845500
// hkArrayBase<bool>::_reserve   hkarray.inl:76
namespace f4m_141845510 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141845510 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141845510
template <>
hkResult hkArrayBase<Elem_141845510>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141845510)));
    }
    return hkResult(0);
}
}   // namespace f4m_141845510

// @f4 0x141845550
// hkArrayBase<hkcdDynamicSimdTree::Location>::_setSize   hkarray.inl:310
namespace f4m_141845560 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141845560 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141845560
template <>
void hkArrayBase<Elem_141845560>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141845560)));
    }
    m_size = n;
}
}   // namespace f4m_141845560

// @f4 0x1418455b0
// hkArrayBase<bool>::_setSize   hkarray.inl:319
namespace f4m_1418455c0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1418455c0
template <>
void hkArrayBase<bool>::_setSize(hkMemoryAllocator& alloc, int n, bool const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(bool)));
    }
    hkArrayUtil::destruct<bool>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<bool>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_1418455c0

// @f4 0x141845640
// hkcdDynamicSimdTree::allocateNodeAndSetParent   hkcdsimdtree.inl:1537
namespace f4m_141845650 {
struct hkcdSimdTree
{
	struct Node
	{
		float m_bounds[24];
		unsigned int m_data[4];
	};

	struct NodeArray
	{
		Node* m_data;
		int m_size;
		int m_capacityAndFlags;

		Node& operator[](int i) { return m_data[i]; }
	};

	void* m_pad00;
	NodeArray m_nodes;
};

struct hkcdDynamicSimdTree : public hkcdSimdTree
{
	struct Location
	{
		unsigned int m_node : 30;
		unsigned int m_child : 2;

		bool isValid() const { return m_node != 0; }
	};

	struct ThreadContext
	{
		int* m_data;
		int m_size;
		int m_capacityAndFlags;

		bool isEmpty() const { return m_size == 0; }
		int& operator[](int i) { return m_data[i]; }
		void popBack() { m_size--; }
	};

	unsigned char m_pad18[0x238 - 0x18];
	Location* m_nodesParents;

	int allocateNode(bool threadSafe);
	int allocateNodeAndSetParent(Location parent, ThreadContext* threadContext);
};

// src: PC_PDB_2019 0x141845650
int hkcdDynamicSimdTree::allocateNodeAndSetParent(Location parent, ThreadContext* threadContext)
{
	int node;
	if (threadContext && !threadContext->isEmpty())
	{
		node = (*threadContext)[threadContext->m_size - 1];
		threadContext->popBack();
	}
	else
	{
		node = allocateNode(threadContext != 0);
	}
	m_nodesParents[node] = parent;
	if (parent.isValid())
	{
		m_nodes[parent.m_node].m_data[parent.m_child] = node * 2;
	}
	return node;
}
}   // namespace f4m_141845650

// @f4 0x1418463b0
// hkcdSimdTreeUtils::Build::buildHierarchy   hkcdsimdtree.cpp:682
namespace f4m_1418463c0 {
// src: PC_PDB_2019 0x1418463c0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; extern const int DAT_142dcbaf8[5]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};

	struct IParallelBuild
	{
		struct IRunnable
		{
			virtual ~IRunnable() {}
			virtual void run() = 0;
		};
		virtual ~IParallelBuild() {}
		virtual void buildBranches(IRunnable** tasks, int numTasks) = 0;
		virtual void branchCompleted() = 0;
		virtual void waitForCompletion() = 0;
	};

	struct BuildContext
	{
		virtual ~BuildContext() {}
		virtual void onBuildHierarchy() {}
		IParallelBuild* m_parallel;
		int m_numLevelToUnfold;
		int m_log2ClusterSize;
		int m_singlePassThreshold;
		bool m_refitOnly;
		hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct Range
		{
			__forceinline Range() {}
			__forceinline Range(int origin, int size, int root) : m_origin(origin), m_size(size), m_root(root) {}
			int m_origin;
			int m_size;
			int m_root;
		};

		static __forceinline void computeMeansAndBounds(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			hkVector4f* __restrict meanOut,
			hkAabb* __restrict boundsOut)
		{
			hkAabb bounds;
			bounds.setEmpty();
			hkVector4f mean;
			mean.setZero();
			hkVector4f* points = context.m_points.begin() + range.m_origin;
			for (int i = 0; i < range.m_size; ++i)
			{
				mean.add(points[i]);
				bounds.includePoint(points[i]);
			}
			const hkReal invSize = 1.0f / (hkReal)range.m_size;
			meanOut->setMul(mean, hkSimdFloat32::fromFloat(invSize));
			*boundsOut = bounds;
		}

		static __forceinline void splitRange(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			int axis,
			hkReal pivot,
			int minSize,
			Range* __restrict left,
			Range* __restrict right)
		{
			const int origin = range.m_origin;
			const int size = range.m_size;
			hkVector4f* l = context.m_points.begin() + origin;
			hkVector4f* r = l + size - 1;
			hkVector4f* base = l;
			while (l <= r && (*l)(axis) < pivot)
			{
				++l;
			}
			while (r > l && (*r)(axis) >= pivot)
			{
				--r;
			}
			if (l < r)
			{
				do
				{
					hkMath::swap(*l, *r);
					do { ++l; } while (l < r && (*l)(axis) < pivot);
					do { --r; } while (r > l && (*r)(axis) >= pivot);
				} while (l < r);
			}
			left->m_origin = origin;
			left->m_size = (int)(l - base);
			right->m_origin = left->m_origin + left->m_size;
			right->m_size = size - left->m_size;
			if (left->m_size < minSize || right->m_size < minSize)
			{
				left->m_size = size >> 1;
				right->m_origin = left->m_origin + left->m_size;
				right->m_size = size - left->m_size;
			}
		}

				static void splitRangeInTwo(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict left,
			Range* __restrict right);

		static void splitRangeInFourSinglePass(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict outRanges);

		static __forceinline int splitRangeInFour(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict outRanges,
			int minSplitSize,
			bool allowSinglePass)
		{
			int numRanges = 2;
			if (allowSinglePass && (range.m_size >> context.m_log2ClusterSize) >= context.m_singlePassThreshold)
			{
				splitRangeInFourSinglePass(context, range, outRanges);
				numRanges = 4;
			}
			else
			{
				splitRangeInTwo(context, range, &outRanges[0], &outRanges[1]);
				do
				{
					int bestIdx = 0;
					int bestSize = outRanges[0].m_size;
					for (int i = 1; i < numRanges; ++i)
					{
						if (outRanges[i].m_size > bestSize)
						{
							bestSize = outRanges[i].m_size;
							bestIdx = i;
						}
					}
					if (outRanges[bestIdx].m_size > minSplitSize)
					{
						splitRangeInTwo(context, outRanges[bestIdx], &outRanges[bestIdx], &outRanges[numRanges++]);
					}
					else
					{
						break;
					}
				} while (numRanges < 4);
			}
			while (numRanges < 4)
			{
				int idx2 = -1;
				for (int i = 0; i < numRanges; ++i)
				{
					if (outRanges[i].m_size == 2)
					{
						idx2 = i;
						break;
					}
				}
				if (idx2 != -1)
				{
					outRanges[numRanges] = outRanges[idx2];
					outRanges[numRanges].m_size = 1;
					outRanges[numRanges].m_origin += 1;
					outRanges[idx2].m_size = 1;
					++numRanges;
				}
				else
				{
					break;
				}
			}
			return numRanges;
		}

		static __forceinline void createChildren(
			const hkcdSimdTree::BuildContext& context,
			const Range* ranges,
			int numRanges,
			const hkcdSimdTree::Node* base,
			hkcdSimdTree::Node* __restrict node,
			hkcdSimdTree::Node* __restrict& nextNode,
			Range* __restrict outRanges,
			int& numOutRanges)
		{
			const int log2ClusterSize = context.m_log2ClusterSize;
			const int clusterSize = 1 << log2ClusterSize;
			const hkVector4f* points = context.m_points.begin();
			hkIntVector data;
			data.setZero();
			for (int i = 0; i < numRanges; ++i)
			{
				const Range* r = &ranges[i];
				const int numClusters = (r->m_size + clusterSize - 1) >> log2ClusterSize;
				if (numClusters > 1)
				{
					const int childIdx = (int)(nextNode - base);
					data.setComponent(i, childIdx << 1);
					if (numClusters > 4 || log2ClusterSize != 0)
					{
						outRanges[numOutRanges++] = Range(r->m_origin, r->m_size, childIdx);
					}
					else
					{
						hkIntVector leafData;
						leafData.set(
							points[r->m_origin].getInt24W(),
							points[r->m_origin + 1].getInt24W(),
							points[r->m_origin + 2].getInt24W(),
							points[r->m_origin + 3].getInt24W());
						hkVector4fComparison mask;
						mask.set((hkVector4ComparisonMask::Mask)DAT_142dcbaf8[r->m_size]);
						leafData.setShiftLeft32<1>(leafData);
						leafData.setOr(leafData, hkIntVector::getConstant<HK_QUADINT_1>());
						leafData.setSelect(mask, leafData, hkIntVector::getConstant<HK_QUADINT_0>());
						leafData.store<4, HK_IO_SIMD_ALIGNED>(nextNode->m_data);
					}
					++nextNode;
				}
				else
				{
					unsigned int leafId;
					if (log2ClusterSize != 0)
					{
						leafId = (r->m_origin << log2ClusterSize) | (r->m_size - 1);
					}
					else
					{
						leafId = points[r->m_origin].getInt24W();
					}
					data.setComponent(i, (leafId << 1) | 1);
				}
			}
			data.store<4, HK_IO_SIMD_ALIGNED>(node->m_data);
		}

		static void buildHierarchy(
			hkcdSimdTree::BuildContext& context,
			const Range& rootRange,
			hkcdSimdTree::Node* base,
			hkcdSimdTree::Node*& nextNode);
	};
}


inline void hkcdSimdTreeUtils::Build::splitRangeInTwo(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict left,
	Range* __restrict right)
{
	hkVector4f mean;
	mean.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &mean, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axis = extents.getIndexOfMaxComponent<3>();
	splitRange(context, range, axis, mean(axis), 1, left, right);
}

inline void hkcdSimdTreeUtils::Build::splitRangeInFourSinglePass(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict outRanges)
{
	hkVector4f mean;
	mean.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &mean, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axis = extents.getIndexOfMaxComponent<3>();
	const hkReal p0 = mean(axis);
	const hkReal p1 = (bounds.m_min(axis) + p0) / 2.0f;
	const hkReal p2 = (bounds.m_max(axis) + p0) / 2.0f;
	Range half[2];
	splitRange(context, range, axis, p0, 2, &half[0], &half[1]);
	splitRange(context, half[0], axis, p1, 1, &outRanges[0], &outRanges[1]);
	splitRange(context, half[1], axis, p2, 1, &outRanges[2], &outRanges[3]);
}

void hkcdSimdTreeUtils::Build::buildHierarchy(
	hkcdSimdTree::BuildContext& context,
	const Range& rootRange,
	hkcdSimdTree::Node* base,
	hkcdSimdTree::Node*& nextNode)
{
	Range stack[256];
	const int minSplitSize = hkMath::max2(4, 1 << context.m_log2ClusterSize);
	int stackSize = 1;
	stack[0] = rootRange;
	if (rootRange.m_size > 4)
	{
		do
		{
			const Range r = stack[--stackSize];
			Range children[4];
			const int numChildren = splitRangeInFour(context, r, children, minSplitSize, true);
			createChildren(context, children, numChildren, base, base + r.m_root, nextNode, stack, stackSize);
		} while (stackSize != 0);
	}
	else
	{
		createChildren(context, stack, 1, base, base + rootRange.m_root, nextNode, stack, stackSize);
	}
}
}   // namespace f4m_1418463c0

// @f4 0x141846980
// hkArray<bool,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141846990 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_clearAndDeallocate(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141846990

// @f4 0x141846e40
// hkArray<hkcdDynamicSimdTree::Location,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_141846e50 {
// src: placeholder name hkArray_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub_141846e50 { char bytes[4]; };
struct hkArrayStub_141846e50 {
    hkElemStub_141846e50 *data; int size; int capacityAndFlags;
    hkElemStub_141846e50 *hkArray_expandBy(int n);
};
hkElemStub_141846e50 *hkArrayStub_141846e50::hkArray_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub_141846e50 *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace f4m_141846e50

// @f4 0x141846eb0
// hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_141846ec0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdSimdTree { 
struct Node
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};
} 

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141846ec0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdSimdTree::Node* hkArray<hkcdSimdTree::Node, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_141846ec0

// @f4 0x141846f20
// hkArray<hkcdDynamicSimdTree::Location,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141846f30 {
struct IntArray_141846f30
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray_141846f30* array, uint32_t allocatorTag);

int32_t* hkArray_expandOne(IntArray_141846f30* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_141846f30

// @f4 0x141846f70
// hkcdDynamicSimdTree::findInsertionPoint   hkcdsimdtree.inl:1520
namespace f4m_141846f80 {
// src: PC_PDB_2019 (hkVector4f, reduced)
struct hkVector4f
{
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkAabb)
class hkAabb
{
public:
    hkVector4f m_min;   // 00
    hkVector4f m_max;   // 10
};

// src: PC_PDB_2019 (hkcdSimdTree, reduced)
struct hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdSimdTree::Node: four child boxes, transposed)
    struct Node
    {
        __m128 m_lx;        // 00
        __m128 m_hx;        // 10
        __m128 m_ly;        // 20
        __m128 m_hy;        // 30
        __m128 m_lz;        // 40
        __m128 m_hz;        // 50
        int m_data[4];      // 60
    };

    void* m_unk00;          // 00
    Node* m_nodes;          // 08 (hkArray<Node> data)
    int m_nodesSize;        // 10
    int m_nodesCapacity;    // 14
};

// src: PC_PDB_2019 (hkcdDynamicSimdTree, reduced)
struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdDynamicSimdTree::Location)
    struct Location
    {
        unsigned int m_parent : 30;
        unsigned int m_slot : 2;
    };

    int findInsertionPoint(const hkAabb& aabb, int nodeIndex) const;

    char unk18[0x238 - 0x18];
    Location* m_nodesParents;   // 238 (hkArray<Location> data)
};

// src: PC_PDB_2019 0x141846f80
int hkcdDynamicSimdTree::findInsertionPoint(const hkAabb& aabb, int nodeIndex) const
{
    __m128 aabbT[6];
    aabbT[0] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0x00);
    aabbT[1] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0x55);
    aabbT[2] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0xaa);
    aabbT[3] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0x00);
    aabbT[4] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0x55);
    aabbT[5] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0xaa);

    Location location = m_nodesParents[nodeIndex];
    while (location.m_parent) {
        const Node& parentNode = m_nodes[location.m_parent];
        __m128 cx = _mm_and_ps(_mm_cmple_ps(parentNode.m_lx, aabbT[0]), _mm_cmple_ps(aabbT[3], parentNode.m_hx));
        __m128 cy = _mm_and_ps(_mm_cmple_ps(parentNode.m_ly, aabbT[1]), _mm_cmple_ps(aabbT[4], parentNode.m_hy));
        __m128 cz = _mm_and_ps(_mm_cmple_ps(parentNode.m_lz, aabbT[2]), _mm_cmple_ps(aabbT[5], parentNode.m_hz));
        __m128 cxy = _mm_and_ps(cx, cy);
        __m128 cxyz = _mm_and_ps(cxy, cz);
        if (_mm_movemask_ps(cxyz) & (1 << location.m_slot))
            break;
        nodeIndex = location.m_parent;
        location = m_nodesParents[nodeIndex];
    }
    return nodeIndex;
}
}   // namespace f4m_141846f80

// @f4 0x141847310
// hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>::refitBranch   hkcdsimdtree.cpp:406
namespace f4m_141847320 {
struct hkVector4f
{
    __m128 m_quad;
};

namespace hkcdSimdTree
{
    struct Node;
}

namespace hkcdSimdTreeUtils { namespace Build {

struct GetLeafAabbFromAabbs16
{
    __m128 m_data[7];
};

class IRefit
{
public:
    template<class GetLeafAabb>
    struct GetClusterAabb
    {
        GetClusterAabb(const GetLeafAabb& getLeaf, const hkVector4f* points, int log2ClusterSize)
            : m_getLeafAabb(getLeaf), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterMask((1 << log2ClusterSize) - 1) {}

        GetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        int m_log2ClusterSize;
        int m_clusterMask;
    };

    virtual void Slot0();
    virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const = 0;

protected:
    template<class Getter>
    static void _refitBranch(const Getter& getter, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes);
};

template<class GetLeafAabb>
class RefitT : public IRefit
{
public:
    // src: PC_PDB_2019 0x141847320
    virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const;

    GetLeafAabb m_getLeafAabb;
};

template<class GetLeafAabb>
void RefitT<GetLeafAabb>::refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const
{
    if (log2ClusterSize)
    {
        GetClusterAabb<GetLeafAabb> getter(m_getLeafAabb, points, log2ClusterSize);
        _refitBranch(getter, nodes, firstNode, numNodes);
    }
    else
    {
        _refitBranch(m_getLeafAabb, nodes, firstNode, numNodes);
    }
}

template class RefitT<GetLeafAabbFromAabbs16>;

}}
}   // namespace f4m_141847320

// @f4 0x1418473c0
// hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>::refitBranch   hkcdsimdtree.cpp:406
namespace f4m_1418473d0 {
struct Owner_1418473d0
{
    uint32_t unk00;
    void* unk08;
};

struct Range_1418473d0
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void Build_IRefit_refitBranch(Range_1418473d0* range, void* arg, uint32_t count, uint32_t extra);
void Build_IRefit_refitBranch_2(void** slot, void* arg, uint32_t count, uint32_t extra);

void Build_RefitT_refitBranch(Owner_1418473d0* owner, void* arg, uint32_t bitCount, void* arg2, uint32_t extra, uint32_t extra2)
{
    if (bitCount != 0)
    {
        Range_1418473d0 range;
        range.unk00 = owner->unk08;
        range.unk08 = arg;
        range.unk10 = bitCount;
        range.unk14 = (1u << bitCount) - 1;
        Build_IRefit_refitBranch(&range, arg2, extra, extra2);
    }
    else
    {
        Build_IRefit_refitBranch_2(&owner->unk08, arg2, extra, extra2);
    }
}
}   // namespace f4m_1418473d0

// @f4 0x141847420
// hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit>::refitBranch   hkcdsimdtree.cpp:406
namespace f4m_141847430 {
struct Owner_141847430
{
    uint32_t unk00;
    void* unk08;
};

struct Range_141847430
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void Build_IRefit_refitBranch_3(Range_141847430* range, void* arg, uint32_t count, uint32_t extra);
void Build_IRefit_refitBranch_4(void** slot, void* arg, uint32_t count, uint32_t extra);

void Build_RefitT_refitBranch_2(Owner_141847430* owner, void* arg, uint32_t bitCount, void* arg2, uint32_t extra, uint32_t extra2)
{
    if (bitCount != 0)
    {
        Range_141847430 range;
        range.unk00 = owner->unk08;
        range.unk08 = arg;
        range.unk10 = bitCount;
        range.unk14 = (1u << bitCount) - 1;
        Build_IRefit_refitBranch_3(&range, arg2, extra, extra2);
    }
    else
    {
        Build_IRefit_refitBranch_4(&owner->unk08, arg2, extra, extra2);
    }
}
}   // namespace f4m_141847430

// @f4 0x141847480
// hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres>::refitBranch   hkcdsimdtree.cpp:406
namespace f4m_141847490 {
struct Owner_141847490
{
    uint32_t unk00;
    void* unk08;
};

struct Range_141847490
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void Build_IRefit_refitBranch_5(Range_141847490* range, void* arg, uint32_t count, uint32_t extra);
void Build_IRefit_refitBranch_6(void** slot, void* arg, uint32_t count, uint32_t extra);

void Build_RefitT_refitBranch_3(Owner_141847490* owner, void* arg, uint32_t bitCount, void* arg2, uint32_t extra, uint32_t extra2)
{
    if (bitCount != 0)
    {
        Range_141847490 range;
        range.unk00 = owner->unk08;
        range.unk08 = arg;
        range.unk10 = bitCount;
        range.unk14 = (1u << bitCount) - 1;
        Build_IRefit_refitBranch_5(&range, arg2, extra, extra2);
    }
    else
    {
        Build_IRefit_refitBranch_6(&owner->unk08, arg2, extra, extra2);
    }
}
}   // namespace f4m_141847490

// @f4 0x14184a950
// hkArray<hkcdDynamicSimdTree::Location,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14184a960 {
struct HashSlot_14184a9c0;
struct HashTable_14184a9c0;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_14184a9c0*,void*,HashTable_14184a9c0*,int,int);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14184a9c0*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_14184a9c0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14184a960

// @f4 0x14184a9b0
// hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14184a9c0 {
struct HashSlot_14184a9c0
{
    uint32_t value;
};

struct HashTable_14184a9c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(HashSlot_14184a9c0* slot, void* key, HashTable_14184a9c0* table, int capacity, int mode);

HashSlot_14184a9c0* hkArray_reserve_2(HashTable_14184a9c0* table, HashSlot_14184a9c0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14184a9c0

// @f4 0x14184aa10
// hkcdSimdTreeUtils::Build::EmptyRunnable::run   hkcdsimdtree.cpp:261
namespace f4m_14184aa20 {
void Build_EmptyRunnable_run()
{
}
}   // namespace f4m_14184aa20

// @f4 0x14184aa20
// hkcdSimdTreeUtils::Build::Task::run   hkcdsimdtree.cpp:746
namespace f4m_14184aa30 {
// src: PC_PDB_2019 0x14184aa30
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; extern const int DAT_142dcbaf8[5]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_intVectorConstants g_intVectorConstants_f
#undef g_intVectorConstants

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};

	struct IParallelBuild
	{
		struct IRunnable
		{
			virtual ~IRunnable() {}
			virtual void run() = 0;
		};
		virtual ~IParallelBuild() {}
		virtual void buildBranches(IRunnable** tasks, int numTasks) = 0;
		virtual void branchCompleted(int branchIdx, int root, int origin, int size) = 0;
		virtual void waitForCompletion() = 0;
	};

	struct BuildContext
	{
		virtual ~BuildContext() {}
		virtual void onBuildHierarchy() {}
		IParallelBuild* m_parallel;
		int m_numLevelToUnfold;
		int m_log2ClusterSize;
		int m_singlePassThreshold;
		bool m_refitOnly;
		hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct Range
		{
			__forceinline Range() {}
			__forceinline Range(int origin, int size, int root) : m_origin(origin), m_size(size), m_root(root) {}
			int m_origin;
			int m_size;
			int m_root;
		};

		struct IRefit
		{
			virtual ~IRefit() {}
			virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes) const = 0;
			virtual void refitNode(const hkVector4f* points, int log2ClusterSize, const hkcdSimdTree::Node* base, hkcdSimdTree::Node* __restrict node) const = 0;
		};

		static __forceinline void computeMeansAndBounds(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			hkVector4f* __restrict meanOut,
			hkAabb* __restrict boundsOut)
		{
			hkAabb bounds;
			bounds.setEmpty();
			hkVector4f mean;
			mean.setZero();
			hkVector4f* points = context.m_points.begin() + range.m_origin;
			for (int i = 0; i < range.m_size; ++i)
			{
				mean.add(points[i]);
				bounds.includePoint(points[i]);
			}
			const hkReal invSize = 1.0f / (hkReal)range.m_size;
			meanOut->setMul(mean, hkSimdFloat32::fromFloat(invSize));
			*boundsOut = bounds;
		}

		static __forceinline void splitRange(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			int axis,
			hkReal pivot,
			int minSize,
			Range* __restrict left,
			Range* __restrict right)
		{
			const int origin = range.m_origin;
			const int size = range.m_size;
			hkVector4f* l = context.m_points.begin() + origin;
			hkVector4f* r = l + size - 1;
			hkVector4f* base = l;
			while (l <= r && (*l)(axis) < pivot)
			{
				++l;
			}
			while (r > l && (*r)(axis) >= pivot)
			{
				--r;
			}
			if (l < r)
			{
				do
				{
					hkMath::swap(*l, *r);
					do { ++l; } while (l < r && (*l)(axis) < pivot);
					do { --r; } while (r > l && (*r)(axis) >= pivot);
				} while (l < r);
			}
			left->m_origin = origin;
			left->m_size = (int)(l - base);
			right->m_origin = left->m_origin + left->m_size;
			right->m_size = size - left->m_size;
			if (left->m_size < minSize || right->m_size < minSize)
			{
				left->m_size = size >> 1;
				right->m_origin = left->m_origin + left->m_size;
				right->m_size = size - left->m_size;
			}
		}

		static void createInternals(
			const Range* ranges,
			int numRanges,
			const hkcdSimdTree::Node* base,
			hkcdSimdTree::Node* __restrict node,
			hkcdSimdTree::Node* __restrict& nextNode,
			Range* __restrict outRanges,
			int& numOutRanges);

				static void splitRangeInTwo(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict left,
			Range* __restrict right);

		static void splitRangeInFourSinglePass(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict outRanges);

		static __forceinline int splitRangeInFour(
			hkcdSimdTree::BuildContext& context,
			const Range& range,
			Range* __restrict outRanges,
			int minSplitSize,
			bool allowSinglePass)
		{
			int numRanges = 2;
			if (allowSinglePass && (range.m_size >> context.m_log2ClusterSize) >= context.m_singlePassThreshold)
			{
				splitRangeInFourSinglePass(context, range, outRanges);
				numRanges = 4;
			}
			else
			{
				splitRangeInTwo(context, range, &outRanges[0], &outRanges[1]);
				do
				{
					int bestIdx = 0;
					int bestSize = outRanges[0].m_size;
					for (int i = 1; i < numRanges; ++i)
					{
						if (outRanges[i].m_size > bestSize)
						{
							bestSize = outRanges[i].m_size;
							bestIdx = i;
						}
					}
					if (outRanges[bestIdx].m_size > minSplitSize)
					{
						splitRangeInTwo(context, outRanges[bestIdx], &outRanges[bestIdx], &outRanges[numRanges++]);
					}
					else
					{
						break;
					}
				} while (numRanges < 4);
			}
			while (numRanges < 4)
			{
				int idx2 = -1;
				for (int i = 0; i < numRanges; ++i)
				{
					if (outRanges[i].m_size == 2)
					{
						idx2 = i;
						break;
					}
				}
				if (idx2 != -1)
				{
					outRanges[numRanges] = outRanges[idx2];
					outRanges[numRanges].m_size = 1;
					outRanges[numRanges].m_origin += 1;
					outRanges[idx2].m_size = 1;
					++numRanges;
				}
				else
				{
					break;
				}
			}
			return numRanges;
		}

		static __forceinline void createChildren(
			const hkcdSimdTree::BuildContext& context,
			const Range* ranges,
			int numRanges,
			const hkcdSimdTree::Node* base,
			hkcdSimdTree::Node* __restrict node,
			hkcdSimdTree::Node* __restrict& nextNode,
			Range* __restrict outRanges,
			int& numOutRanges)
		{
			const int log2ClusterSize = context.m_log2ClusterSize;
			const int clusterSize = 1 << log2ClusterSize;
			const hkVector4f* points = context.m_points.begin();
			hkIntVector data;
			data.setZero();
			for (int i = 0; i < numRanges; ++i)
			{
				const Range* r = &ranges[i];
				const int numClusters = (r->m_size + clusterSize - 1) >> log2ClusterSize;
				if (numClusters > 1)
				{
					const int childIdx = (int)(nextNode - base);
					data.setComponent(i, childIdx << 1);
					if (numClusters > 4 || log2ClusterSize != 0)
					{
						outRanges[numOutRanges++] = Range(r->m_origin, r->m_size, childIdx);
					}
					else
					{
						hkIntVector leafData;
						leafData.set(
							points[r->m_origin].getInt24W(),
							points[r->m_origin + 1].getInt24W(),
							points[r->m_origin + 2].getInt24W(),
							points[r->m_origin + 3].getInt24W());
						hkVector4fComparison mask;
						mask.set((hkVector4ComparisonMask::Mask)DAT_142dcbaf8[r->m_size]);
						leafData.setShiftLeft32<1>(leafData);
						leafData.setOr(leafData, hkIntVector::getConstant<HK_QUADINT_1>());
						leafData.setSelect(mask, leafData, hkIntVector::getConstant<HK_QUADINT_0>());
						leafData.store<4, HK_IO_SIMD_ALIGNED>(nextNode->m_data);
					}
					++nextNode;
				}
				else
				{
					int leafId;
					if (log2ClusterSize != 0)
					{
						leafId = (r->m_origin << log2ClusterSize) | (r->m_size - 1);
					}
					else
					{
						leafId = points[r->m_origin].getInt24W();
					}
					data.setComponent(i, (leafId << 1) | 1);
				}
			}
			data.store<4, HK_IO_SIMD_ALIGNED>(node->m_data);
		}

		static __forceinline void buildHierarchy(
			hkcdSimdTree::BuildContext& context,
			const Range& rootRange,
			hkcdSimdTree::Node* base,
			hkcdSimdTree::Node*& nextNode)
		{
			Range stack[256];
			const int minSplitSize = hkMath::max2(4, 1 << context.m_log2ClusterSize);
			int stackSize = 1;
			stack[0] = rootRange;
			if (rootRange.m_size > 4)
			{
				do
				{
					const Range r = stack[--stackSize];
					Range children[4];
					const int numChildren = splitRangeInFour(context, r, children, minSplitSize, true);
					createChildren(context, children, numChildren, base, base + r.m_root, nextNode, stack, stackSize);
				} while (stackSize != 0);
			}
			else
			{
				createChildren(context, stack, 1, base, base + rootRange.m_root, nextNode, stack, stackSize);
			}
		}

		struct Task : hkcdSimdTree::IParallelBuild::IRunnable
		{
			virtual void run();
			const IRefit* m_refit;
			hkcdSimdTree::BuildContext* m_context;
			hkcdSimdTree::Node* m_treeNodes;
			hkcdSimdTree::Node* m_branchNodesBase;
			const Range* m_ranges;
			int m_nodeCapacityPerBranch;
			unsigned int* m_nextBranchIndex;
		};
	};
}


inline void hkcdSimdTreeUtils::Build::splitRangeInTwo(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict left,
	Range* __restrict right)
{
	hkVector4f mean;
	mean.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &mean, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axis = extents.getIndexOfMaxComponent<3>();
	splitRange(context, range, axis, mean(axis), 1, left, right);
}

inline void hkcdSimdTreeUtils::Build::splitRangeInFourSinglePass(
	hkcdSimdTree::BuildContext& context,
	const Range& range,
	Range* __restrict outRanges)
{
	hkVector4f mean;
	mean.setZero();
	hkAabb bounds;
	computeMeansAndBounds(context, range, &mean, &bounds);
	hkVector4f extents;
	extents.setSub(bounds.m_max, bounds.m_min);
	const int axis = extents.getIndexOfMaxComponent<3>();
	const hkReal p0 = mean(axis);
	const hkReal p1 = (bounds.m_min(axis) + p0) / 2.0f;
	const hkReal p2 = (bounds.m_max(axis) + p0) / 2.0f;
	Range half[2];
	splitRange(context, range, axis, p0, 2, &half[0], &half[1]);
	splitRange(context, half[0], axis, p1, 1, &outRanges[0], &outRanges[1]);
	splitRange(context, half[1], axis, p2, 1, &outRanges[2], &outRanges[3]);
}

void hkcdSimdTreeUtils::Build::Task::run()
{
	const int branchIdx = (int)_InterlockedExchangeAdd((long*)m_nextBranchIndex, 1);
	const Range range = m_ranges[branchIdx];
	hkcdSimdTree::Node* firstNode = m_branchNodesBase + branchIdx * m_nodeCapacityPerBranch;
	hkcdSimdTree::Node* nextNode = firstNode;
	buildHierarchy(*m_context, range, m_treeNodes, nextNode);
	const hkVector4f* points = m_context->m_points.begin();
	m_refit->refitBranch(points, m_context->m_log2ClusterSize, m_treeNodes, (int)(firstNode - m_treeNodes), (int)(nextNode - firstNode));
	m_refit->refitNode(points, m_context->m_log2ClusterSize, m_treeNodes, m_treeNodes + range.m_root);
	m_context->m_parallel->branchCompleted(branchIdx, range.m_root, range.m_origin, range.m_size);
}
}   // namespace f4m_14184aa30

// @f4 0x14184b130
// hkArray<hkcdDynamicSimdTree::Location,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14184b140 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14184b140 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_14184b140 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14184b140
template <>
void hkArray<Elem_14184b140, Alloc_14184b140>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14184b140::get(), this, newCap, static_cast<int>(sizeof(Elem_14184b140)));
    }
    m_size = n;
}
}   // namespace f4m_14184b140

// @f4 0x14184b190
// hkArray<bool,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_14184b1a0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14184b1a0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<bool, hkContainerHeapAllocator>::setSize(int n, bool const& fill);
}   // namespace f4m_14184b1a0

// @f4 0x14184b220
// hkcdSimdTreeUtils::Build::splitRange   hkcdsimdtree.cpp:448
namespace f4m_14184b230 {
struct hkcdSimdTree {
    struct IParallelBuild;

    struct BuildContext {
        virtual ~BuildContext();

        IParallelBuild* m_parallel;
        int m_numLevelToUnfold;
        int m_log2ClusterSize;
        int m_singlePassThreshold;
        bool m_refitOnly;
        hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    };
};

namespace hkcdSimdTreeUtils {
struct Build {
    struct Range {
        int m_origin;
        int m_size;
        int m_root;
    };

    static void splitRange(hkcdSimdTree::BuildContext& context, const Range& range, int axis, float axisValue,
                           int minItems, Range* __restrict lRange, Range* __restrict rRange);
};

// src: PC_PDB_2019 0x14184b230
void Build::splitRange(hkcdSimdTree::BuildContext& context, const Range& range, int axis, float axisValue,
                       int minItems, Range* __restrict lRange, Range* __restrict rRange)
{
    const int size = range.m_size;
    const int origin = range.m_origin;
    hkVector4f* set0 = context.m_points.begin() + origin;
    const hkVector4f* const setBase = set0;
    hkVector4f* set1 = set0 + size - 1;

    for (; set0 <= set1; ++set0) {
        if (!(*set0->getComponentAddress(axis) < axisValue)) {
            break;
        }
    }
    for (; set1 > set0; --set1) {
        if (*set1->getComponentAddress(axis) < axisValue) {
            break;
        }
    }
    while (set0 < set1) {
        hkVector4f* const __restrict left = set0;
        hkVector4f* const __restrict right = set1;
        const hkVector4f point = *left;
        *left = *right;
        *right = point;
        do {
            ++set0;
        } while (set0 < set1 && *set0->getComponentAddress(axis) < axisValue);
        do {
            --set1;
        } while (set1 > set0 && !(*set1->getComponentAddress(axis) < axisValue));
    }

    const int leftSize = static_cast<int>(set0 - setBase);
    lRange->m_origin = origin;
    lRange->m_size = leftSize;
    rRange->m_origin = origin + leftSize;
    rRange->m_size = size - leftSize;
    if (lRange->m_size < minItems || rRange->m_size < minItems) {
        lRange->m_size = size >> 1;
        rRange->m_origin = origin + lRange->m_size;
        rRange->m_size = size - lRange->m_size;
    }
}
} // namespace hkcdSimdTreeUtils
}   // namespace f4m_14184b230

// @f4 0x14184b410
// hkcdSimdTreeUtils::Build::splitRangeInFour   hkcdsimdtree.cpp:551
namespace f4m_14184b420 {
// Havok hkcdSimdTree build: split a point range into (up to) four sub ranges.

namespace hkcdSimdTree
{
    struct IParallelBuild;

    struct BuildContext
    {
        virtual ~BuildContext();

        IParallelBuild* m_parallel;     // 0x08
        int m_numLevelToUnfold;         // 0x10
        int m_log2ClusterSize;          // 0x14
        int m_singlePassThreshold;      // 0x18
        bool m_refitOnly;               // 0x1c
        // 0x20 hkArray<hkVector4f, hkContainerHeapAllocator> m_points (not used here)
    };
}

namespace hkcdSimdTreeUtils
{
    struct Build
    {
        struct Range
        {
            int m_origin;
            int m_size;
            int m_root;
        };

        static int splitRangeInFour(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges, int minRangeSize, bool singlePass);
        static void splitRangeInFourSinglePass(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges);
        static void splitRangeInTwo(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRangeA, Range* __restrict subRangeB);
    };
}

// src: PC_PDB_2019 0x14184b420
int hkcdSimdTreeUtils::Build::splitRangeInFour(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges, int minRangeSize, bool singlePass)
{
    int numSubRanges = 2;
    if (singlePass && (range.m_size >> context.m_log2ClusterSize) >= context.m_singlePassThreshold)
    {
        splitRangeInFourSinglePass(context, range, subRanges);
        numSubRanges = 4;
    }
    else
    {
        splitRangeInTwo(context, range, subRanges, subRanges + 1);
        while (numSubRanges < 4)
        {
            int maxIndex = 0;
            int maxSize = subRanges[0].m_size;
            for (int i = 1; i < numSubRanges; i++)
            {
                if (subRanges[i].m_size > maxSize)
                {
                    maxSize = subRanges[i].m_size;
                    maxIndex = i;
                }
            }
            if (subRanges[maxIndex].m_size <= minRangeSize)
                break;
            splitRangeInTwo(context, subRanges[maxIndex], subRanges + maxIndex, subRanges + numSubRanges++);
        }
    }

    // Split ranges of two points to fill the remaining slots.
    for (int i = numSubRanges; i < 4; i++)
    {
        int index = -1;
        for (int j = 0; j < i; j++)
        {
            if (subRanges[j].m_size == 2)
            {
                index = j;
                break;
            }
        }
        if (index == -1)
            break;

        subRanges[i] = subRanges[index];
        numSubRanges++;
        subRanges[i].m_origin++;
        subRanges[i].m_size = 1;
        subRanges[index].m_size = 1;
    }

    return numSubRanges;
}
}   // namespace f4m_14184b420
