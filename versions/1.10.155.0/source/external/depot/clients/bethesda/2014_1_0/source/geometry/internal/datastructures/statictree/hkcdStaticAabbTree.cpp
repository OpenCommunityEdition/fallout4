#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <hkPlanarPrelude.h>
#include <intrin.h>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x141f3c890
// hkcdStaticAabbTree::hkcdStaticAabbTree   hkcdstaticaabbtree.cpp:27
namespace f4m_141f3c8a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142ea23c8[];

Object* hkcdStaticAabbTree_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ea23c8;
    if (apArg2 != 0)
    {
        apArg1->m10 = (apArg1->ma != 0);
    }
    return apArg1;
}
}   // namespace f4m_141f3c8a0

// @f4 0x141f3c8c0
// hkcdStaticAabbTree::~hkcdStaticAabbTree   hkcdstaticaabbtree.cpp:35
namespace f4m_141f3c8d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea23c8[];
void hkcdStaticTree_DefaultTreeStorage6_scalar_deleting_destructor(void*, int);

void* hkcdStaticAabbTree_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ea23c8;
    if (apArg1->m18 != 0)
    {
        if (apArg1->m10 != 0)
        {
            hkcdStaticTree_DefaultTreeStorage6_scalar_deleting_destructor(apArg1->m18, 1);
        }
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f3c8d0

// @f4 0x141f3c910
// hkcdStaticAabbTree::buildFromDynamicTree   hkcdstaticaabbtree.cpp:43
namespace f4m_141f3c920 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern const hkVector4 DAT_143828660;

namespace hkcdDynamicTree
{
class DefaultTree48Storage;
}

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

struct NodeAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class DynamicStorage6
{
    hkArray<Codec3Axis6, NodeAllocator> m_nodes;

protected:
    hkAabb m_domain;
};

template <class Storage>
class Tree : public Storage
{
public:
    template <class DynamicTree>
    void convertFromDynamicTree(const DynamicTree& tree);
};

class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
public:
    inline DefaultTreeStorage6()
    {
        m_domain.m_min = DAT_143828660;
        m_domain.m_max.setNeg<4>(m_domain.m_min);
    }

    static inline void* operator new(hk_size_t size)
    {
        hkMemoryRouter& router = *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router.heap().blockAlloc(static_cast<int>(size));
    }

    static inline void operator delete(void* block, hk_size_t size)
    {
        hkMemoryRouter& router = *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router.heap().blockFree(block, static_cast<int>(size));
    }
};
}

class hkcdDynamicAabbTree : public hkReferencedObject
{
    friend class hkcdStaticAabbTree;

    hkBool m_shouldDeleteTree;
    void* m_treePtr;
};

class hkcdStaticAabbTree : public hkReferencedObject
{
public:
    void buildFromDynamicTree(const hkcdDynamicAabbTree* dynTree);

private:
    hkBool m_shouldDeleteTree;
    void* m_treePtr;
};

// src: PC_PDB_2019 0x141f3c920
void hkcdStaticAabbTree::buildFromDynamicTree(const hkcdDynamicAabbTree* dynTree)
{
    using hkcdStaticTree::DefaultTreeStorage6;
    delete static_cast<DefaultTreeStorage6*>(m_treePtr);
    DefaultTreeStorage6* tree = new DefaultTreeStorage6;
    m_treePtr = tree;
    tree->convertFromDynamicTree(*static_cast<const hkcdDynamicTree::DefaultTree48Storage*>(dynTree->m_treePtr));
}
}   // namespace f4m_141f3c920

// @f4 0x141f3ca40
// hkcdStaticAabbTree::queryAabb   hkcdstaticaabbtree.cpp:84
namespace f4m_141f3ca50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hkcdAabbTree_queryAabbHits_f(void*, void*, void*, void*);

void hkcdStaticAabbTree_queryAabb(Object* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    hkcdAabbTree_queryAabbHits_f(&tmp, apArg1->m18, apArg2, apArg3);
}
}   // namespace f4m_141f3ca50

// @f4 0x141f3cb40
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hkcdStaticTree::DefaultTreeStorage6,WrappedAabbHitsQuery<hkcdStaticTree::DefaultTreeStorage6> >   hkcdtreequeries.inl:240
namespace f4m_141f3cb50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f3cb50 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f3cb50 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f3cb50*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f3cb50 { uint8_t data[48]; };

struct DynamicStack_141f3cb50 {
    Slot_141f3cb50* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f3cb50* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f3cb50(int32_t cap);
    __forceinline ~DynamicStack_141f3cb50();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f3cb50 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f3cb50* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f3cb50* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f3cb50(hkLifoAllocator_141f3cb50* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f3cb50(hkLifoAllocator_141f3cb50* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f3cb50::DynamicStack_141f3cb50(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f3cb50* alloc = (hkLifoAllocator_141f3cb50*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f3cb50) + 0x7f) & ~0x7f;
    Slot_141f3cb50* p = (Slot_141f3cb50*)FastBlockAlloc_141f3cb50(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f3cb50::~DynamicStack_141f3cb50() {
    Slot_141f3cb50* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f3cb50) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f3cb50* alloc = (hkLifoAllocator_141f3cb50*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f3cb50(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f3cb50));
    }
}

struct hkAabb_141f3cb50 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141f3cb50 {
    void* query;
    uint64_t unk08;
    hkAabb_141f3cb50 aabb;
};

extern "C" void hkcdTreeQueries_unary(const void* tree, DynamicStack_141f3cb50& stack, AabbWrap_141f3cb50& wrap);

// src: PC_PDB_2019 0x141f3cb50
void aabbOverlaps_141f3cb50(const void* tree, const hkAabb_141f3cb50& aabb, void* query) {
    AabbWrap_141f3cb50 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141f3cb50 stack(64);
    hkcdTreeQueries_unary(tree, stack, wrap);
}
}   // namespace f4m_141f3cb50

// @f4 0x141f3cc80
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsWithEarlyExit<hkcdStaticTree::DefaultTreeStorage6,WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> >   hkcdtreequeries.inl:230
namespace f4m_141f3cc90 {
struct hkMemoryAllocator_141f3cc90 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_2(void* tree, void* stack, void* query);
}

struct Elem_141f3cc90 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141f3cc90 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f3cc90 {
    Elem_141f3cc90* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f3cc90* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f3cc90(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f3cc90* lifo = static_cast<hkLifoAllocator_141f3cc90*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f3cc90))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f3cc90* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f3cc90*>(cur);
        } else {
            mem = static_cast<Elem_141f3cc90*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f3cc90() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f3cc90* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f3cc90))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f3cc90* lifo = static_cast<hkLifoAllocator_141f3cc90*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f3cc90*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f3cc90)));
        }
    }
};

struct Aabb_141f3cc90 {
    __m128 min;
    __m128 max;
};
struct Query_141f3cc90 {
    void* cb;
    uint32_t flag;
    uint32_t pad0c;
    Aabb_141f3cc90 aabb;
};

// Runs a Havok tree AABB overlap query with early-exit support using a LIFO stack.
// src: PC_PDB_2019 0x141f3cc90
void TreeQuery_141f3cc90(void* tree, const Aabb_141f3cc90* aabb, void* cb) {
    Query_141f3cc90 q;
    q.cb = cb;
    q.flag = 1;
    q.aabb = *aabb;
    hkLocalArray_141f3cc90 stack(0x40);
    hkcdTreeQueries_unary_2(tree, &stack, &q);
}
}   // namespace f4m_141f3cc90

// @f4 0x141f3cdd0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::allPairs<hkcdStaticTree::DefaultTreeStorage6,WrappedAllPairsQuery<hkcdStaticTree::DefaultTreeStorage6> >   hkcdtreequeries.inl:448
namespace f4m_141f3cde0 {
struct hkMemoryAllocator_141f3cde0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_binary(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141f3cde0 {
    uint8_t raw[96];
};

struct hkLifoAllocator_141f3cde0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f3cde0 {
    Elem_141f3cde0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f3cde0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f3cde0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f3cde0* lifo = static_cast<hkLifoAllocator_141f3cde0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f3cde0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f3cde0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f3cde0*>(cur);
        } else {
            mem = static_cast<Elem_141f3cde0*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f3cde0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f3cde0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f3cde0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f3cde0* lifo = static_cast<hkLifoAllocator_141f3cde0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f3cde0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f3cde0)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a self-overlap binary tree query.
// src: PC_PDB_2019 0x141f3cde0
void hkcdStaticTree_allPairs_self_141f3cde0(void* tree, void* cb) {
    void* localCb = cb;
    hkLocalArray_141f3cde0 stack(0x40);
    hkcdTreeQueries_binary(true, tree, tree, &stack, &localCb, 0, 0);
}
}   // namespace f4m_141f3cde0

// @f4 0x141f3cf20
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::allPairs<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6,WrappedAllPairsQuery<hkcdStaticTree::DefaultTreeStorage6> >   hkcdtreequeries.inl:457
namespace f4m_141f3cf30 {
struct hkMemoryAllocator_141f3cf30 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_binary(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141f3cf30 {
    uint8_t raw[96];
};

struct hkLifoAllocator_141f3cf30 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f3cf30 {
    Elem_141f3cf30* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f3cf30* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f3cf30(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f3cf30* lifo = static_cast<hkLifoAllocator_141f3cf30*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f3cf30))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f3cf30* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f3cf30*>(cur);
        } else {
            mem = static_cast<Elem_141f3cf30*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f3cf30() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f3cf30* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f3cf30))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f3cf30* lifo = static_cast<hkLifoAllocator_141f3cf30*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f3cf30*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f3cf30)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a two-tree binary overlap query.
// src: PC_PDB_2019 0x141f3cf30
void hkcdStaticTree_allPairs_pair_141f3cf30(void* treeA, void* treeB, void* cb) {
    void* localCb = cb;
    hkLocalArray_141f3cf30 stack(0x40);
    hkcdTreeQueries_binary(false, treeA, treeB, &stack, &localCb, 0, 0);
}
}   // namespace f4m_141f3cf30

// @f4 0x141f3d070
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::binary<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AllPairsWrapp   hkcdtreequeries.inl:221
namespace f4m_141f3d080 {
struct hkMemoryAllocator_141f3d080 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_binary(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141f3d080 {
    uint8_t raw[96];
};

struct hkLifoAllocator_141f3d080 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f3d080 {
    Elem_141f3d080* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f3d080* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f3d080(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f3d080* lifo = static_cast<hkLifoAllocator_141f3d080*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f3d080))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f3d080* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f3d080*>(cur);
        } else {
            mem = static_cast<Elem_141f3d080*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f3d080() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f3d080* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f3d080))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f3d080* lifo = static_cast<hkLifoAllocator_141f3d080*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f3d080*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f3d080)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141f3d080
void hkcdDynamicTree_binary_141f3d080(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray_141f3d080 stack(0x40);
    hkcdTreeQueries_binary(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace f4m_141f3d080

// @f4 0x141f3df00
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,   hkcdtreequeriesinternals.inl:123
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3df10 {
// twin propagate: copied from matched 0x141f3e4e0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f3e4e0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141f3e4e0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTreeStorage6@hkcdStaticTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> >,class hkcdStaticTree::DefaultTreeStorage6>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f3e4d0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdStaticAabbTree.obj  (module hkcdStaticAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/StaticTree/hkcdStaticAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      18 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
struct hkcdRay;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
struct hkcdTreeQueriesStacks;
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:16  (size 0x1)
class hkcdAabbTreeQueries
{
public:
    class RaycastCollector;
    // Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:22  (size 0x8)
    class RaycastCollector
    {
    public:
        virtual ~RaycastCollector();   // the vptr at 0 (declared only)
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:27  (size 0x10)
template<> struct WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:247  (size 0x6)
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:101  (size 0x10)
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 6 ? 1 : -1];
typedef char hkl_off6_m_hiData[offsetof(hkl_t6, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off6_m_loData[offsetof(hkl_t6, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 3 ? 1 : -1];
typedef char hkl_off7_m_xyz[offsetof(hkl_t7, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_nodes[offsetof(hkl_t8, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 48 ? 1 : -1];
typedef char hkl_off9_m_domain[offsetof(hkl_t9, m_domain) == 16 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_collector[offsetof(hkl_t10, m_collector) == 0 ? 1 : -1];
typedef char hkl_off10_m_hasHit[offsetof(hkl_t10, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 80 ? 1 : -1];
typedef char hkl_off13_m_ray[offsetof(hkl_t13, m_ray) == 16 ? 1 : -1];
typedef char hkl_off13_m_selectResult[offsetof(hkl_t13, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 8 ? 1 : -1];
typedef hkcdRay hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 48 ? 1 : -1];
typedef char hkl_off15_m_origin[offsetof(hkl_t15, m_origin) == 0 ? 1 : -1];
typedef char hkl_off15_m_direction[offsetof(hkl_t15, m_direction) == 16 ? 1 : -1];
typedef char hkl_off15_m_invDirection[offsetof(hkl_t15, m_invDirection) == 32 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 64 ? 1 : -1];
typedef char hkl_off16_m_node[offsetof(hkl_t16, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_aabb[offsetof(hkl_t17, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off17_m_index[offsetof(hkl_t17, m_index) == 32 ? 1 : -1];
// src: Havok 2014 SDK hkcdIntersectRayAabb.inl (hkcdRayDirectionAabbIntersect, hkcdIntersectRayAabb)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkVector4 dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4 dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4 dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4 dFar;   dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdReal fraction = *fractionInOut;

    hkSimdReal nearMax = dNear.horizontalMax<3>();
    hkSimdReal farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, (hkSimdReal::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > RayCastQ;

// src: PC_PDB_2019 0x141f3e4e0
int hkcdTreeQueries_IfProcessChildren_call(RayCastQ& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f3df10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3e030
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>   hkcdtreequeriesinternals.inl:123
namespace f4m_141f3e040 {
// src: PC_PDB_2019 0x141f3e040
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTreeStorage6>>::processChildren: the ray cast
// against both child AABBs expanded by the sphere radius (bit i of the result: child i hit; when both are hit,
// remember which one is nearer), reached through IfProcessChildren<...>::call (forced inline).
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    __forceinline const hkSimdReal getFraction() const { return m_direction.getComponent<3>(); }

    hkVector4 m_origin;
    hkVector4 m_direction;     // .w = the hit fraction limit
    hkVector4 m_invDirection;
};

// Private stand-in: the ray-vs-AABB slab test, split so the caller clamps the exits at the ray fraction
// (entry fraction clamped at 0; the exit slabs are returned).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

// Private stand-in: the wrapped raycast query (not read here).
template <typename TREE>
struct WrappedRaycastQuery
{
    void* m_impl;
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct SphereCastWrapper : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children)
        {
            hkAabb aabbs[2];
            aabbs[0] = children[0].m_aabb;
            aabbs[1] = children[1].m_aabb;
            aabbs[0].m_min.sub(m_radius);
            aabbs[0].m_max.add(m_radius);
            aabbs[1].m_min.sub(m_radius);
            aabbs[1].m_max.add(m_radius);
            const hkSimdReal& earlyOut = m_ray.getFraction();
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
            hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(exit0);
            const bool hit1 = entry1.isLessEqual(exit1);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_radius;
        int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > SphereCastW;
typedef hkcdStaticTree::DefaultTreeStorage6::NodeContext NodeContextT;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult hkcdDynamicQueries64::IfProcessChildren<SphereCastW, hkcdStaticTree::DefaultTreeStorage6>::call<NodeContextT>(
    SphereCastW& q, const NodeContextT* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
}   // namespace f4m_141f3e040

// @f4 0x141f3e4d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3e4e0 {
// src: PC_PDB_2019 0x141f3e4e0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141f3e4e0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTreeStorage6@hkcdStaticTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> >,class hkcdStaticTree::DefaultTreeStorage6>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f3e4d0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdStaticAabbTree.obj  (module hkcdStaticAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/StaticTree/hkcdStaticAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      18 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
struct hkcdRay;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
struct hkcdTreeQueriesStacks;
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:16  (size 0x1)
class hkcdAabbTreeQueries
{
public:
    class RaycastCollector;
    // Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:22  (size 0x8)
    class RaycastCollector
    {
    public:
        virtual ~RaycastCollector();   // the vptr at 0 (declared only)
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:27  (size 0x10)
template<> struct WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:247  (size 0x6)
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:101  (size 0x10)
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 6 ? 1 : -1];
typedef char hkl_off6_m_hiData[offsetof(hkl_t6, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off6_m_loData[offsetof(hkl_t6, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 3 ? 1 : -1];
typedef char hkl_off7_m_xyz[offsetof(hkl_t7, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_nodes[offsetof(hkl_t8, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 48 ? 1 : -1];
typedef char hkl_off9_m_domain[offsetof(hkl_t9, m_domain) == 16 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_collector[offsetof(hkl_t10, m_collector) == 0 ? 1 : -1];
typedef char hkl_off10_m_hasHit[offsetof(hkl_t10, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 80 ? 1 : -1];
typedef char hkl_off13_m_ray[offsetof(hkl_t13, m_ray) == 16 ? 1 : -1];
typedef char hkl_off13_m_selectResult[offsetof(hkl_t13, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 8 ? 1 : -1];
typedef hkcdRay hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 48 ? 1 : -1];
typedef char hkl_off15_m_origin[offsetof(hkl_t15, m_origin) == 0 ? 1 : -1];
typedef char hkl_off15_m_direction[offsetof(hkl_t15, m_direction) == 16 ? 1 : -1];
typedef char hkl_off15_m_invDirection[offsetof(hkl_t15, m_invDirection) == 32 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 64 ? 1 : -1];
typedef char hkl_off16_m_node[offsetof(hkl_t16, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_aabb[offsetof(hkl_t17, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off17_m_index[offsetof(hkl_t17, m_index) == 32 ? 1 : -1];
// src: Havok 2014 SDK hkcdIntersectRayAabb.inl (hkcdRayDirectionAabbIntersect, hkcdIntersectRayAabb)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkVector4 dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4 dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4 dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4 dFar;   dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdReal fraction = *fractionInOut;

    hkSimdReal nearMax = dNear.horizontalMax<3>();
    hkSimdReal farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, (hkSimdReal::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > RayCastQ;

// src: PC_PDB_2019 0x141f3e4e0
int IfProcessChildren_Member_call(RayCastQ& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f3e4e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3e600
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3e610 {
// src: PC_PDB_2019 0x141f3e610
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTreeStorage6>>::processChildren: the ray cast
// against both child AABBs expanded by the sphere radius (bit i of the result: child i hit; when both are hit,
// remember which one is nearer), reached through IfProcessChildren<...>::Member::call (forced inline).
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    __forceinline const hkSimdReal getFraction() const { return m_direction.getComponent<3>(); }

    hkVector4 m_origin;
    hkVector4 m_direction;     // .w = the hit fraction limit
    hkVector4 m_invDirection;
};

// Private stand-in: the ray-vs-AABB slab test, split so the caller clamps the exits at the ray fraction
// (entry fraction clamped at 0; the exit slabs are returned).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

// Private stand-in: the wrapped raycast query (not read here).
template <typename TREE>
struct WrappedRaycastQuery
{
    void* m_impl;
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct SphereCastWrapper : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children)
        {
            const hkSimdReal earlyOut = m_ray.getFraction();
            hkAabb aabbs[2];
            aabbs[0] = children[0].m_aabb;
            aabbs[1] = children[1].m_aabb;
            aabbs[0].m_min.sub(m_radius);
            aabbs[0].m_max.add(m_radius);
            aabbs[1].m_min.sub(m_radius);
            aabbs[1].m_max.add(m_radius);
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal ex[2];
            ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
            ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(ex[0]);
            const bool hit1 = entry1.isLessEqual(ex[1]);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_radius;
        int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > SphereCastW;
typedef hkcdStaticTree::DefaultTreeStorage6::NodeContext NodeContextT;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<SphereCastW, hkcdStaticTree::DefaultTreeStorage6>::Member::call<NodeContextT>(SphereCastW& q, const NodeContextT* c)
{
    return q.processChildren<hkcdStaticTree::DefaultTreeStorage6>(c);
}
}   // namespace f4m_141f3e610
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3f230
// hkAllocateStack<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6> >   hkmemoryrouter.h:370
namespace f4m_141f3f240 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141f3f240 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_f(int count)
{
    hkLifoAllocator_141f3f240* stack = (hkLifoAllocator_141f3f240*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 96);
}
}   // namespace f4m_141f3f240

// @f4 0x141f3f280
// hkDeallocateStack<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6> >   hkmemoryrouter.h:383
namespace f4m_141f3f290 {
struct hkLifoAllocator_141f3f290;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f3f290* self, void* p, int numBytes);

struct hkLifoAllocator_141f3f290 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

struct hkLifoAllocator_141f3f290;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f3f290* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned

struct hkbGeneratorOutput_141f3f290 { char d[96]; };

// src: PC_PDB_2019 0x141f3f290
void hkDeallocateStack_f(hkbGeneratorOutput_141f3f290* ptr, int n) {
    int bytes = (n * 96 + 127) & ~127;
    hkLifoAllocator_141f3f290* stack = (hkLifoAllocator_141f3f290*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_141f3f290

// @f4 0x141f3f2f0
// hkcdAabbTree_castRay<hkcdStaticTree::DefaultTreeStorage6>   hkcdaabbtreeinternals.h:53
namespace f4m_141f3f300 {
namespace hkcdStaticTree { class DefaultTreeStorage6; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector; // inferred name
    unsigned int m_result; // inferred name
};

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree&, const hkcdRay&, Query&);
};

// src: PC_PDB_2019 0x141f3f300
template <class Tree>
unsigned int hkcdAabbTree_castRay(const void* treePtr, const hkVector4f& start,
                                  const hkVector4f& end, hkcdAabbTreeQueries::RaycastCollector* collector)
{
    WrappedRaycastQuery<Tree> wrq = { collector, 0 };
    hkcdRay ray;
    hkVector4f direction;
    direction.setSub(end, start);
    direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_origin = start;
    ray.m_direction = direction;
    ray.m_invDirection = inverse;
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast(*static_cast<const Tree*>(treePtr), ray, wrq);
    return wrq.m_result;
}
template unsigned int hkcdAabbTree_castRay<hkcdStaticTree::DefaultTreeStorage6>(
    const void*, const hkVector4f&, const hkVector4f&, hkcdAabbTreeQueries::RaycastCollector*);
}   // namespace f4m_141f3f300

// @f4 0x141f3f3c0
// hkcdAabbTree_castSphere<hkcdStaticTree::DefaultTreeStorage6>   hkcdaabbtreeinternals.h:64
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f3f3d0 {
namespace hkMath
{
extern "C" __declspec(align(16)) const int32_t hkMath_hkSse_floatTwo[4];
}
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo

namespace hkcdDynamicTree
{

}
namespace hkcdStaticTree
{
class DefaultTreeStorage6;
}

namespace hkcdAabbTreeQueries
{
class RaycastCollector;  // src: PC_PDB_2019
}

// src: PC_PDB_2019
struct hkcdRay
{
    hkVector4f m_origin;  // src: reasoned from the ray endpoints
    hkVector4f m_direction;  // src: reasoned from the endpoint difference
    hkVector4f m_invDirection;  // src: reasoned from the reciprocal direction

    // src: PC_PDB_2019 0x140027460
    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction);
};

namespace hkcdTreeQueriesStacks
{
struct Dynamic;  // src: PC_PDB_2019
}

// src: PC_PDB_2019
template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;  // src: reasoned from the collector argument
    unsigned int m_numHits;  // src: reasoned from the returned hit count

    explicit WrappedRaycastQuery(hkcdAabbTreeQueries::RaycastCollector* collector)
    {
        m_numHits = 0;
        m_collector = collector;
    }
};

// src: PC_PDB_2019
template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    // src: PC_PDB_2019 0x141f390e0
    template <class Tree, class Query>
    static hkSimdFloat32 sphereCast(const Tree& tree, const hkcdRay& ray,
                                   const hkSimdFloat32& radius, Query& query);
};

extern "C" const hkSimdFloat32 DAT_143828480;

inline void hkcdRay::setEndPoints(const hkVector4f& start, const hkVector4f& end,
                                  const hkSimdFloat32& fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    direction.setW(fraction);
    direction.zeroIfTrue(direction.equalZero());

    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_origin = start;
    m_direction = direction;
    m_invDirection = inverse;
}

template <class Tree>
unsigned int hkcdAabbTree_castSphere(const void* treePtr, const hkVector4f& start, const hkVector4f& end,
                                    const hkSimdFloat32& radius, hkcdAabbTreeQueries::RaycastCollector* collector);

// src: PC_PDB_2019 0x141f38110
template <>
unsigned int hkcdAabbTree_castSphere<hkcdStaticTree::DefaultTreeStorage6>(
    const void* treePtr, const hkVector4f& start, const hkVector4f& end,
    const hkSimdFloat32& radius, hkcdAabbTreeQueries::RaycastCollector* collector)
{
    typedef hkcdStaticTree::DefaultTreeStorage6 Tree;
    WrappedRaycastQuery<Tree> wrq(collector);
    hkcdRay ray;
    ray.setEndPoints(start, end, DAT_143828480);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::sphereCast(
        *static_cast<const Tree*>(treePtr), ray, radius, wrq);
    return wrq.m_numHits;
}
}   // namespace f4m_141f3f3d0
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f3f4a0
// hkcdAabbTree_getAllPairs<hkcdStaticTree::DefaultTreeStorage6>   hkcdaabbtreeinternals.h:235
namespace f4m_141f3f4b0 {
void hkcdTreeQueries_allPairs(void* owner, void* value, void* valuePtr);

void hkcdAabbTree_getAllPairs_f(void* owner, void* value, void* third)
{
    void* saved = owner;
    saved = third;
    hkcdTreeQueries_allPairs(owner, value, &saved);
}
}   // namespace f4m_141f3f4b0

// @f4 0x141f3f4c0
// hkcdAabbTree_getAllPairs<hkcdStaticTree::DefaultTreeStorage6>   hkcdaabbtreeinternals.h:223
namespace f4m_141f3f4d0 {
// src: PC_PDB_2019 0x141f3f4d0
// hkcdAabbTree_getAllPairs
// Wraps the collector in the query object the tree query expects and hands the whole
// tree to the all-pairs traversal.

namespace hkcdStaticTree
{
    class DefaultTreeStorage6;
}

namespace hkcdAabbTreeQueries
{
    class AllPairsCollector;
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
}

template <typename TREE>
struct WrappedAllPairsQuery
{
    WrappedAllPairsQuery(hkcdAabbTreeQueries::AllPairsCollector* collector) : m_collector(collector) {}

    hkcdAabbTreeQueries::AllPairsCollector* m_collector;   // 0x00
};

template <typename STACK, int N_STACK_SIZE, int N_SIMD>
class hkcdTreeQueries
{
public:
    template <typename TREE, typename QUERY>
    static void allPairs(TREE const& tree, QUERY& query);
};

template <typename TREE>
void hkcdAabbTree_getAllPairs(void const* treePtr, hkcdAabbTreeQueries::AllPairsCollector* collector)
{
    TREE const& tree = *static_cast<TREE const*>(treePtr);
    WrappedAllPairsQuery<TREE> query(collector);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::allPairs(tree, query);
}

template void hkcdAabbTree_getAllPairs<hkcdStaticTree::DefaultTreeStorage6>(void const* treePtr, hkcdAabbTreeQueries::AllPairsCollector* collector);
}   // namespace f4m_141f3f4d0

// @f4 0x141f3f4e0
// hkcdAabbTree_getClosestPoint<hkcdStaticTree::DefaultTreeStorage6>   hkcdaabbtreeinternals.h:188
namespace f4m_141f3f4f0 {
class hkSimdFloat32
{
public:
    __m128 m_real;

    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 r) : m_real(r) {}

    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& other) const {
        return hkSimdFloat32(_mm_mul_ps(m_real, other.m_real));
    }
};

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void operator=(const hkVector4f& other) {
        m_quad = other.m_quad;
    }

    __forceinline void setW(const hkSimdFloat32& w) {
        __m128 unpck = _mm_unpackhi_ps(m_quad, w.m_real);
        m_quad = _mm_shuffle_ps(m_quad, unpck, 0xc4);
    }
};

namespace hkcdAabbTreeQueries {
    class ClosestPointCollector {
    public:
        virtual ~ClosestPointCollector();
    };
}

namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}

namespace hkcdTreeQueriesStacks {
    struct Dynamic {};
}

template <typename TreeStorage>
struct WrappedClosestPointQuery
{
    unsigned int m_closestKey;
    hkVector4f m_closestPoint;
    hkcdAabbTreeQueries::ClosestPointCollector* m_collector;

    __forceinline WrappedClosestPointQuery(hkcdAabbTreeQueries::ClosestPointCollector* collector)
        : m_closestKey(0xffffffff), m_collector(collector)
    {
    }
};

template <typename Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <typename TreeStorage, typename Query>
    static hkSimdFloat32 closest(
        const TreeStorage& tree,
        const hkVector4f& point,
        Query& query,
        const hkSimdFloat32& maxDistanceSquared);
};

// src: PC_PDB_2019 0x141f3f4f0
template <typename TreeStorage>
unsigned int hkcdAabbTree_getClosestPoint(
    void const* treePtr,
    hkVector4f const& point,
    hkSimdFloat32 const& maxDistance,
    hkcdAabbTreeQueries::ClosestPointCollector* collector,
    hkVector4f& closestPointOut)
{
    WrappedClosestPointQuery<TreeStorage> query(collector);
    query.m_closestPoint = point;
    hkSimdFloat32 distanceSquared = maxDistance * maxDistance;
    query.m_closestPoint.setW(distanceSquared);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        *reinterpret_cast<TreeStorage const*>(treePtr),
        point,
        query,
        distanceSquared);

    closestPointOut = query.m_closestPoint;
    return query.m_closestKey;
}

template unsigned int hkcdAabbTree_getClosestPoint<hkcdStaticTree::DefaultTreeStorage6>(
    void const* treePtr,
    hkVector4f const& point,
    hkSimdFloat32 const& maxDistance,
    hkcdAabbTreeQueries::ClosestPointCollector* collector,
    hkVector4f& closestPointOut);
}   // namespace f4m_141f3f4f0

// @f4 0x141f3f550
// hkcdAabbTree_queryAabb<hkcdStaticTree::DefaultTreeStorage6>   hkcdaabbtreeinternals.h:94
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141f3f560 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[16*4]; }

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline explicit hkLocalArray(int capacity) throw()
        : hkArray<T>(), m_initialCapacity(capacity)
    {
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray() throw()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data)
            this->m_size = 0;
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, bytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdAabbTreeQueries {
    class AabbCollector {
    public:
        virtual ~AabbCollector();
    };
}

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    class Tree {
    public:
        struct Slot {
            hkUint32 m_data[12];
        };
    };
    class DefaultTreeStorage6 {
    public:
        typedef Tree<DynamicStorage6>::Slot NodeHandle;
    };
}

template <class TREE>
struct WrappedAabbQuery {
    hkcdAabbTreeQueries::AabbCollector* m_collector;
    __forceinline explicit WrappedAabbQuery(hkcdAabbTreeQueries::AabbCollector* collector) : m_collector(collector) {}
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() throw() : m_stack(N) {}
        __forceinline ~Dynamic() throw() {}
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        QUERY* m_query;
        int m_earlyOut;
        hkAabb m_aabb;

        __forceinline AabbOverlapsWithEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query), m_earlyOut(1)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper) throw();

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsWithEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query) throw()
    {
        AabbOverlapsWithEarlyExitWrapper<QUERY> wrapper(aabb, query);
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }
};

template <class TREE>
void hkcdAabbTree_queryAabb(const void* treePtr, const hkAabb& aabb, hkcdAabbTreeQueries::AabbCollector* collector) throw();

// src: PC_PDB_2019 0x141f3f560
template <>
void hkcdAabbTree_queryAabb<hkcdStaticTree::DefaultTreeStorage6>(const void* treePtr, const hkAabb& aabb, hkcdAabbTreeQueries::AabbCollector* collector) throw()
{
    const hkcdStaticTree::DefaultTreeStorage6& tree = *static_cast<const hkcdStaticTree::DefaultTreeStorage6*>(treePtr);
    WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> waq(collector);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(tree, aabb, waq);
}
}   // namespace f4m_141f3f560
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141f3f6b0
// hkcdAabbTree_queryAabbHits<hkcdStaticTree::DefaultTreeStorage6>   hkcdaabbtreeinternals.h:135
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141f3f6c0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[16*4]; }

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline explicit hkLocalArray(int capacity) throw()
        : hkArray<T>(), m_initialCapacity(capacity)
    {
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray() throw()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data)
            this->m_size = 0;
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, bytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdAabbTreeQueries {
    class AabbCollector {
    public:
        virtual ~AabbCollector();
    };
}

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    class Tree {
    public:
        struct Slot {
            hkUint32 m_data[12];
        };
    };
    class DefaultTreeStorage6 {
    public:
        typedef Tree<DynamicStorage6>::Slot NodeHandle;
    };
}

template <class TREE>
struct WrappedAabbHitsQuery {
    hkArray<hkUint32, hkContainerTempAllocator>* m_hits;
    hkResult* m_result;
    __forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& result) : m_hits(&hits), m_result(&result) {}
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() throw() : m_stack(N) {}
        __forceinline ~Dynamic() throw() {}
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
        hkAabb m_aabb;

        __forceinline AabbOverlapsNoEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper) throw();

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsNoEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query) throw()
    {
        AabbOverlapsNoEarlyExitWrapper<QUERY> wrapper(aabb, query);
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }
};

template <class TREE>
hkResult hkcdAabbTree_queryAabbHits(const void* treePtr, const hkAabb& aabb, hkArray<hkUint32, hkContainerTempAllocator>& hits) throw();

// src: PC_PDB_2019 0x141f3f6c0
template <>
hkResult hkcdAabbTree_queryAabbHits<hkcdStaticTree::DefaultTreeStorage6>(const void* treePtr, const hkAabb& aabb, hkArray<hkUint32, hkContainerTempAllocator>& hits) throw()
{
    hkResult result = HK_SUCCESS;
    const hkcdStaticTree::DefaultTreeStorage6& tree = *static_cast<const hkcdStaticTree::DefaultTreeStorage6*>(treePtr);
    WrappedAabbHitsQuery<hkcdStaticTree::DefaultTreeStorage6> wahq(hits, result);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNoEarlyExit(tree, aabb, wahq);
    return result;
}
}   // namespace f4m_141f3f6c0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141f3f8c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >::processChildren<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::Tre   hkcdtreequeriesinternals.inl:799
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3f8d0 {
// twin propagate: copied from matched 0x141f3e4e0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f3e4e0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141f3e4e0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTreeStorage6@hkcdStaticTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> >,class hkcdStaticTree::DefaultTreeStorage6>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f3e4d0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdStaticAabbTree.obj  (module hkcdStaticAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/StaticTree/hkcdStaticAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      18 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
struct hkcdRay;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
struct hkcdTreeQueriesStacks;
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:16  (size 0x1)
class hkcdAabbTreeQueries
{
public:
    class RaycastCollector;
    // Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:22  (size 0x8)
    class RaycastCollector
    {
    public:
        virtual ~RaycastCollector();   // the vptr at 0 (declared only)
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:27  (size 0x10)
template<> struct WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:247  (size 0x6)
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:101  (size 0x10)
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 6 ? 1 : -1];
typedef char hkl_off6_m_hiData[offsetof(hkl_t6, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off6_m_loData[offsetof(hkl_t6, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 3 ? 1 : -1];
typedef char hkl_off7_m_xyz[offsetof(hkl_t7, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_nodes[offsetof(hkl_t8, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 48 ? 1 : -1];
typedef char hkl_off9_m_domain[offsetof(hkl_t9, m_domain) == 16 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_collector[offsetof(hkl_t10, m_collector) == 0 ? 1 : -1];
typedef char hkl_off10_m_hasHit[offsetof(hkl_t10, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 80 ? 1 : -1];
typedef char hkl_off13_m_ray[offsetof(hkl_t13, m_ray) == 16 ? 1 : -1];
typedef char hkl_off13_m_selectResult[offsetof(hkl_t13, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 8 ? 1 : -1];
typedef hkcdRay hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 48 ? 1 : -1];
typedef char hkl_off15_m_origin[offsetof(hkl_t15, m_origin) == 0 ? 1 : -1];
typedef char hkl_off15_m_direction[offsetof(hkl_t15, m_direction) == 16 ? 1 : -1];
typedef char hkl_off15_m_invDirection[offsetof(hkl_t15, m_invDirection) == 32 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 64 ? 1 : -1];
typedef char hkl_off16_m_node[offsetof(hkl_t16, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_aabb[offsetof(hkl_t17, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off17_m_index[offsetof(hkl_t17, m_index) == 32 ? 1 : -1];
// src: Havok 2014 SDK hkcdIntersectRayAabb.inl (hkcdRayDirectionAabbIntersect, hkcdIntersectRayAabb)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkVector4 dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4 dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4 dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4 dFar;   dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdReal fraction = *fractionInOut;

    hkSimdReal nearMax = dNear.horizontalMax<3>();
    hkSimdReal farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, (hkSimdReal::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > RayCastQ;

// src: PC_PDB_2019 0x141f3e4e0
int hkcdTreeQueries_RayCastWrapper_processChildren(RayCastQ& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f3f8d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3f9f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >::processChildren<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::   hkcdtreequeriesinternals.inl:1019
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3fa00 {
// src: PC_PDB_2019 0x141f3fa00
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTreeStorage6>>::processChildren: the ray cast
// against both child AABBs expanded by the sphere radius (bit i of the result: child i hit; when both are hit,
// remember which one is nearer).
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    __forceinline const hkSimdReal getFraction() const { return m_direction.getComponent<3>(); }

    hkVector4 m_origin;
    hkVector4 m_direction;     // .w = the hit fraction limit
    hkVector4 m_invDirection;
};

// Private stand-in: the ray-vs-AABB slab test, split so the caller clamps the exits at the ray fraction
// (entry fraction clamped at 0; the exit slabs are returned).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

// Private stand-in: the wrapped raycast query (not read here).
template <typename TREE>
struct WrappedRaycastQuery
{
    void* m_impl;
};

// Private stand-in for the body of SphereCastWrapper::processChildren.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdSphereCastProcessChildrenStandIn(WRAPPER& w, const NODE_CONTEXT* children)
{
    hkAabb aabbs[2];
    aabbs[0] = children[0].m_aabb;
    aabbs[1] = children[1].m_aabb;
    aabbs[0].m_min.sub(w.m_radius);
    aabbs[0].m_max.add(w.m_radius);
    aabbs[1].m_min.sub(w.m_radius);
    aabbs[1].m_max.add(w.m_radius);
    const hkSimdReal& earlyOut = w.m_ray.getFraction();
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, aabbs[0], entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, aabbs[1], entry1, tMax1);
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
        w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct SphereCastWrapper : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children);

        hkcdRay m_ray;
        hkVector4 m_radius;
        int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > SphereCastW;
typedef hkcdStaticTree::DefaultTreeStorage6::NodeContext NodeContextT;

template <>
template <>
template <>
int SphereCastW::processChildren<hkcdStaticTree::DefaultTreeStorage6, NodeContextT>(const NodeContextT* children)
{
    return hkcdSphereCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_141f3fa00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3fb50
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdStaticTree::DefaultTreeSt   hkcdstatictree.inl:300
namespace f4m_141f3fb60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Node
{
    uint8_t unknown000[3];
    uint8_t value3;
    uint16_t value4;
};

struct Tree
{
    virtual void unknown000();
    virtual uint32_t unknown008(uint32_t key);
};

struct NodeHolder
{
    Tree* unknown000;
};

struct Query
{
    uint8_t unknown000[0x30];
    Node* unknown030;
};

struct Wrapper
{
    NodeHolder* unknown000;
    uint32_t active;
};

void hkcdStaticTree_Tree_processLeaf(Tree* tree, Wrapper* wrapper, Query* query)
{
    if (wrapper->active != 0)
    {
        NodeHolder* holder = wrapper->unknown000;
        Node* node = query->unknown030;
        uint32_t key = ((uint32_t)node->value3 << 16) | node->value4;
        if (holder->unknown000->unknown008(key) != 0)
        {
            wrapper->active = 1;
            return;
        }
    }
    wrapper->active = 0;
}
}   // namespace f4m_141f3fb60

// @f4 0x141f3fbc0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > >   hkcdstatictree.inl:300
namespace f4m_141f3fbd0 {
struct Context_141f3fbd0;

struct Object_141f3fbd0 {
    virtual void unk00() = 0;
    virtual uint32_t unk08(uint32_t code, Context_141f3fbd0* context, float* saved) = 0;
};

struct Inner_141f3fbd0 {
    Object_141f3fbd0* object;    
    uint32_t flags;              
};

struct Tag_141f3fbd0 {
    uint8_t unk00[3];            
    uint8_t code;                
    uint16_t value;              
};

struct Context_141f3fbd0 {
    uint8_t unk00[0x30];         
    Tag_141f3fbd0* tag;          
};

struct Data_141f3fbd0 {
    Inner_141f3fbd0* inner;      
    uint8_t unk08[0x18];         
    __m128 vec;                  
};

uint32_t hkcdStaticTree_Tree_processLeaf_2(void* unused, Data_141f3fbd0* data, Context_141f3fbd0* context)
{
    __m128 vec = data->vec;
    Inner_141f3fbd0* inner = data->inner;
    Tag_141f3fbd0* tag = context->tag;
    Object_141f3fbd0* object = inner->object;
    __m128 saved = _mm_shuffle_ps(vec, vec, 0xff);
    float* savedPtr = saved.m128_f32;
    uint32_t code = ((uint32_t)tag->code << 16) | tag->value;
    uint32_t result = object->unk08(code, context, savedPtr);
    inner->flags |= result;
    __m128 current = data->vec;
    __m128 combined = _mm_unpackhi_ps(current, _mm_load_ps(savedPtr));
    data->vec = _mm_shuffle_ps(current, combined, 0xc4);
    return result;
}
}   // namespace f4m_141f3fbd0

// @f4 0x141f3fc20
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > >   hkcdstatictree.inl:300
namespace f4m_141f3fc30 {
struct hkSimdReal {
    __m128 m_quad;
};

struct hkVector4 {
    __m128 m_quad;

    hkSimdReal getW() const {
        hkSimdReal w;
        w.m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(3, 3, 3, 3));
        return w;
    }

    void setW(const hkSimdReal& w) {
        m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
    }
};

struct hkcdStaticTreeNode {
    uint8_t  m_pad[3];
    uint8_t  m_type;
    uint16_t m_index;
};

struct hkcdRayCastQuery {
    virtual uint32_t castA(uint32_t key, const void* data, hkSimdReal& radius) = 0;
    virtual uint32_t castB(uint32_t key, const void* data, hkSimdReal& radius) = 0;
};

struct hkcdQueryState {
    hkcdRayCastQuery* m_query;
    uint32_t          m_flags;
};

struct hkcdSphereCastWrapper {
    hkcdQueryState* m_state;
    uint64_t        m_handle;
    hkVector4       m_offset;
    hkVector4       m_sphere;
};

struct hkcdTreeStorage {
    uint64_t               m_data0;
    uint64_t               m_data1;
    uint64_t               m_data2;
    uint64_t               m_data3;
    uint64_t               m_data4;
    uint64_t               m_data5;
    hkcdStaticTreeNode*    m_node;
};

uint32_t hkcdStaticTree_Tree_processLeaf_3(void* tree, hkcdSphereCastWrapper* wrapper, hkcdTreeStorage* storage)
{
    (void)tree;
    hkcdQueryState* state = wrapper->m_state;
    hkcdRayCastQuery* query = state->m_query;
    hkSimdReal radius = wrapper->m_sphere.getW();
    uint32_t key = ((uint32_t)storage->m_node->m_type << 16) | storage->m_node->m_index;
    uint32_t result = query->castB(key, storage, radius);
    state->m_flags |= result;
    wrapper->m_sphere.setW(radius);
    return result;
}
}   // namespace f4m_141f3fc30

// @f4 0x141f3fc90
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> >::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::Dynamic   hkcdtreequeriesinternals.inl:539
namespace f4m_141f3fca0 {
struct Codec3Axis6
{
    uint8_t aUnk00[3];
    uint8_t ucHigh;
    uint16_t usLow;

    uint32_t getData() const
    {
        return (static_cast<uint32_t>(ucHigh) << 16) | usLow;
    }
};

struct NodeContext
{
    uint8_t aUnk00[0x30];
    const Codec3Axis6* m_node;
};

struct QueryImpl
{
    virtual void VFunc00();
    virtual int processLeaf(uint32_t auiData, const NodeContext& arLeaf);
};

struct WrappedAabbQuery
{
    QueryImpl* m_pQuery;

    int processLeaf(const NodeContext& arLeaf)
    {
        return m_pQuery->processLeaf(arLeaf.m_node->getData(), arLeaf);
    }
};

struct Wrapper
{
    WrappedAabbQuery* m_query;
    uint32_t m_continue;

    void hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf(const NodeContext& leaf);
};

// src: PC_PDB_2019 0x141f3fca0
void Wrapper::hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf(const NodeContext& leaf)
{
    if (m_continue && m_query->processLeaf(leaf))
        m_continue = 1u;
    else
        m_continue = 0u;
}
}   // namespace f4m_141f3fca0

// @f4 0x141f3fcf0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Node   hkcdtreequeriesinternals.inl:828
namespace f4m_141f3fd00 {
struct Arg2_141f3fd00;

struct Target_141f3fd00 {
    virtual void unk00() = 0;
    virtual uint32_t unk08(uint32_t value, Arg2_141f3fd00* arg, __m128* buffer) = 0;
};

struct Middle_141f3fd00 {
    Target_141f3fd00* target;               
    uint32_t flags;                         
};

struct Packed_141f3fd00 {
    uint8_t unk00;                          
    uint8_t unk01;                          
    uint8_t unk02;                          
    uint8_t alpha;                          
    uint16_t color;                         
};

struct Arg2_141f3fd00 {
    uint8_t unk00[0x30];                    
    Packed_141f3fd00* packed;               
};

struct Outer_141f3fd00 {
    Middle_141f3fd00* middle;               
    uint8_t unk08[0x20 - 0x08];             
    float values[4];                        
};

void hkcdTreeQueries_RayCastWrapper_processLeaf(Outer_141f3fd00* outer, Arg2_141f3fd00* arg2)
{
    Packed_141f3fd00* packed = arg2->packed;
    __m128 initial = _mm_load_ps(outer->values);
    Middle_141f3fd00* middle = outer->middle;
    Target_141f3fd00* target = middle->target;
    __m128 broadcast = _mm_shuffle_ps(initial, initial, 0xff);
    __m128 buffer = broadcast;

    uint32_t value = ((uint32_t)packed->alpha << 16) | packed->color;
    uint32_t result = target->unk08(value, arg2, &buffer);
    middle->flags |= result;

    __m128 original = _mm_load_ps(outer->values);
    __m128 high = _mm_unpackhi_ps(original, buffer);
    __m128 updated = _mm_shuffle_ps(original, high, 0xc4);
    _mm_store_ps(outer->values, updated);
}
}   // namespace f4m_141f3fd00

// @f4 0x141f3fd60
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::N   hkcdtreequeriesinternals.inl:1050
namespace f4m_141f3fd70 {
// src: PC_PDB_2019 0x141f3fd70
// Passes the leaf to the raycast collector with the ray's current fraction (direction.w), then writes the
// (possibly shortened) fraction back into direction.w.
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree {
struct Codec3Axis6
{
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned short m_loData;
    unsigned int getData() const { return (m_hiData << 16) | m_loData; }
};
class DynamicStorage6;
class DefaultTreeStorage6;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        char pad[0x10];
        const Codec3Axis6* m_node; // 0x30
        unsigned int m_index;
    };
};
}

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_data; };
struct DynamicStorage32;
struct DefaultTree48Storage;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

namespace hkcdAabbTreeQueries {
class RaycastCollector
{
public:
    virtual ~RaycastCollector();
    virtual unsigned int processLeaf(unsigned int leafKey, const hkAabb& leafAabb, hkSimdFloat32& closestHitFractionInOut) = 0;
};
}

template <class S> struct WrappedRaycastQuery
{
    void processLeaf(const typename hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius, bool enabled = true)
    {
        if (!enabled)
            return;
        hkSimdFloat32 fraction;
        fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
        m_hasHit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
        __m128 d = ray.m_direction.m_quad;
        ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
    }
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};


namespace hkcdTreeQueriesStacks { struct Dynamic; }

template <class STACK, int N, int M> struct hkcdTreeQueries
{
    template <class QUERY> struct SphereCastWrapper
    {
        template <class NODE> void processLeaf(const NODE& leaf) { m_query->processLeaf(leaf, m_ray, m_radius); }
        QUERY* m_query;
        char pad[8];
        hkcdRay m_ray;           // 0x10
        hkSimdFloat32 m_radius;  // 0x40
        int m_selectResult;      // 0x50
    };
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext&);
}   // namespace f4m_141f3fd70

// @f4 0x141f3fde0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
namespace f4m_141f3fdf0 {
struct hkAabb { float m_min[4]; float m_max[4]; };
namespace hkcdStaticTree {
struct Codec3Axis6 {
    int getIndex() const { return (m_hiData << 16) | m_loData; }
    uint8_t m_xyz[3];    // 0
    uint8_t m_hiData;    // 3
    uint16_t m_loData;   // 4
};
class DefaultTreeStorage6 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class DynamicStorage6 {};
template <class S>
class Tree {
public:
    struct Slot { const void* m_node; int m_index; };
    struct NodeContext {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        const Codec3Axis6* m_node;   // 30
        uint64_t unk38;
    };
};
}
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;
class hkcdLeafCollector {
public:
    virtual ~hkcdLeafCollector();
    virtual int processLeaf(int leafIndex, const NodeContext6& context) = 0;   // 08
};
template <class TREE>
struct WrappedAabbQuery {
    int processLeaf(const NodeContext6& context) { return m_collector->processLeaf(context.m_node->getIndex(), context); }
    hkcdLeafCollector* m_collector;
};
namespace hkcdTreeQueriesStacks {
template <int N, class T>
struct Dynamic { uint64_t m_stack[4]; };
}
template <template <int, class> class STACK, int N, int M>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        QUERY* m_query;          // 00
        unsigned int m_continue; // 08
        hkAabb m_aabb;           // 10
    };
    template <class Q, int I>
    struct UnaryTrampoline {
        template <class TREE, class STACKT, class QUERY>
        static void processLeaf(const TREE& tree, STACKT&, QUERY& query, const NodeContext6& context);
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TQ;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> TQStack;
typedef TQ::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> > TQWrapper;

// src: PC_PDB_2019 0x141f3fdf0
template <>
template <>
template <>
void TQ::UnaryTrampoline<TQ, 0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6, TQStack, TQWrapper>(const hkcdStaticTree::DefaultTreeStorage6& tree, TQStack&, TQWrapper& query, const NodeContext6& context) {
    query.m_continue = query.m_continue && query.m_query->processLeaf(context);
}
}   // namespace f4m_141f3fdf0

// @f4 0x141f3fe50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
namespace f4m_141f3fe60 {
// src: PC_PDB_2019 0x141f3fe60

struct Codec3Axis6 {
    uint8_t pad[3];
    uint8_t m_keyHi;
    uint16_t m_keyLo;
};

struct Ray {
    __m128 m_from;
    __m128 m_direction;
    __m128 m_invDirection;
};

namespace hkcdStaticTree {
    class DynamicStorage6;

    template <typename Storage>
    class Tree {
    public:
        struct Slot {};
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

struct ICastQuery {
    virtual ~ICastQuery();
    virtual int castRay(unsigned int primitiveKey, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context, __m128& hitFraction) = 0;
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename Slot>
    struct Dynamic {
        char m_stack[32];
    };
}

template <typename TreeStorage>
struct WrappedRaycastQuery {
    ICastQuery* m_castQuery;
    int m_result;

    __forceinline void processLeaf(const typename TreeStorage::NodeContext& context, Ray& ray) {
        __m128 fraction = _mm_shuffle_ps(ray.m_direction, ray.m_direction, 0xff);
        const Codec3Axis6* node = context.m_node;
        unsigned int primitiveKey = ((unsigned int)node->m_keyHi << 16) | node->m_keyLo;
        m_result |= m_castQuery->castRay(primitiveKey, context, fraction);
        __m128 unpck = _mm_unpackhi_ps(ray.m_direction, fraction);
        ray.m_direction = _mm_shuffle_ps(ray.m_direction, unpck, 0xc4);
    }
};

template <template <int, typename> class Stack, int Capacity, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct RayCastWrapper {
        Query* m_query;
        char pad[8];
        Ray m_ray;
        int m_selectResult;

        template <typename Context>
        __forceinline void processLeaf(const Context& context) {
            m_query->processLeaf(context, m_ray);
        }
    };

    template <typename TreeQueries, int IntParam>
    struct UnaryTrampoline {
        template <typename Tree, typename StackType, typename Query>
        static void processLeaf(const Tree& tree, StackType& stack, Query& query, const typename Tree::NodeContext& context) {
            query.processLeaf(context);
        }
    };
};

typedef hkcdStaticTree::DefaultTreeStorage6 TreeType;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > QueryType;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext ContextType;

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<TreeType, StackType, QueryType>(const TreeType&, StackType&, QueryType&, const ContextType&);
}   // namespace f4m_141f3fe60

// @f4 0x141f3fec0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
namespace f4m_141f3fed0 {
// src: PC_PDB_2019 0x141f3fed0

namespace hkcdStaticTree {
    struct Codec3Axis6 {
        uint8_t pad[3];
        uint8_t m_keyHi;
        uint16_t m_keyLo;
    };

    class DynamicStorage6;

    template <typename Storage>
    class Tree {
    public:
        struct Slot {};
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        char pad[32];
    };
}

struct IQueryTarget {
    virtual ~IQueryTarget();
    virtual int processLeaf(unsigned int primitiveKey, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context, __m128* fraction);
};

template <typename Tree>
struct WrappedRaycastQuery {
    IQueryTarget* m_target;
    int m_hasHit;
};

struct hkVector4f {
    __m128 m_quad;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    char pad[16];
};

template <template <int, typename> class StackPolicy, int N, int M>
struct hkcdTreeQueries {
    template <typename Child>
    struct BaseWrapper {
        Child* m_query;
        char pad[8];
    };

    template <typename Child>
    struct SphereCastWrapper : public BaseWrapper<Child> {
        hkcdRay m_ray;
        char pad2[32];
    };

    template <typename Impl, int Mode>
    struct UnaryTrampoline {
        template <typename Tree, typename Stack, typename Query>
        static void processLeaf(const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context);
    };
};

template <template <int, typename> class StackPolicy, int N, int M>
template <typename Impl, int Mode>
template <typename Tree, typename Stack, typename Query>
void hkcdTreeQueries<StackPolicy, N, M>::UnaryTrampoline<Impl, Mode>::processLeaf(
    const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context)
{
    WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>* q = query.m_query;
    IQueryTarget* target = q->m_target;
    __m128 hitFraction = _mm_shuffle_ps(query.m_ray.m_direction.m_quad, query.m_ray.m_direction.m_quad, 0xff);
    unsigned int primitiveKey = ((unsigned int)context.m_node->m_keyHi << 16) | context.m_node->m_keyLo;
    int hit = target->processLeaf(primitiveKey, context, &hitFraction);
    q->m_hasHit |= hit;
    __m128 unpck = _mm_unpackhi_ps(query.m_ray.m_direction.m_quad, hitFraction);
    query.m_ray.m_direction.m_quad = _mm_shuffle_ps(query.m_ray.m_direction.m_quad, unpck, 0xc4);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef Queries::UnaryTrampoline<Queries, 0> Trampoline;
typedef hkcdStaticTree::DefaultTreeStorage6 TreeType;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackType;
typedef Queries::SphereCastWrapper<WrappedRaycastQuery<TreeType> > QueryType;

template void Trampoline::processLeaf<TreeType, StackType, QueryType>(
    const TreeType&, StackType&, QueryType&, const TreeType::NodeContext&);
}   // namespace f4m_141f3fed0

// @f4 0x141f3ff30
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AllPairsWrapper<WrappedAllPairsQuery<hkcdStaticTree::DefaultTreeStorage6> >::processLeaves<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::   hkcdtreequeriesinternals.inl:1265
namespace f4m_141f3ff40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct NodeContext
{
    uint8_t unknown000[3];
    uint8_t unknown003;
    uint16_t unknown004;
};

struct Stack
{
    uint8_t unknown000[0x30];
    NodeContext* unknown030;
};

struct Query
{
    uint8_t unknown000[0x30];
    NodeContext* unknown030;
};

struct VObject
{
    virtual void unknown000() = 0;
    virtual void unknown008(uint32_t stackValue, Stack* stack, uint32_t queryValue, Query* query) = 0;
};

struct Owner
{
    VObject* unknown000;
};

struct Wrapper
{
    Owner* unknown000;
};

void hkcdTreeQueries_AllPairsWrapper_processLeaves(Wrapper* object, Stack* stack, Query* query)
{
    NodeContext* stackContext = stack->unknown030;
    NodeContext* queryContext = query->unknown030;
    Owner* owner = object->unknown000;
    VObject* vobject = owner->unknown000;
    uint32_t queryValue = (uint32_t)queryContext->unknown003 << 0x10 | queryContext->unknown004;
    uint32_t stackValue = (uint32_t)stackContext->unknown003 << 0x10 | stackContext->unknown004;
    vobject->unknown008(stackValue, stack, queryValue, query);
}
}   // namespace f4m_141f3ff40

// @f4 0x141f3ff90
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BinaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0,0>::processLeaves<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::Defa   hkcdtreequeriesinternals.inl:378
namespace f4m_141f3ffa0 {
struct Payload_141f3ffa0
{
    uint8_t unk00;                  
    uint8_t unk01;                  
    uint8_t unk02;                  
    uint8_t unk03;                  
    uint16_t unk04;                 
};

struct Holder_141f3ffa0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    Payload_141f3ffa0* payload;     
};

struct TargetObject_141f3ffa0
{
    virtual void unk00() = 0;
    virtual void unk08(int first, Holder_141f3ffa0* second, int third, Holder_141f3ffa0* fourth) = 0;
};

struct Handle_141f3ffa0
{
    TargetObject_141f3ffa0* target; 
};

void hkcdTreeQueries_BinaryTrampoline_processLeaves(uint64_t unused0, uint64_t unused1, uint64_t unused2, uint64_t unused3,
                   Handle_141f3ffa0** handle, Holder_141f3ffa0* second,
                   Holder_141f3ffa0* fourth)
{
    TargetObject_141f3ffa0* obj = (*handle)->target;
    int first = (uint32_t)second->payload->unk03 << 16 | second->payload->unk04;
    int third = (uint32_t)fourth->payload->unk03 << 16 | fourth->payload->unk04;
    obj->unk08(first, second, third, fourth);
}
}   // namespace f4m_141f3ffa0

// @f4 0x141f401d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::rayCast<hkcdStaticTree::DefaultTreeStorage6,WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >   hkcdtreequeries.inl:322
namespace f4m_141f401e0 {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct SimdFloat_141f401e0 {
    float v[4];                       
};

struct RayData_141f401e0 {
    SimdFloat_141f401e0 origin;       
    SimdFloat_141f401e0 direction;    
    SimdFloat_141f401e0 extra;        
};

struct LifoAllocator_141f401e0 {
    uint8_t unk00[0x10];              
    int32_t slabSize;                 
    uint8_t unk14[4];                 
    uint8_t* stackTop;                
    uint8_t* stackEnd;                
    void* lastBlock;                  
};

void* hkLifoAllocator_allocateFromNewSlab(LifoAllocator_141f401e0* allocator, int32_t size);
void hkLifoAllocator_slowBlockFree(LifoAllocator_141f401e0* allocator, void* ptr, int32_t size);

struct QueryStack_141f401e0 {
    void* base;                       
    uint32_t count;                   
    int32_t flags;                    
    void* current;                    
    int32_t capacity;                 
};

struct WrappedQuery_141f401e0 {
    void* callback;                   
    uint8_t unk08[8];                 
    RayData_141f401e0 ray;            
    int32_t result;                   
};

void hkcdTreeQueries_unary_3(void* tree, QueryStack_141f401e0* stack, WrappedQuery_141f401e0* query);

struct VTable_141f401e0 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void (*unk20)(void* self, void* buffer, int32_t byteCount); 
};

struct HitProcessor_141f401e0 {
    VTable_141f401e0* vtable;         
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

SimdFloat_141f401e0* hkcdTreeQueries_rayCast(SimdFloat_141f401e0* output, void* tree,
                                   const RayData_141f401e0* ray, void* callback)
{
    QueryStack_141f401e0 stack;
    WrappedQuery_141f401e0 query;

    query.callback = callback;
    query.result = -1;
    stack.flags = 0x80000000;
    _mm_store_ps(query.ray.origin.v, _mm_load_ps(ray->origin.v));
    _mm_store_ps(query.ray.direction.v, _mm_load_ps(ray->direction.v));
    stack.base = 0;
    stack.count = 0;
    stack.capacity = 0x40;
    _mm_store_ps(query.ray.extra.v, _mm_load_ps(ray->extra.v));

    LifoAllocator_141f401e0* allocator =
        (LifoAllocator_141f401e0*)TlsGetValue((*reinterpret_cast<uint32_t*>(&hkMemoryRouter_s_memoryRouter)));
    uint8_t* top = allocator->stackTop;
    uint8_t* newTop = top + 0xc00;
    if (allocator->slabSize < 0xc00 || newTop > allocator->stackEnd)
        top = (uint8_t*)hkLifoAllocator_allocateFromNewSlab(allocator, 0xc00);
    else
        allocator->stackTop = newTop;
    stack.base = top;
    stack.current = top;
    stack.flags = 0x80000040;

    hkcdTreeQueries_unary_3(tree, &stack, &query);

    uint32_t count = stack.count;
    void* current = stack.current;
    if (current == stack.base)
        count = 0;
    stack.count = count;

    int32_t freeSize = (stack.capacity * 48 + 127) & ~127;
    LifoAllocator_141f401e0* allocator2 =
        (LifoAllocator_141f401e0*)TlsGetValue((*reinterpret_cast<uint32_t*>(&hkMemoryRouter_s_memoryRouter)));
    int32_t alignedSize = (freeSize + 15) & ~15;
    if (freeSize <= allocator2->slabSize &&
        (uint8_t*)current + alignedSize == allocator2->stackTop &&
        allocator2->lastBlock != current)
        allocator2->stackTop = (uint8_t*)current;
    else
        hkLifoAllocator_slowBlockFree(allocator2, current, alignedSize);

    int32_t flags = stack.flags;
    stack.count = 0;
    if (flags >= 0) {
        int32_t index = flags & 0x3fffffff;
        (*reinterpret_cast<HitProcessor_141f401e0*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20(reinterpret_cast<HitProcessor_141f401e0*>(&hkContainerHeapAllocator_s_alloc), stack.base, index * 48);
    }

    __m128 d = _mm_load_ps(query.ray.direction.v);
    _mm_store_ps(output->v, _mm_shuffle_ps(d, d, _MM_SHUFFLE(3, 3, 3, 3)));
    return output;
}
}   // namespace f4m_141f401e0

// @f4 0x141f40350
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::rayCast<hkcdStaticTree::DefaultTreeStorage6,WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >   hkcdtreequeries.inl:333
namespace f4m_141f40360 {
namespace hkcdStaticTree { class DefaultTreeStorage6; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkcdRay& ray, Query& query);

    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkVector4f& from, const hkVector4f& to, Query& query,
                                 const hkSimdFloat32& fraction);
};

// src: PC_PDB_2019 0x141f40360
template <class Stack, int Capacity, int Flags>
template <class Tree, class Query>
hkSimdFloat32 hkcdTreeQueries<Stack, Capacity, Flags>::rayCast(const Tree& tree, const hkVector4f& from,
                                                               const hkVector4f& to, Query& query,
                                                               const hkSimdFloat32& fraction)
{
    hkcdRay ray;
    hkVector4f direction;
    direction.setSub(to, from);
    direction.setW(fraction);
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_origin = from;
    ray.m_direction = direction;
    ray.m_invDirection = inverse;
    return rayCast(tree, ray, query);
}

template hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast<
    hkcdStaticTree::DefaultTreeStorage6, WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >(
    const hkcdStaticTree::DefaultTreeStorage6&, const hkVector4f&, const hkVector4f&,
    WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>&, const hkSimdFloat32&);
}   // namespace f4m_141f40360

// @f4 0x141f40440
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::sphereCast<hkcdStaticTree::DefaultTreeStorage6,WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >   hkcdtreequeries.inl:381
namespace f4m_141f40450 {
struct hkMemoryAllocator_141f40450 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_4(const void* tree, void* stack, void* wrapper);
}

struct Elem_141f40450 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141f40450 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f40450 {
    Elem_141f40450* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f40450* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f40450(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f40450* lifo = static_cast<hkLifoAllocator_141f40450*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f40450))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f40450* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f40450*>(cur);
        } else {
            mem = static_cast<Elem_141f40450*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f40450() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f40450* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f40450))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f40450* lifo = static_cast<hkLifoAllocator_141f40450*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f40450*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f40450)));
        }
    }
};

struct Ray_141f40450 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct hkSimdFloat32_141f40450 {
    __m128 m_real;
};

struct Wrapper_141f40450 {
    void* collector;
    uint64_t pad08;
    Ray_141f40450 ray;
    __m128 v3;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: reasoned name
hkSimdFloat32_141f40450 hkcdTreeQueries_rayCast_141f40450(const void* tree, const Ray_141f40450& ray, const __m128& v3, void* collector) {
    Wrapper_141f40450 w;
    w.collector = collector;
    w.ray = ray;
    w.v3 = v3;
    w.pad50 = 0xffffffffu;
    {
        hkLocalArray_141f40450 stack(0x40);
        hkcdTreeQueries_unary_4(tree, &stack, &w);
    }
    hkSimdFloat32_141f40450 res;
    res.m_real = _mm_shuffle_ps(w.ray.v1, w.ray.v1, _MM_SHUFFLE(3, 3, 3, 3));
    return res;
}
}   // namespace f4m_141f40450

// @f4 0x141f405d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<WrappedAabbHitsQuer   hkcdtreequeries.inl:84
namespace f4m_141f405e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f405e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f405e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f405e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f405e0 { uint8_t data[48]; };

struct DynamicStack_141f405e0 {
    Slot_141f405e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f405e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f405e0(int32_t cap);
    __forceinline ~DynamicStack_141f405e0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f405e0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f405e0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f405e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f405e0(hkLifoAllocator_141f405e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f405e0(hkLifoAllocator_141f405e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f405e0::DynamicStack_141f405e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f405e0* alloc = (hkLifoAllocator_141f405e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f405e0) + 0x7f) & ~0x7f;
    Slot_141f405e0* p = (Slot_141f405e0*)FastBlockAlloc_141f405e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f405e0::~DynamicStack_141f405e0() {
    Slot_141f405e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f405e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f405e0* alloc = (hkLifoAllocator_141f405e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f405e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f405e0));
    }
}

extern "C" void hkcdTreeQueries_unary(const void* tree, DynamicStack_141f405e0& stack, void* query);

// src: PC_PDB_2019 0x141f405e0
void unary_141f405e0(const void* tree, void* query) {
    DynamicStack_141f405e0 stack(64);
    hkcdTreeQueries_unary(tree, stack, query);
}
}   // namespace f4m_141f405e0

// @f4 0x141f40700
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<   hkcdtreequeries.inl:84
namespace f4m_141f40710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f40710 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f40710 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f40710*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f40710 { uint8_t data[48]; };

struct DynamicStack_141f40710 {
    Slot_141f40710* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f40710* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f40710(int32_t cap);
    __forceinline ~DynamicStack_141f40710();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f40710 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f40710* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f40710* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f40710(hkLifoAllocator_141f40710* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f40710(hkLifoAllocator_141f40710* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f40710::DynamicStack_141f40710(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f40710* alloc = (hkLifoAllocator_141f40710*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f40710) + 0x7f) & ~0x7f;
    Slot_141f40710* p = (Slot_141f40710*)FastBlockAlloc_141f40710(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f40710::~DynamicStack_141f40710() {
    Slot_141f40710* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f40710) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f40710* alloc = (hkLifoAllocator_141f40710*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f40710(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f40710));
    }
}

extern "C" void hkcdTreeQueries_unary_2(const void* tree, DynamicStack_141f40710& stack, void* query);

// src: PC_PDB_2019 0x141f40710
void unary_141f40710(const void* tree, void* query) {
    DynamicStack_141f40710 stack(64);
    hkcdTreeQueries_unary_2(tree, stack, query);
}
}   // namespace f4m_141f40710

// @f4 0x141f40830
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<WrappedClosestPointQuery<h   hkcdtreequeries.inl:84
namespace f4m_141f40840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f40840 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f40840 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f40840*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f40840 { uint8_t data[48]; };

struct DynamicStack_141f40840 {
    Slot_141f40840* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f40840* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f40840(int32_t cap);
    __forceinline ~DynamicStack_141f40840();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f40840 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f40840* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f40840* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f40840(hkLifoAllocator_141f40840* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f40840(hkLifoAllocator_141f40840* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f40840::DynamicStack_141f40840(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f40840* alloc = (hkLifoAllocator_141f40840*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f40840) + 0x7f) & ~0x7f;
    Slot_141f40840* p = (Slot_141f40840*)FastBlockAlloc_141f40840(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f40840::~DynamicStack_141f40840() {
    Slot_141f40840* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f40840) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f40840* alloc = (hkLifoAllocator_141f40840*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f40840(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f40840));
    }
}

extern "C" void hkcdTreeQueries_unary_5(const void* tree, DynamicStack_141f40840& stack, void* query);

// src: PC_PDB_2019 0x141f40840
void unary_141f40840(const void* tree, void* query) {
    DynamicStack_141f40840 stack(64);
    hkcdTreeQueries_unary_5(tree, stack, query);
}
}   // namespace f4m_141f40840

// @f4 0x141f41de0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree:   hkcdtreequeries.inl:84
namespace f4m_141f41df0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f41df0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f41df0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f41df0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f41df0 { uint8_t data[48]; };

struct DynamicStack_141f41df0 {
    Slot_141f41df0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f41df0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f41df0(int32_t cap);
    __forceinline ~DynamicStack_141f41df0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f41df0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f41df0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f41df0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f41df0(hkLifoAllocator_141f41df0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f41df0(hkLifoAllocator_141f41df0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f41df0::DynamicStack_141f41df0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f41df0* alloc = (hkLifoAllocator_141f41df0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f41df0) + 0x7f) & ~0x7f;
    Slot_141f41df0* p = (Slot_141f41df0*)FastBlockAlloc_141f41df0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f41df0::~DynamicStack_141f41df0() {
    Slot_141f41df0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f41df0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f41df0* alloc = (hkLifoAllocator_141f41df0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f41df0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f41df0));
    }
}

extern "C" void hkcdTreeQueries_unary_3(const void* tree, DynamicStack_141f41df0& stack, void* query);

// src: PC_PDB_2019 0x141f41df0
void unary_141f41df0(const void* tree, void* query) {
    DynamicStack_141f41df0 stack(64);
    hkcdTreeQueries_unary_3(tree, stack, query);
}
}   // namespace f4m_141f41df0

// @f4 0x141f41f10
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTr   hkcdtreequeries.inl:84
namespace f4m_141f41f20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f41f20 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f41f20 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f41f20*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f41f20 { uint8_t data[48]; };

struct DynamicStack_141f41f20 {
    Slot_141f41f20* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f41f20* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f41f20(int32_t cap);
    __forceinline ~DynamicStack_141f41f20();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f41f20 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f41f20* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f41f20* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f41f20(hkLifoAllocator_141f41f20* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f41f20(hkLifoAllocator_141f41f20* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f41f20::DynamicStack_141f41f20(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f41f20* alloc = (hkLifoAllocator_141f41f20*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f41f20) + 0x7f) & ~0x7f;
    Slot_141f41f20* p = (Slot_141f41f20*)FastBlockAlloc_141f41f20(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f41f20::~DynamicStack_141f41f20() {
    Slot_141f41f20* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f41f20) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f41f20* alloc = (hkLifoAllocator_141f41f20*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f41f20(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f41f20));
    }
}

extern "C" void hkcdTreeQueries_unary_4(const void* tree, DynamicStack_141f41f20& stack, void* query);

// src: PC_PDB_2019 0x141f41f20
void unary_141f41f20(const void* tree, void* query) {
    DynamicStack_141f41f20 stack(64);
    hkcdTreeQueries_unary_4(tree, stack, query);
}
}   // namespace f4m_141f41f20

// @f4 0x141f420d0
// hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6> >::Dynamic<64,hkcdTreeQueries<   hkcdtreequeriesstacks.inl:61
namespace f4m_141f420e0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// src: PC_PDB_2019 0x1415d5050

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct LifoAlloc_1415d5050 {
    uint8_t pad00[0x10];
    int32_t m_elemCap;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(LifoAlloc_1415d5050* alloc, int32_t size);

struct Elem_1415d5050 {
    uint8_t data[0x60];
};

struct hkLocalArray_1415d5050 {
    Elem_1415d5050* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415d5050* m_localMemory;
    int32_t m_initialCapacity;
};

hkLocalArray_1415d5050* hkcdTreeQueriesStacks_Dynamic_ctor(hkLocalArray_1415d5050* self, int32_t capacity) {
    int32_t cap = (capacity > 0x40) ? capacity : 0x40;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    self->m_data = nullptr;
    self->m_size = 0;
    self->m_initialCapacity = cap;
    Elem_1415d5050* mem = nullptr;
    if (cap != 0) {
        auto* alloc = static_cast<LifoAlloc_1415d5050*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t bytes = (cap * 0x60 + 0x7f) & ~0x7f;
        uint8_t* cur = alloc->m_cur;
        uint8_t* nxt = cur + static_cast<int64_t>(bytes);
        if (bytes <= alloc->m_elemCap && nxt <= alloc->m_end) {
            alloc->m_cur = nxt;
            mem = reinterpret_cast<Elem_1415d5050*>(cur);
        } else {
            mem = static_cast<Elem_1415d5050*>(hkLifoAllocator_allocateFromNewSlab(alloc, bytes));
        }
    }
    self->m_data = mem;
    self->m_localMemory = mem;
    self->m_capacityAndFlags = cap | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace f4m_141f420e0

// @f4 0x141f422e0
// hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6> >::~Dynamic<64,hkcdTreeQueries   hkcdtreequeriesstacks.inl:62
namespace f4m_141f422f0 {
// src: placeholder name for hkLocalArray destructor hkcdTreeQueriesStacks_Dynamic_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141f422f0 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141f422f0();
};
hkLocalArrayStub_141f422f0::~hkLocalArrayStub_141f422f0()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 5) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 5));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f422f0

// @f4 0x141f423a0
// hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6>,hkContainerHeapAllocator>::~hkArray<hkcdTreeQueries<hkcd   hkarray.inl:533
namespace f4m_141f423b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f423b0)

struct hkMemoryAllocator_141f423b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f423b0 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_141f423b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f423b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f423b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f423b0<Elem_141f423b0>;
}   // namespace f4m_141f423b0

// @f4 0x141f424d0
// hkcdStaticTree::DefaultTreeStorage6::operator new   hkcdstatictree.h:304
namespace f4m_141f424e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

namespace hkcdStaticTree {

class DefaultTreeStorage6 {
public:
    uint8_t data[0x30];
    static void* operator new(unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x141f424e0
void* DefaultTreeStorage6::operator new(unsigned __int64 nbytes) {
    (void)nbytes;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->m_heap->blockAlloc(sizeof(DefaultTreeStorage6));
}

}  // namespace hkcdStaticTree
}   // namespace f4m_141f424e0

// @f4 0x141f42500
// hkcdStaticAabbTree::operator delete   hkcdstaticaabbtree.h:26
namespace f4m_141f42510 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkcdStaticAabbTree_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f42510

// @f4 0x141f42590
// hkcdStaticAabbTree::`scalar deleting destructor'
namespace f4m_141f425a0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkcdStaticAabbTree_dtor(hkReferencedObject* self);

void* hkcdStaticAabbTree_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkcdStaticAabbTree_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141f425a0

// @f4 0x141f425f0
// hkArrayBase<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f42600 {
// src: PC_PDB_2019 0x141f42600

struct hkMemoryAllocator_141f42600 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141f42600 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141f42600(hkArrayBase_141f42600* self, hkMemoryAllocator_141f42600* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 96u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141f42600

// @f4 0x141f42640
// hkArrayBase<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6> >::_expandOne   hkarray.inl:361
namespace f4m_141f42650 {
struct PtrArray_141f44b10;

struct Entry_141f42650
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
};

struct EntryArray_141f42650
{
    Entry_141f42650* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PtrArray_141f44b10*,uint32_t);

Entry_141f42650* hkArrayBase_expandOne(EntryArray_141f42650* array, void* lock)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (PtrArray_141f44b10*)array, 0x60);

    return array->data + array->size++;
}
}   // namespace f4m_141f42650

// @f4 0x141f426a0
// hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f426b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f426b0)

struct hkMemoryAllocator_141f426b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f426b0 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_141f426b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f426b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f426b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f426b0<Elem_141f426b0>;
}   // namespace f4m_141f426b0

// @f4 0x141f42750
// hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6>,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141f42760 {
namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class FirstTree, class SecondTree>
    struct SlotPair;
};
namespace hkcdStaticTree { class DefaultTreeStorage6; }

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141f42760
template <>
hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::DefaultTreeStorage6>&
hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::DefaultTreeStorage6>, hkContainerHeapAllocator>::expandOne()
{
    const int elementSize = 96;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, elementSize);
    char* data = reinterpret_cast<char*>(m_data);
    const __int64 index = m_size;
    auto* element = reinterpret_cast<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::DefaultTreeStorage6>*>(data + index * elementSize);
    ++m_size;
    return *element;
}
}   // namespace f4m_141f42760

// @f4 0x141f42870
// WrappedAabbHitsQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaf   hkcdaabbtreeinternals.h:115
namespace f4m_141f42880 {
// src: reasoned alias for hkContainerTempAllocator::s_alloc.
extern "C" hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

namespace hkcdStaticTree
{
class DefaultTreeStorage6;
class DynamicStorage6;

// src: PC_PDB_2019, with reasoned names for the packed bounds and data fields.
struct Codec3Axis6
{
    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;

    unsigned int getData() const
    {
        return (static_cast<unsigned int>(m_hiData) << 16) | m_loData;
    }
};

template <class Storage>
class Tree
{
public:
    // src: PC_PDB_2019 for Slot and NodeContext, with reasoned names for traversal fields.
    struct Slot
    {
        hkAabb m_aabb;
        unsigned int m_nodeIndex;
    };

    struct NodeContext : Slot
    {
        const Codec3Axis6* m_node;

        const Codec3Axis6* operator->() const
        {
            return m_node;
        }
    };
};
}

template <class Storage>
struct WrappedAabbHitsQuery
{
    WrappedAabbHitsQuery(hkArray<unsigned int, hkContainerTempAllocator>& hits, hkResult& resultOut);
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    hkArray<unsigned int, hkContainerTempAllocator>& m_hits;
    hkResult& m_resultOut;
};

// src: PC_PDB_2019 0x141f42880
template <>
void WrappedAabbHitsQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    if (m_resultOut == HK_SUCCESS)
    {
        hkResult res = m_hits._reserve(hkContainerTempAllocator_s_alloc, m_hits.getSize() + 1);
        if (res != HK_SUCCESS)
        {
            m_resultOut = HK_FAILURE;
            return;
        }

        m_hits.pushBackUnchecked(leaf->getData());
    }
}
}   // namespace f4m_141f42880

// @f4 0x141f42940
// WrappedClosestPointQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaf   hkcdaabbtreeinternals.h:156
namespace f4m_141f42950 {
// src: PC_PDB_2019 0x141f42950
//
// Closest-point leaf query over a static AABB tree: clamp the point into the
// node box, take the squared distance to the clamped point, and keep the
// better candidate in the query object.

class hkVector4f;

class hkSimdFloat32
{
public:
	hkSimdFloat32() {}
	hkSimdFloat32(const hkSimdFloat32& r) : m_real(r.m_real) {}
	hkSimdFloat32& operator=(const hkSimdFloat32& r)
	{
		m_real = r.m_real;
		return *this;
	}

	__m128 m_real;
};

class hkVector4f
{
public:
	hkVector4f& operator=(const hkVector4f& p)
	{
		m_quad = p.m_quad;
		return *this;
	}

	__m128 m_quad;
};

static inline void setMax(hkVector4f& v, const hkVector4f& p)
{
	v.m_quad = _mm_max_ps(v.m_quad, p.m_quad);
}

static inline void setMin(hkVector4f& v, const hkVector4f& p)
{
	v.m_quad = _mm_min_ps(v.m_quad, p.m_quad);
}

namespace hkcdStaticTree {

class Codec3Axis6
{
public:
	unsigned int getKey() const { return ((unsigned int)m_axisByte << 16) | m_axisWord; }

private:
	unsigned char m_pad[3];
	unsigned char m_axisByte;    // +3
	unsigned short m_axisWord;   // +4
};

class DynamicStorage6;
class DefaultTreeStorage6;

template <class Storage>
class Tree;

template <>
class Tree<DynamicStorage6>
{
public:
	struct NodeContext
	{
		hkVector4f m_min;            // +0
		hkVector4f m_max;            // +0x10
		unsigned char m_slotPad[0x10];
		const Codec3Axis6* m_node;   // +0x30
	};
};

} // namespace hkcdStaticTree

class ClosestPointCollector
{
public:
	virtual void unusedSlot() = 0;
	virtual hkSimdFloat32 addClosestPoint(unsigned int key, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf,
	                                      const hkVector4f& point, hkVector4f& closestPoint, hkSimdFloat32& distanceSquared) = 0;
};

static inline hkSimdFloat32 distanceToSquared(const hkVector4f& a, const hkVector4f& b)
{
	hkVector4f d;
	d.m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
	d.m_quad = _mm_mul_ps(d.m_quad, d.m_quad);

	__m128 yPart = _mm_shuffle_ps(d.m_quad, d.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
	__m128 xPart = _mm_shuffle_ps(d.m_quad, d.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
	__m128 zPart = _mm_shuffle_ps(d.m_quad, d.m_quad, _MM_SHUFFLE(2, 2, 2, 2));

	hkSimdFloat32 result;
	result.m_real = _mm_add_ps(_mm_add_ps(yPart, xPart), zPart);
	return result;
}

template <class Storage>
class WrappedClosestPointQuery
{
public:
	unsigned int processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkVector4f& point,
	                         hkSimdFloat32& distanceSquared);

private:
	int m_bestIndex;               // +0
	hkVector4f m_closestPoint;     // +0x10
	ClosestPointCollector* m_collector;   // +0x20
};

template <class Storage>
unsigned int WrappedClosestPointQuery<Storage>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf,
                                                            const hkVector4f& point, hkSimdFloat32& distanceSquared)
{
	hkSimdFloat32 dsq;
	hkVector4f cp(point);

	if (m_collector)
	{
		dsq = m_collector->addClosestPoint(leaf.m_node->getKey(), leaf, point, cp, distanceSquared);
	}
	else
	{
		setMax(cp, leaf.m_min);
		setMin(cp, leaf.m_max);
		dsq = distanceToSquared(cp, point);
	}

	if (_mm_ucomilt_ss(dsq.m_real, distanceSquared.m_real) != 0)
	{
		distanceSquared = dsq;
		m_closestPoint = cp;
		m_bestIndex = (int)leaf.m_node->getKey();
	}

	return 1;
}

template class WrappedClosestPointQuery<hkcdStaticTree::DefaultTreeStorage6>;
}   // namespace f4m_141f42950

// @f4 0x141f42a10
// WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaf   hkcdaabbtreeinternals.h:34
namespace f4m_141f42a20 {
// src: PC_PDB_2019 0x141f42a20

namespace hkcdStaticTree
{
    class Codec3Axis6
    {
    public:
        unsigned char m_reserved[3];
        unsigned char m_axisCode;
        unsigned short m_axisWord;
    };

    template <class TStorage>
    class Tree
    {
    public:
        struct NodeContext
        {
            unsigned char m_reserved[0x30];
            Codec3Axis6 const* m_node;
        };
    };

    class DynamicStorage6;
    class DefaultTreeStorage6;
}

struct hkVector4f
{
    __m128 m_quad;
};

class hkcdRay
{
public:
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

class RaycastCollector
{
public:
    virtual void Unused();

    virtual unsigned int Raycast(unsigned int aPacked, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const& aLeaf,
                                 __m128& arDirectionW);
};

template <class TStorage>
class WrappedRaycastQuery
{
public:
    void processLeaf(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const& leaf, hkcdRay& ray);

    RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class TStorage>
void WrappedRaycastQuery<TStorage>::processLeaf(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const& leaf,
                                                hkcdRay& ray)
{
    hkcdStaticTree::Codec3Axis6 const* pNode = leaf.m_node;

    __m128 directionW = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xFF);

    unsigned int const packed = (static_cast<unsigned int>(pNode->m_axisCode) << 16) | pNode->m_axisWord;

    m_hasHit |= m_collector->Raycast(packed, leaf, directionW);

    ray.m_direction.m_quad = _mm_shuffle_ps(ray.m_direction.m_quad,
                                            _mm_unpackhi_ps(ray.m_direction.m_quad, directionW), 0xC4);
}

template class WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>;
}   // namespace f4m_141f42a20

// @f4 0x141f42a80
// WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaf   hkcdaabbtreeinternals.h:42
namespace f4m_141f42a90 {
// src: PC_PDB_2019 0x141f42a90
// Passes the leaf to the raycast collector with the ray's current fraction (direction.w), then writes the
// (possibly shortened) fraction back into direction.w.
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree {
struct Codec3Axis6
{
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned short m_loData;
    unsigned int getData() const { return (m_hiData << 16) | m_loData; }
};
class DynamicStorage6;
class DefaultTreeStorage6;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        char pad[0x10];
        const Codec3Axis6* m_node; // 0x30
        unsigned int m_index;
    };
};
}

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_data; };
struct DynamicStorage32;
struct DefaultTree48Storage;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

namespace hkcdAabbTreeQueries {
class RaycastCollector
{
public:
    virtual ~RaycastCollector();
    virtual unsigned int processLeaf(unsigned int leafKey, const hkAabb& leafAabb, hkSimdFloat32& closestHitFractionInOut) = 0;
};
}

template <class S> struct WrappedRaycastQuery
{
    void processLeaf(const typename hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius)
    {
        hkSimdFloat32 fraction;
        fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
        m_hasHit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
        __m128 d = ray.m_direction.m_quad;
        ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
    }
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};


template void WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext&, hkcdRay&, hkSimdFloat32&);
}   // namespace f4m_141f42a90

// @f4 0x141f42af0
// WrappedAllPairsQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaves   hkcdaabbtreeinternals.h:211
namespace f4m_141f42b00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkcdStaticTree {
class DefaultTreeStorage6;
class DynamicStorage6;

struct Codec3Axis6
{
    unsigned int getData() const { return (m_hiData << 16) | m_loData; }
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned short m_loData;
};

template <class Storage>
struct Tree
{
    struct NodeContext
    {
        uint8_t pad0[0x30];
        const Codec3Axis6* m_node;
    };
};
}

namespace hkcdAabbTreeQueries {
struct AllPairsCollector
{
    virtual void vf0();
    virtual void vf1(unsigned int leafA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& a, unsigned int leafB, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& b);
};
}

template <class Storage>
struct WrappedAllPairsQuery
{
    void processLeaves(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& b);
    hkcdAabbTreeQueries::AllPairsCollector* m_collector;
};

// src: PC_PDB_2019 0x141f42b00
template <>
void WrappedAllPairsQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaves(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& b)
{
    unsigned int leafDataB = b.m_node->getData();
    unsigned int leafDataA = a.m_node->getData();
    m_collector->vf1(leafDataA, a, leafDataB, b);
}
}   // namespace f4m_141f42b00

// @f4 0x141f42b40
// hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::DefaultTreeStorage6> >::push   hkcdtreequeriesstacks.inl:64
namespace f4m_141f42b50 {
// src: PC_PDB_2019 0x141f42b50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct SlotPair_141f42b50
{
	char m_pad[96];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x141f42b50
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<SlotPair_141f42b50, hkContainerHeapAllocator>;
}   // namespace f4m_141f42b50
