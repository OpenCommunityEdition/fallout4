#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <hkPlanarPrelude.h>

// @f4 0x141f35030
// hkcdDynamicAabbTree::hkcdDynamicAabbTree   hkcddynamicaabbtree.cpp:17
namespace f4m_141f35040 {
// src: PC_PDB_2019 0x141f35040
// hkcdDynamicAabbTree::hkcdDynamicAabbTree

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject() {}

    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        uint32_t m_memSizeAndRefCount;
    };
};

class hkLifoAllocator
{
public:
    virtual void* allocateFromNewSlab(int size);
    virtual void* allocate(int size);
};

struct hkThreadTls
{
    char m_padding[0x58];
    hkLifoAllocator* m_lifoAllocator;
};

namespace hkcdDynamicTree
{
class DefaultTree48Storage
{
public:
    static void* operator new(size_t size)
    {
        hkThreadTls* tls = (hkThreadTls*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkLifoAllocator* allocator = tls->m_lifoAllocator;
        return allocator->allocate(0x28);
    }
    DefaultTree48Storage();
};
}

class hkcdDynamicAabbTree : public hkReferencedObject
{
public:
    hkcdDynamicAabbTree() throw();

private:
    bool m_shouldDeleteTree;
    hkcdDynamicTree::DefaultTree48Storage* m_treePtr;
};

hkcdDynamicAabbTree::hkcdDynamicAabbTree() throw()
{
    m_treePtr = new hkcdDynamicTree::DefaultTree48Storage();
    bool& flag = m_shouldDeleteTree;
    flag = true;
}
}   // namespace f4m_141f35040

// @f4 0x141f350a0
// hkcdDynamicAabbTree::hkcdDynamicAabbTree   hkcddynamicaabbtree.cpp:24
namespace f4m_141f350b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142ea2288[];

Object* hkcdDynamicAabbTree_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ea2288;
    if (apArg2 != 0)
    {
        apArg1->m10 = (apArg1->ma != 0);
    }
    return apArg1;
}
}   // namespace f4m_141f350b0

// @f4 0x141f350d0
// hkcdDynamicAabbTree::~hkcdDynamicAabbTree   hkcddynamicaabbtree.cpp:32
namespace f4m_141f350e0 {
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
extern unsigned char DAT_142ea2288[];
void hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_destructor(void*, int);

void* hkcdDynamicAabbTree_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ea2288;
    if (apArg1->m18 != 0)
    {
        if (apArg1->m10 != 0)
        {
            hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_destructor(apArg1->m18, 1);
        }
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f350e0

// @f4 0x141f35120
// hkcdDynamicAabbTree::reserveLeaves   hkcddynamicaabbtree.cpp:40
namespace f4m_141f35130 {
uint32_t hkcdDynamicTree_DynamicStorage_reserveNodes(uint32_t* holder, uint32_t* result, uint32_t value);

struct State_141f35130
{
    char unk00[0x18];
    uint32_t* holder;
};

uint32_t* hkcdDynamicAabbTree_reserveLeaves(State_141f35130* state, uint32_t* result, uint32_t value)
{
    uint32_t* holder = state->holder;
    if (!holder) {
        *result = 1;
        return result;
    }
    hkcdDynamicTree_DynamicStorage_reserveNodes(holder, result, value + value);
    return result;
}
}   // namespace f4m_141f35130

// @f4 0x141f35160
// hkcdDynamicAabbTree::insert   hkcddynamicaabbtree.cpp:51
namespace f4m_141f35170 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUint : CodecRaw<unsigned> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb;
    x->getAabb(xAabb);
    hkAabb yAabb;
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    unsigned m_firstFree;
    hkResult reserveNodes(int);
    unsigned allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        unsigned index = m_firstFree;
        m_firstFree = reinterpret_cast<const unsigned *>(&m_nodes[index])[0];
        return index;
    }
    Node *node(unsigned index) { return m_nodes.begin() + index; }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path, m_root;

  public:
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            unsigned branchIndex = allocateNode();
            CodecRawUint *newParent = node(branchIndex);
            CodecRawUint *sibling = node(insertionPoint);
            unsigned left;
            while ((left = sibling->m_children[0]) != 0) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUint *children[2] = {node(left), node(sibling->m_children[1])};
                sibling->m_aabb.includeAabb(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            unsigned parent = static_cast<unsigned>(newParent - m_nodes.begin());
            if (sibling->m_parent) {
                unsigned side = node(sibling->m_parent)->m_children[1] ==
                                static_cast<unsigned>(sibling - m_nodes.begin());
                node(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = static_cast<unsigned>(sibling - m_nodes.begin());
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            node(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            node(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint) {
        const hkAabb leafAabb = node(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> unsigned insert(const hkAabb &aabb, T data);
};
template <class Storage>
template <class T>
__forceinline unsigned Tree<Storage>::insert(const hkAabb &aabb, T data) {
    unsigned leaf = allocateNode();
    CodecRawUint *added = node(leaf);
    added->m_children[0] = 0;
    added->m_children[1] = data;
    added->m_aabb = aabb;
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}

class hkcdDynamicAabbTree : public hkReferencedObject {
public:
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> Tree;
    hkUint32 insert(const hkAabb& aabb, hkUint32 id);

    hkBool m_shouldDeleteTree;
    Tree* m_treePtr;
};

// src: PC_PDB_2019 0x141f35170
hkUint32 hkcdDynamicAabbTree::insert(const hkAabb& aabb, hkUint32 id)
{
    Tree* tree = m_treePtr;
    unsigned leaf = tree->allocateNode();
    hkcdDynamicTree::CodecRawUint* added = tree->node(leaf);
    added->m_children[0] = 0;
    added->m_children[1] = id;
    added->m_aabb = aabb;
    tree->internalInsert(leaf, tree->m_root);
    ++tree->m_numLeaves;
    return leaf;
}
}   // namespace f4m_141f35170

// @f4 0x141f35470
// hkcdDynamicAabbTree::insertPoint   hkcddynamicaabbtree.cpp:57
namespace f4m_141f35480 {
// Havok compressed-dispatch dynamic tree types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141f35480

class hkVector4f
{
public:
    __m128 m_quad; // 0x00
};

class hkAabb
{
public:
    hkVector4f m_min; // 0x00
    hkVector4f m_max; // 0x10
};

class hkcdDynamicAabbTree
{
public:
    unsigned int insertPoint(const hkVector4f& point, unsigned int key);
    unsigned int insert(const hkAabb& aabb, unsigned int key);
};

unsigned int hkcdDynamicAabbTree::insertPoint(const hkVector4f& point, unsigned int key)
{
    hkAabb aabb;
    aabb.m_min.m_quad = point.m_quad;
    aabb.m_max.m_quad = point.m_quad;
    return insert(aabb, key);
}
}   // namespace f4m_141f35480

// @f4 0x141f354a0
// hkcdDynamicAabbTree::tryInsert   hkcddynamicaabbtree.cpp:63
namespace f4m_141f354b0 {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
  struct MetricData {
    hkVector4f m_center, m_extent;
    explicit MetricData(const hkAabb &box) {
      m_center.setAdd(box.m_max, box.m_min);
      m_extent.setSub(box.m_max, box.m_min);
    }
  };
  template <class Codec>
  int metricSelect(const MetricData &leaf, const Codec *a,
                   const Codec *b) const {
    hkVector4f cx, cy, ex, ey;
    const hkAabb ax = a->m_aabb, ay = b->m_aabb;
    ax.getCenter2(cx);
    ax.getExtents(ex);
    ay.getCenter2(cy);
    ay.getExtents(ey);
    cx.sub(leaf.m_center);
    ex.add(leaf.m_extent);
    cy.sub(leaf.m_center);
    ey.add(leaf.m_extent);
    return (ex.horizontalAdd<3>() * cx.lengthSquared<3>()) >
           (ey.horizontalAdd<3>() * cy.lengthSquared<3>());
  }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent;
  Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
  hkArray<Codec> m_nodes;
  NodeId m_firstFree;
  hkResult reserveNodes(int count);
  NodeId allocateNode() {
    if (!m_firstFree)
      reserveNodes(1);
    NodeId result = m_firstFree;
    m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
    return result;
  }
  Codec &node(NodeId id) { return m_nodes.begin()[id]; }
  NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  NodeId m_root;
  template <class Key>
  NodeId tryInsert(const hkAabb &bounds, Key key, hkResult &result);
};
template <>
template <>
__forceinline NodeId
Tree<DynamicStorage32>::tryInsert<unsigned>(const hkAabb &aabb, unsigned data,
                                            hkResult &res) {
  if (!m_firstFree && reserveNodes(1) != HK_SUCCESS) {
    res = HK_FAILURE;
    return ~NodeId(0);
  }
  NodeId leaf = m_firstFree;
  m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(leaf)]);
  res = HK_SUCCESS;
  Node &entry = node(leaf);
  entry.m_children[0] = 0;
  entry.m_children[1] = data;
  entry.m_aabb = aabb;
  hkAabb bounds = node(leaf).m_aabb;
  NodeId root = m_root;
  if (root) {
    NodeId branch = allocateNode();
    Node *sibling = &node(root);
    Node *parent = &node(branch);
    NodeId left;
    while ((left = sibling->m_children[0]) != 0) {
      Node *children[2] = {&node(left), &node(sibling->m_children[1])};
      sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
      AnisotropicMetric::MetricData metric(bounds);
      sibling = children[metricSelect(metric, children[0], children[1]) != 0];
    }
    NodeId parentId = id(parent);
    if (sibling->m_parent) {
      NodeId old = sibling->m_parent;
      const bool right = node(old).m_children[1] == id(sibling);
      node(old).m_children[right] = parentId;
    } else {
      m_root = parentId;
    }
    parent->m_parent = sibling->m_parent;
    parent->m_children[0] = id(sibling);
    parent->m_children[1] = leaf;
    sibling->m_parent = parentId;
    node(leaf).m_parent = parentId;
    const hkAabb siblingBounds = sibling->m_aabb;
    parent->m_aabb.setUnion(siblingBounds, bounds);
  } else {
    m_root = leaf;
    node(leaf).m_parent = 0;
  }
  ++m_numLeaves;
  return leaf;
}
} // namespace hkcdDynamicTree
class hkcdDynamicAabbTree : public hkReferencedObject {
public:
  hkBool m_shouldDeleteTree;
  void *m_treePtr;
  unsigned tryInsert(const hkAabb &, unsigned, hkResult &);
};
// src: PC_PDB_2019 0x141f354b0
unsigned hkcdDynamicAabbTree::tryInsert(const hkAabb &aabb, unsigned key,
                                        hkResult &res) {
  hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> *tree =
      static_cast<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> *>(
          m_treePtr);
  if (!tree) {
    res = HK_FAILURE;
    return 0;
  }
  return tree->tryInsert(aabb, key, res);
}
}   // namespace f4m_141f354b0

// @f4 0x141f35800
// hkcdDynamicAabbTree::tryInsertPoint   hkcddynamicaabbtree.cpp:74
namespace f4m_141f35810 {
// Havok compressed-dispatch dynamic tree types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141f35810

class hkVector4f
{
public:
    __m128 m_quad; // 0x00
};

class hkAabb
{
public:
    hkVector4f m_min; // 0x00
    hkVector4f m_max; // 0x10
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum; // 0x00
};

class hkcdDynamicAabbTree
{
public:
    unsigned int tryInsertPoint(const hkVector4f& point, unsigned int key, hkResult& res);
    unsigned int tryInsert(const hkAabb& aabb, unsigned int key, hkResult& res);
};

unsigned int hkcdDynamicAabbTree::tryInsertPoint(const hkVector4f& point, unsigned int key, hkResult& res)
{
    hkAabb aabb;
    aabb.m_min.m_quad = point.m_quad;
    aabb.m_max.m_quad = point.m_quad;
    return tryInsert(aabb, key, res);
}
}   // namespace f4m_141f35810

// @f4 0x141f35ec0
// hkcdDynamicAabbTree::rebuild   hkcddynamicaabbtree.cpp:104
namespace f4m_141f35ed0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object5
{
    int m0; // +0x0
};

struct Object6
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


extern int hkMonitorStream_m_instance;
void* hkcdDynamicTree_Tree_rebuildBranchSAH(void*, void*, int, unsigned char, int, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkcdDynamicAabbTree_rebuild(Object3* apArg1, Object5* apArg2)
{
    int tmp;
    Object* result = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtREBUILD";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hkcdDynamicTree_Tree_rebuildBranchSAH(apArg1->m18, &tmp, apArg1->m18->m20, 1, 0x20, 0x10);
    Object6* value6;
    if (tmp != 0)
    {
        void* value4 = result->m8;
        apArg2->m0 = 1;
        value6 = (Object6*)value4;
    }
    else
    {
        void* value5 = result->m8;
        apArg2->m0 = 0;
        value6 = (Object6*)value5;
    }
    if ((void*)value6 < (void*)result->m18)
    {
        value6->m0 = "Et";
        value6->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value6->m10;
    }
    return apArg2;
}
}   // namespace f4m_141f35ed0

// @f4 0x141f35fc0
// hkcdDynamicAabbTree::clear   hkcddynamicaabbtree.cpp:92
namespace f4m_141f35fd0 {
class Allocator_141f35fd0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct Inner_141f35fd0 {
    void* data;
    uint32_t size;
    int32_t count;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct Outer_141f35fd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Inner_141f35fd0* inner;
};

void hkcdDynamicAabbTree_clear(Outer_141f35fd0* outer)
{
    Inner_141f35fd0* inner = outer->inner;
    int32_t count = inner->count;
    inner->size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        Allocator_141f35fd0* allocator = reinterpret_cast<Allocator_141f35fd0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(inner->data, bytes);
    }
    inner->data = 0;
    inner->count = static_cast<int32_t>(0x80000000u);
    inner->unk10 = 0;
    inner->unk1c = 0;
    inner->unk20 = 0;
    inner->unk18 = 0;
}
}   // namespace f4m_141f35fd0

// @f4 0x141f36070
// hkcdDynamicAabbTree::queryAabb   hkcddynamicaabbtree.cpp:148
namespace f4m_141f36080 {
// addr: 0x141f36080
// src: reasoned

typedef struct
{
    int m_enum;
} hkResult;

class hkAabb;
struct hkContainerTempAllocator;
template <typename T, typename A> class hkArray;

namespace hkcdDynamicTree { class DefaultTree48Storage; }

template <typename T>
hkResult hkcdAabbTree_queryAabbHits(const void*, const hkAabb&, hkArray<unsigned int, hkContainerTempAllocator>&);

struct Source141f36080
{
    char unk00[0x18];
    const void* tree;
};

void* hkcdDynamicAabbTree_queryAabb(Source141f36080* src, void* out, hkArray<unsigned int, hkContainerTempAllocator>& arr)
{
    const void* tree = src->tree;
    if (!tree)
    {
        *(int*)out = 1;
        return out;
    }
    hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>(out, *reinterpret_cast<const hkAabb*>(tree), arr);
    return out;
}
}   // namespace f4m_141f36080

// @f4 0x141f360c0
// hkcdDynamicAabbTree::getClosestPoint   hkcddynamicaabbtree.cpp:163
namespace f4m_141f360d0 {
extern void hkcdAabbTree_getClosestPoint_f(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkcdDynamicAabbTree_getClosestPoint(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkcdAabbTree_getClosestPoint_f((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_141f360d0

// @f4 0x141f361b0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hkcdDynamicTree::DefaultTree48Storage,WrappedAabbHitsQuery<hkcdDynamicTree::DefaultTree48Storage> >   hkcdtreequeries.inl:240
namespace f4m_141f361c0 {
struct hkMemoryAllocator_141f361c0 {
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
void __fastcall hkcdTreeQueries_unary(void* tree, void* stack, void* query);
}

struct Elem_141f361c0 {
    uint8_t raw[4];
};

struct hkLifoAllocator_141f361c0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f361c0 {
    Elem_141f361c0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f361c0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f361c0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f361c0* lifo = static_cast<hkLifoAllocator_141f361c0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f361c0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f361c0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f361c0*>(cur);
        } else {
            mem = static_cast<Elem_141f361c0*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f361c0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f361c0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f361c0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f361c0* lifo = static_cast<hkLifoAllocator_141f361c0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_141f361c0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f361c0)));
        }
    }
};

struct Aabb_141f361c0 {
    __m128 min;
    __m128 max;
};
struct Query_141f361c0 {
    void* cb;
    uint64_t pad08;
    Aabb_141f361c0 aabb;
};

// Runs a Havok tree AABB overlap query using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x141f361c0
void TreeQuery_141f361c0(void* tree, const Aabb_141f361c0* aabb, void* cb) {
    Query_141f361c0 q;
    q.cb = cb;
    q.aabb = *aabb;
    hkLocalArray_141f361c0 stack(0x40);
    hkcdTreeQueries_unary(tree, &stack, &q);
}
}   // namespace f4m_141f361c0

// @f4 0x141f362f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsWithEarlyExit<hkcdDynamicTree::DefaultTree48Storage,WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> >   hkcdtreequeries.inl:230
namespace f4m_141f36300 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f36300 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f36300 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f36300*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f36300;

struct DynamicStack_141f36300 {
    Slot_141f36300* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f36300* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f36300(int32_t cap);
    __forceinline ~DynamicStack_141f36300();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f36300 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f36300* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f36300* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f36300(hkLifoAllocator_141f36300* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f36300(hkLifoAllocator_141f36300* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f36300::DynamicStack_141f36300(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f36300* alloc = (hkLifoAllocator_141f36300*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f36300) + 0x7f) & ~0x7f;
    Slot_141f36300* p = (Slot_141f36300*)FastBlockAlloc_141f36300(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f36300::~DynamicStack_141f36300() {
    Slot_141f36300* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f36300) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f36300* alloc = (hkLifoAllocator_141f36300*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f36300(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f36300));
    }
}

struct hkAabb_141f36300 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_141f36300 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_141f36300 aabb;
};

extern "C" void hkcdTreeQueries_unary_2(const void* tree, DynamicStack_141f36300& stack, AabbEarlyExitWrap_141f36300& wrap);

// src: PC_PDB_2019 0x141f36300
void aabbOverlapsWithEarlyExit_141f36300(const void* tree, const hkAabb_141f36300& aabb, void* query) {
    AabbEarlyExitWrap_141f36300 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_141f36300 stack(64);
    hkcdTreeQueries_unary_2(tree, stack, wrap);
}
}   // namespace f4m_141f36300

// @f4 0x141f36440
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::allPairs<hkcdDynamicTree::DefaultTree48Storage,WrappedAllPairsQuery<hkcdDynamicTree::DefaultTree48Storage> >   hkcdtreequeries.inl:448
namespace f4m_141f36450 {
struct hkMemoryAllocator_141f36450 {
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

struct Elem_141f36450 {
    uint8_t raw[8];
};

struct hkLifoAllocator_141f36450 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f36450 {
    Elem_141f36450* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f36450* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f36450(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f36450* lifo = static_cast<hkLifoAllocator_141f36450*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f36450))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f36450* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f36450*>(cur);
        } else {
            mem = static_cast<Elem_141f36450*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f36450() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f36450* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f36450))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f36450* lifo = static_cast<hkLifoAllocator_141f36450*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_141f36450*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f36450)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a self-overlap binary dynamic tree query.
// src: PC_PDB_2019 0x141f36450
void hkcdDynamicTree_self_141f36450(void* tree, void* cb) {
    void* localCb = cb;
    hkLocalArray_141f36450 stack(0x40);
    hkcdTreeQueries_binary(true, tree, tree, &stack, &localCb, 0, 0);
}
}   // namespace f4m_141f36450

// @f4 0x141f36590
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::allPairs<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage,WrappedAllPairsQuery<hkcdDynamicTree::DefaultTree48Storage> >   hkcdtreequeries.inl:457
namespace f4m_141f365a0 {
struct hkMemoryAllocator_141f365a0 {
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

struct Elem_141f365a0 {
    uint8_t raw[8];
};

struct hkLifoAllocator_141f365a0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f365a0 {
    Elem_141f365a0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f365a0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f365a0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f365a0* lifo = static_cast<hkLifoAllocator_141f365a0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f365a0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f365a0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f365a0*>(cur);
        } else {
            mem = static_cast<Elem_141f365a0*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f365a0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f365a0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f365a0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f365a0* lifo = static_cast<hkLifoAllocator_141f365a0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_141f365a0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f365a0)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a two-tree binary dynamic tree query.
// src: PC_PDB_2019 0x141f365a0
void hkcdDynamicTree_pair_141f365a0(void* treeA, void* treeB, void* cb) {
    void* localCb = cb;
    hkLocalArray_141f365a0 stack(0x40);
    hkcdTreeQueries_binary(false, treeA, treeB, &stack, &localCb, 0, 0);
}
}   // namespace f4m_141f365a0

// @f4 0x141f366e0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::binary<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AllPairsW   hkcdtreequeries.inl:221
namespace f4m_141f366f0 {
struct hkMemoryAllocator_141f366f0 {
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

struct Elem_141f366f0 {
    uint8_t raw[8];
};

struct hkLifoAllocator_141f366f0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f366f0 {
    Elem_141f366f0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f366f0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f366f0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f366f0* lifo = static_cast<hkLifoAllocator_141f366f0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f366f0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f366f0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f366f0*>(cur);
        } else {
            mem = static_cast<Elem_141f366f0*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f366f0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f366f0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f366f0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f366f0* lifo = static_cast<hkLifoAllocator_141f366f0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_141f366f0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f366f0)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141f366f0
void hkcdDynamicTree_binary_141f366f0(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray_141f366f0 stack(0x40);
    hkcdTreeQueries_binary(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace f4m_141f366f0

// @f4 0x141f371f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>    hkcdtreequeriesinternals.inl:123
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f37200 {
// twin propagate: copied from matched 0x141f377d0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f377d0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic), hkcdTreeQueriesInternals.inl:781 RayCastWrapper::processChildren
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext> (0x141f377d0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTree48Storage@hkcdDynamicTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@2@PEBUNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> >,class hkcdDynamicTree::DefaultTree48Storage>::Member::call<struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> > &,struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f377c0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdDynamicAabbTree.obj  (module hkcdDynamicAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      19 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    class DefaultTree48Storage;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
}
struct hkcdRay;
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
template<> struct WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:23  (size 0x30)
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:80  (size 0x30)
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:84  (size 0x1)
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:130  (size 0x18)
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:238  (size 0x18)
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:256  (size 0x18)
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83  (size 0x28)
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        struct NodeContext;
        // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:358  (size 0x30)
        struct NodeContext
        {
            hkAabb m_aabb;   // 0x0
            const hkcdDynamicTree::CodecRawUint* m_node;   // 0x20
            unsigned int m_index;   // 0x28
        };
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:514  (size 0x28)
    class DefaultTree48Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>
    {
    public:
    };
}
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(T0 & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DefaultTree48Storage hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 40 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage32 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 24 ? 1 : -1];
typedef hkcdDynamicTree::CodecRawUint hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 48 ? 1 : -1];
typedef hkcdDynamicTree::CodecRaw<unsigned int> hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 48 ? 1 : -1];
typedef char hkl_off7_m_aabb[offsetof(hkl_t7, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off7_m_parent[offsetof(hkl_t7, m_parent) == 32 ? 1 : -1];
typedef char hkl_off7_m_children[offsetof(hkl_t7, m_children) == 36 ? 1 : -1];
typedef hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 24 ? 1 : -1];
typedef hkcdDynamicTree::AnisotropicMetric hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 24 ? 1 : -1];
typedef char hkl_off10_m_nodes[offsetof(hkl_t10, m_nodes) == 0 ? 1 : -1];
typedef char hkl_off10_m_firstFree[offsetof(hkl_t10, m_firstFree) == 16 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_numLeaves[offsetof(hkl_t11, m_numLeaves) == 24 ? 1 : -1];
typedef char hkl_off11_m_path[offsetof(hkl_t11, m_path) == 28 ? 1 : -1];
typedef char hkl_off11_m_root[offsetof(hkl_t11, m_root) == 32 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 16 ? 1 : -1];
typedef char hkl_off12_m_collector[offsetof(hkl_t12, m_collector) == 0 ? 1 : -1];
typedef char hkl_off12_m_hasHit[offsetof(hkl_t12, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 80 ? 1 : -1];
typedef char hkl_off15_m_ray[offsetof(hkl_t15, m_ray) == 16 ? 1 : -1];
typedef char hkl_off15_m_selectResult[offsetof(hkl_t15, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkcdRay hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_origin[offsetof(hkl_t17, m_origin) == 0 ? 1 : -1];
typedef char hkl_off17_m_direction[offsetof(hkl_t17, m_direction) == 16 ? 1 : -1];
typedef char hkl_off17_m_invDirection[offsetof(hkl_t17, m_invDirection) == 32 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 48 ? 1 : -1];
typedef char hkl_off18_m_aabb[offsetof(hkl_t18, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off18_m_node[offsetof(hkl_t18, m_node) == 32 ? 1 : -1];
typedef char hkl_off18_m_index[offsetof(hkl_t18, m_index) == 40 ? 1 : -1];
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

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > RayCastQ;

// src: PC_PDB_2019 0x141f377d0
int hkcdTreeQueries_IfProcessChildren_call(RayCastQ& q, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f37200
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f37320
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storag   hkcdtreequeriesinternals.inl:123
namespace f4m_141f37330 {
// src: PC_PDB_2019 0x141f37330
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTree48Storage>>::processChildren: the ray cast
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

class hkcdDynamicTree
{
public:
    struct Codec32;

    struct DynamicStorage32
    {
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for NodeContext (0x30 bytes, the node AABB first).
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint32 m_index;
        };
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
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
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > SphereCastW;
typedef hkcdDynamicTree::DefaultTree48Storage::NodeContext NodeContextT;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult hkcdDynamicQueries64::IfProcessChildren<SphereCastW, hkcdDynamicTree::DefaultTree48Storage>::call<NodeContextT>(
    SphereCastW& q, const NodeContextT* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
}   // namespace f4m_141f37330

// @f4 0x141f377c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>    hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f377d0 {
// src: PC_PDB_2019 0x141f377d0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic), hkcdTreeQueriesInternals.inl:781 RayCastWrapper::processChildren
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext> (0x141f377d0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTree48Storage@hkcdDynamicTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@2@PEBUNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> >,class hkcdDynamicTree::DefaultTree48Storage>::Member::call<struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> > &,struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f377c0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdDynamicAabbTree.obj  (module hkcdDynamicAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      19 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    class DefaultTree48Storage;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
}
struct hkcdRay;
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
template<> struct WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:23  (size 0x30)
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:80  (size 0x30)
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:84  (size 0x1)
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:130  (size 0x18)
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:238  (size 0x18)
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:256  (size 0x18)
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83  (size 0x28)
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        struct NodeContext;
        // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:358  (size 0x30)
        struct NodeContext
        {
            hkAabb m_aabb;   // 0x0
            const hkcdDynamicTree::CodecRawUint* m_node;   // 0x20
            unsigned int m_index;   // 0x28
        };
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:514  (size 0x28)
    class DefaultTree48Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>
    {
    public:
    };
}
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(T0 & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DefaultTree48Storage hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 40 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage32 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 24 ? 1 : -1];
typedef hkcdDynamicTree::CodecRawUint hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 48 ? 1 : -1];
typedef hkcdDynamicTree::CodecRaw<unsigned int> hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 48 ? 1 : -1];
typedef char hkl_off7_m_aabb[offsetof(hkl_t7, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off7_m_parent[offsetof(hkl_t7, m_parent) == 32 ? 1 : -1];
typedef char hkl_off7_m_children[offsetof(hkl_t7, m_children) == 36 ? 1 : -1];
typedef hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 24 ? 1 : -1];
typedef hkcdDynamicTree::AnisotropicMetric hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 24 ? 1 : -1];
typedef char hkl_off10_m_nodes[offsetof(hkl_t10, m_nodes) == 0 ? 1 : -1];
typedef char hkl_off10_m_firstFree[offsetof(hkl_t10, m_firstFree) == 16 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_numLeaves[offsetof(hkl_t11, m_numLeaves) == 24 ? 1 : -1];
typedef char hkl_off11_m_path[offsetof(hkl_t11, m_path) == 28 ? 1 : -1];
typedef char hkl_off11_m_root[offsetof(hkl_t11, m_root) == 32 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 16 ? 1 : -1];
typedef char hkl_off12_m_collector[offsetof(hkl_t12, m_collector) == 0 ? 1 : -1];
typedef char hkl_off12_m_hasHit[offsetof(hkl_t12, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 80 ? 1 : -1];
typedef char hkl_off15_m_ray[offsetof(hkl_t15, m_ray) == 16 ? 1 : -1];
typedef char hkl_off15_m_selectResult[offsetof(hkl_t15, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkcdRay hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_origin[offsetof(hkl_t17, m_origin) == 0 ? 1 : -1];
typedef char hkl_off17_m_direction[offsetof(hkl_t17, m_direction) == 16 ? 1 : -1];
typedef char hkl_off17_m_invDirection[offsetof(hkl_t17, m_invDirection) == 32 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 48 ? 1 : -1];
typedef char hkl_off18_m_aabb[offsetof(hkl_t18, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off18_m_node[offsetof(hkl_t18, m_node) == 32 ? 1 : -1];
typedef char hkl_off18_m_index[offsetof(hkl_t18, m_index) == 40 ? 1 : -1];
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

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > RayCastQ;

// src: PC_PDB_2019 0x141f377d0
int IfProcessChildren_Member_call(RayCastQ& q, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f377d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f378f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storag   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f37900 {
// src: PC_PDB_2019 0x141f37900
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTree48Storage>>::processChildren: the ray cast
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

class hkcdDynamicTree
{
public:
    struct Codec32;

    struct DynamicStorage32
    {
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for NodeContext (0x30 bytes, the node AABB first).
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint32 m_index;
        };
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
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
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > SphereCastW;
typedef hkcdDynamicTree::DefaultTree48Storage::NodeContext NodeContextT;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<SphereCastW, hkcdDynamicTree::DefaultTree48Storage>::Member::call<NodeContextT>(SphereCastW& q, const NodeContextT* c)
{
    return q.processChildren<hkcdDynamicTree::DefaultTree48Storage>(c);
}
}   // namespace f4m_141f37900
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f37f70
// hkAllocateStack<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage> >   hkmemoryrouter.h:370
namespace f4m_141f37f80 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141f37f80)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141f37f80 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_141f37f80* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_141f37f80* s = reinterpret_cast<StackAlloc_141f37f80*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_141f37f80

// @f4 0x141f37fc0
// hkDeallocateStack<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage> >   hkmemoryrouter.h:383
namespace f4m_141f37fd0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f37fd0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141f37fd0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_141f37fd0* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_141f37fd0* s = reinterpret_cast<StackAlloc_141f37fd0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_141f37fd0

// @f4 0x141f38030
// hkcdAabbTree_castRay<hkcdDynamicTree::DefaultTree48Storage>   hkcdaabbtreeinternals.h:53
namespace f4m_141f38040 {
namespace hkcdDynamicTree { class DefaultTree48Storage; }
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

// src: PC_PDB_2019 0x141f38040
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
template unsigned int hkcdAabbTree_castRay<hkcdDynamicTree::DefaultTree48Storage>(
    const void*, const hkVector4f&, const hkVector4f&, hkcdAabbTreeQueries::RaycastCollector*);
}   // namespace f4m_141f38040

// @f4 0x141f38100
// hkcdAabbTree_castSphere<hkcdDynamicTree::DefaultTree48Storage>   hkcdaabbtreeinternals.h:64
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f38110 {
namespace hkMath
{
extern "C" __declspec(align(16)) const int32_t hkMath_hkSse_floatTwo[4];
}
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo

namespace hkcdDynamicTree
{
class DefaultTree48Storage;  // src: PC_PDB_2019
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
unsigned int hkcdAabbTree_castSphere<hkcdDynamicTree::DefaultTree48Storage>(
    const void* treePtr, const hkVector4f& start, const hkVector4f& end,
    const hkSimdFloat32& radius, hkcdAabbTreeQueries::RaycastCollector* collector)
{
    typedef hkcdDynamicTree::DefaultTree48Storage Tree;
    WrappedRaycastQuery<Tree> wrq(collector);
    hkcdRay ray;
    ray.setEndPoints(start, end, DAT_143828480);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::sphereCast(
        *static_cast<const Tree*>(treePtr), ray, radius, wrq);
    return wrq.m_numHits;
}
}   // namespace f4m_141f38110
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f381e0
// hkcdAabbTree_getAllPairs<hkcdDynamicTree::DefaultTree48Storage>   hkcdaabbtreeinternals.h:235
namespace f4m_141f381f0 {
void hkcdTreeQueries_allPairs(void* owner, void* value, void* valuePtr);

void hkcdAabbTree_getAllPairs_f(void* owner, void* value, void* third)
{
    void* saved = owner;
    saved = third;
    hkcdTreeQueries_allPairs(owner, value, &saved);
}
}   // namespace f4m_141f381f0

// @f4 0x141f38200
// hkcdAabbTree_getAllPairs<hkcdDynamicTree::DefaultTree48Storage>   hkcdaabbtreeinternals.h:223
namespace f4m_141f38210 {
void hkcdTreeQueries_allPairs_2(uint8_t*, uint8_t*);
void hkcdAabbTree_getAllPairs_2(uint64_t a0, uint64_t a1)
{
    uint64_t t = a0;
    a0 = a1;
    hkcdTreeQueries_allPairs_2((uint8_t*)t, (uint8_t*)&a0);
}
}   // namespace f4m_141f38210

// @f4 0x141f38220
// hkcdAabbTree_getClosestPoint<hkcdDynamicTree::DefaultTree48Storage>   hkcdaabbtreeinternals.h:188
namespace f4m_141f38230 {
// src: PC_PDB_2019 0x141f38230

class hkSimdFloat32;

class hkVector4f {
public:
    __m128 m_quad;

    inline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }

    inline void setW(const hkSimdFloat32& w);
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    inline hkSimdFloat32 operator*(const hkSimdFloat32& other) const {
        hkSimdFloat32 res;
        res.m_real = _mm_mul_ps(m_real, other.m_real);
        return res;
    }
};

inline void hkVector4f::setW(const hkSimdFloat32& w) {
    m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_real), _MM_SHUFFLE(3, 0, 1, 0));
}

namespace hkcdAabbTreeQueries {
    class ClosestPointCollector {
    public:
        virtual ~ClosestPointCollector();
    };
}

namespace hkcdDynamicTree {
    class DefaultTree48Storage {};
}

template <typename TreeStorage>
struct WrappedClosestPointQuery {
    unsigned int m_key;
    hkVector4f m_point;
    hkcdAabbTreeQueries::ClosestPointCollector* m_collector;

    inline WrappedClosestPointQuery(hkcdAabbTreeQueries::ClosestPointCollector* collector)
        : m_key(0xffffffff), m_collector(collector) {}
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic {};
}

template <typename Stack, int N, int M>
class hkcdTreeQueries {
public:
    template <typename TreeStorage, typename Query>
    static hkSimdFloat32 closest(
        TreeStorage const& tree,
        hkVector4f const& point,
        Query& query,
        hkSimdFloat32 const& maxDistanceSquared);
};

template <typename TreeStorage>
unsigned int hkcdAabbTree_getClosestPoint(
    void const* treePtr,
    hkVector4f const& point,
    hkSimdFloat32 const& maxDistance,
    hkcdAabbTreeQueries::ClosestPointCollector* collector,
    hkVector4f& closestPointOut)
{
    WrappedClosestPointQuery<TreeStorage> query(collector);
    query.m_point = point;
    hkSimdFloat32 distanceSquared = maxDistance * maxDistance;
    query.m_point.setW(distanceSquared);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        *reinterpret_cast<TreeStorage const*>(treePtr),
        point,
        query,
        distanceSquared);

    closestPointOut = query.m_point;
    return query.m_key;
}

template unsigned int hkcdAabbTree_getClosestPoint<hkcdDynamicTree::DefaultTree48Storage>(
    void const*,
    hkVector4f const&,
    hkSimdFloat32 const&,
    hkcdAabbTreeQueries::ClosestPointCollector*,
    hkVector4f&);
}   // namespace f4m_141f38230

// @f4 0x141f38290
// hkcdAabbTree_queryAabb<hkcdDynamicTree::DefaultTree48Storage>   hkcdaabbtreeinternals.h:94
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141f382a0 {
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

namespace hkcdDynamicTree {
    class DefaultTree48Storage {
    public:
        typedef unsigned int NodeHandle;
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

// src: PC_PDB_2019 0x141f382a0
template <>
void hkcdAabbTree_queryAabb<hkcdDynamicTree::DefaultTree48Storage>(const void* treePtr, const hkAabb& aabb, hkcdAabbTreeQueries::AabbCollector* collector) throw()
{
    const hkcdDynamicTree::DefaultTree48Storage& tree = *static_cast<const hkcdDynamicTree::DefaultTree48Storage*>(treePtr);
    WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> waq(collector);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(tree, aabb, waq);
}
}   // namespace f4m_141f382a0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141f38600
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >::processChildren<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree   hkcdtreequeriesinternals.inl:799
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f38610 {
// twin propagate: copied from matched 0x141f377d0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f377d0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic), hkcdTreeQueriesInternals.inl:781 RayCastWrapper::processChildren
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext> (0x141f377d0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTree48Storage@hkcdDynamicTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@2@PEBUNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> >,class hkcdDynamicTree::DefaultTree48Storage>::Member::call<struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> > &,struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f377c0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdDynamicAabbTree.obj  (module hkcdDynamicAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      19 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    class DefaultTree48Storage;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
}
struct hkcdRay;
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
template<> struct WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:23  (size 0x30)
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:80  (size 0x30)
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:84  (size 0x1)
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:130  (size 0x18)
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:238  (size 0x18)
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:256  (size 0x18)
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83  (size 0x28)
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        struct NodeContext;
        // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:358  (size 0x30)
        struct NodeContext
        {
            hkAabb m_aabb;   // 0x0
            const hkcdDynamicTree::CodecRawUint* m_node;   // 0x20
            unsigned int m_index;   // 0x28
        };
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:514  (size 0x28)
    class DefaultTree48Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>
    {
    public:
    };
}
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(T0 & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DefaultTree48Storage hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 40 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage32 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 24 ? 1 : -1];
typedef hkcdDynamicTree::CodecRawUint hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 48 ? 1 : -1];
typedef hkcdDynamicTree::CodecRaw<unsigned int> hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 48 ? 1 : -1];
typedef char hkl_off7_m_aabb[offsetof(hkl_t7, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off7_m_parent[offsetof(hkl_t7, m_parent) == 32 ? 1 : -1];
typedef char hkl_off7_m_children[offsetof(hkl_t7, m_children) == 36 ? 1 : -1];
typedef hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 24 ? 1 : -1];
typedef hkcdDynamicTree::AnisotropicMetric hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 24 ? 1 : -1];
typedef char hkl_off10_m_nodes[offsetof(hkl_t10, m_nodes) == 0 ? 1 : -1];
typedef char hkl_off10_m_firstFree[offsetof(hkl_t10, m_firstFree) == 16 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_numLeaves[offsetof(hkl_t11, m_numLeaves) == 24 ? 1 : -1];
typedef char hkl_off11_m_path[offsetof(hkl_t11, m_path) == 28 ? 1 : -1];
typedef char hkl_off11_m_root[offsetof(hkl_t11, m_root) == 32 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 16 ? 1 : -1];
typedef char hkl_off12_m_collector[offsetof(hkl_t12, m_collector) == 0 ? 1 : -1];
typedef char hkl_off12_m_hasHit[offsetof(hkl_t12, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 80 ? 1 : -1];
typedef char hkl_off15_m_ray[offsetof(hkl_t15, m_ray) == 16 ? 1 : -1];
typedef char hkl_off15_m_selectResult[offsetof(hkl_t15, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkcdRay hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_origin[offsetof(hkl_t17, m_origin) == 0 ? 1 : -1];
typedef char hkl_off17_m_direction[offsetof(hkl_t17, m_direction) == 16 ? 1 : -1];
typedef char hkl_off17_m_invDirection[offsetof(hkl_t17, m_invDirection) == 32 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 48 ? 1 : -1];
typedef char hkl_off18_m_aabb[offsetof(hkl_t18, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off18_m_node[offsetof(hkl_t18, m_node) == 32 ? 1 : -1];
typedef char hkl_off18_m_index[offsetof(hkl_t18, m_index) == 40 ? 1 : -1];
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

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > RayCastQ;

// src: PC_PDB_2019 0x141f377d0
int hkcdTreeQueries_RayCastWrapper_processChildren(RayCastQ& q, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141f38610
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f38730
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >::processChildren<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicT   hkcdtreequeriesinternals.inl:1019
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f38740 {
// src: PC_PDB_2019 0x141f38740
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTree48Storage>>::processChildren: the ray cast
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

class hkcdDynamicTree
{
public:
    struct Codec32;

    struct DynamicStorage32
    {
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for NodeContext (0x30 bytes, the node AABB first).
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint32 m_index;
        };
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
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
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > SphereCastW;
typedef hkcdDynamicTree::DefaultTree48Storage::NodeContext NodeContextT;

template <>
template <>
template <>
int SphereCastW::processChildren<hkcdDynamicTree::DefaultTree48Storage, NodeContextT>(const NodeContextT* children)
{
    return hkcdSphereCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_141f38740
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f38890
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTr   hkcddynamictree.inl:1682
namespace f4m_141f388a0 {
struct hkAabb_141f388a0
{
    char m_min[16];
    char m_max[16];
};

struct LeafQuery_141f388a0
{
    virtual void Reserved0();
    virtual int processLeaf(uint32_t leafData, const hkAabb_141f388a0& aabb);
};

struct CodecRawUint_141f388a0
{
    char pad00[0x28];
    uint32_t m_data;                // 0x28

    uint32_t getLeafData() const { return m_data; }
};

struct NodeContext_141f388a0
{
    hkAabb_141f388a0 m_aabb;                // 0x00
    const CodecRawUint_141f388a0* m_node;   // 0x20
    uint32_t m_index;                       // 0x28
};

struct WrappedAabbQuery_141f388a0
{
    LeafQuery_141f388a0* m_query;

    int processLeaf(const NodeContext_141f388a0& leaf) { return m_query->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb); }
};

struct AabbOverlapsWithEarlyExitWrapper_141f388a0
{
    WrappedAabbQuery_141f388a0* m_query;    // 0x00
    uint32_t m_continue;                    // 0x08

    void processLeaf(const NodeContext_141f388a0& leaf) { m_continue = m_continue && m_query->processLeaf(leaf); }
};

void hkcdDynamicTree_Tree_processLeaf(const void* tree, AabbOverlapsWithEarlyExitWrapper_141f388a0& q, const NodeContext_141f388a0& leaf)
{
    q.processLeaf(leaf);
}
}   // namespace f4m_141f388a0

// @f4 0x141f38900
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >    hkcddynamictree.inl:1682
namespace f4m_141f38910 {
struct hkVector4f {
    __m128 m_quad;
};

struct hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hkSimdFloat32 {
    __m128 m_real;
};

namespace hkcdDynamicTree {
    struct CodecRawUint {
        hkAabb m_aabb;
        unsigned int m_children[2];
        unsigned int m_userData;
    };

    struct DynamicStorage32 {
        unsigned char m_pad[24];
    };

    class DefaultTree48Storage {};

    template <typename Storage>
    struct Tree : public Storage {
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned int m_root;

        struct NodeContext {
            hkAabb m_aabb;
            const CodecRawUint* m_node;
            unsigned int m_index;
        };

        template <typename Query>
        void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}

struct RayQueryTarget {
    virtual void unused0();
    virtual unsigned int processLeaf(unsigned int userData, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkSimdFloat32& maxFraction);
};

template <typename Storage>
struct WrappedRaycastQuery {
    RayQueryTarget* m_target;
    unsigned int m_flags;
};

struct hkcdTreeQueriesStacks {
    struct Dynamic {};
};

template <typename StackType, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct BaseWrapper {
        Query* m_query;
        unsigned char m_pad[8];
    };

    template <typename Query>
    struct RayCastWrapper : public BaseWrapper<Query> {
        hkcdRay m_ray;
        int m_selectResult;
    };
};

// src: PC_PDB_2019 0x141f38910
template <typename Storage>
template <typename Query>
void hkcdDynamicTree::Tree<Storage>::processLeaf(Query& q, const NodeContext& leaf) const
{
    WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>* query = q.m_query;
    RayQueryTarget* target = query->m_target;
    hkSimdFloat32 maxFraction;
    maxFraction.m_real = _mm_shuffle_ps(q.m_ray.m_direction.m_quad, q.m_ray.m_direction.m_quad, 0xff);
    query->m_flags |= target->processLeaf(leaf.m_node->m_userData, leaf, maxFraction);
    q.m_ray.m_direction.m_quad = _mm_shuffle_ps(
        q.m_ray.m_direction.m_quad,
        _mm_unpackhi_ps(q.m_ray.m_direction.m_quad, maxFraction.m_real),
        0xc4);
}

template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf<
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >& q,
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf) const;
}   // namespace f4m_141f38910

// @f4 0x141f38960
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>   hkcddynamictree.inl:1682
namespace f4m_141f38970 {
namespace hkcdDynamicTree {

struct DynamicStorage32
{
    struct Node
    {
        hkAabb m_aabb;
        hkUint32 m_parent;
        hkUint32 m_left;
        hkUint32 m_leafData;
    };
};

template <class Storage>
struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const typename Storage::Node* m_node;
    };

    template <class Query>
    void processLeaf(Query& query, const NodeContext& context) const;
};

class DefaultTree48Storage
{
public:
    typedef Tree<DynamicStorage32>::NodeContext NodeContext;
};

} // namespace hkcdDynamicTree

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
};

template <class Tree>
struct WrappedRaycastQuery
{
    struct Collector
    {
        virtual ~Collector();
        virtual hkUint32 processLeaf(hkUint32 leafData, const typename Tree::NodeContext& context,
                                    hkSimdFloat32& fraction) = 0;
    };

    Collector* m_collector;
    hkUint32 m_hit;

    void processLeaf(const typename Tree::NodeContext& context, hkcdRay& ray)
    {
        hkSimdFloat32 fraction = ray.m_direction.getComponent<3>();
        m_hit |= m_collector->processLeaf(context.m_node->m_leafData, context, fraction);
        ray.m_direction.setXYZ_W(ray.m_direction, fraction);
    }
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    template <class Query>
    struct SphereCastWrapper
    {
        Query& m_query;
        hkcdRay m_ray;
    };
};

// src: PC_PDB_2019 0x141f38970
template <>
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>>& query,
    const NodeContext& context) const
{
    query.m_query.processLeaf(context, query.m_ray);
}
}   // namespace f4m_141f38970

// @f4 0x141f389d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> >::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::Dyn   hkcdtreequeriesinternals.inl:539
namespace f4m_141f389e0 {
namespace hkcdDynamicTree {

struct DynamicStorage32
{
    struct Node
    {
        hkAabb m_aabb;
        hkUint32 m_parent;
        hkUint32 m_left;
        hkUint32 m_leafData;
    };
};

template <class Storage>
struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const typename Storage::Node* m_node;
    };
};

class DefaultTree48Storage
{
public:
    typedef Tree<DynamicStorage32>::NodeContext NodeContext;
};

} // namespace hkcdDynamicTree

template <class Tree>
struct WrappedAabbQuery
{
    struct Collector
    {
        virtual ~Collector();
        virtual hkBool32 processLeaf(hkUint32 leafData, const typename Tree::NodeContext& context) = 0;
    };

    Collector* m_collector;

    template <class Context>
    hkBool32 processLeaf(const Context& context)
    {
        const hkUint32 leafData = context.m_node->m_leafData;
        return m_collector->processLeaf(leafData, context);
    }
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    template <class Query>
    struct AabbOverlapsWithEarlyExitWrapper
    {
        Query& m_query;
        hkBool32 m_continue;

        template <class Context>
        void processLeaf(const Context& context);
    };
};

// src: PC_PDB_2019 0x141f389e0
template <>
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<
    WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> >::processLeaf(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context)
{
    m_continue = m_continue && m_query.processLeaf(context);
}
}   // namespace f4m_141f389e0

// @f4 0x141f38a30
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>:   hkcdtreequeriesinternals.inl:828
namespace f4m_141f38a40 {
struct Holder_141f38a40 {
    virtual void unk00() = 0;
    virtual uint32_t unk08(uint32_t arg, void* source, __m128* w) = 0;
};

struct Inner_141f38a40 {
    Holder_141f38a40* holder;       
    uint32_t flags;                 
};

struct BSub_141f38a40 {
    uint8_t unk00[0x28];            
    uint32_t value;                 
};

struct BStruct_141f38a40 {
    uint8_t unk00[0x20];            
    BSub_141f38a40* unk20;          
};

struct Outer_141f38a40 {
    Inner_141f38a40* inner;         
    uint8_t unk08[0x18];            
    __m128 vec;                     
};

void hkcdTreeQueries_RayCastWrapper_processLeaf(Outer_141f38a40* outer, BStruct_141f38a40* source)
{
    __m128 vec = outer->vec;
    Inner_141f38a40* inner = outer->inner;
    BSub_141f38a40* sub = source->unk20;
    Holder_141f38a40* holder = inner->holder;
    __m128 w = _mm_shuffle_ps(vec, vec, 0xff);
    uint32_t value = sub->value;
    uint32_t result = holder->unk08(value, source, &w);
    inner->flags |= result;
    __m128 reloaded = outer->vec;
    __m128 temp = _mm_unpackhi_ps(reloaded, w);
    outer->vec = _mm_shuffle_ps(reloaded, temp, 0xc4);
}
}   // namespace f4m_141f38a40

// @f4 0x141f38a90
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage3   hkcdtreequeriesinternals.inl:1050
namespace f4m_141f38aa0 {
// src: PC_PDB_2019 0x141f38aa0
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
    void processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius);
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class S>
void WrappedRaycastQuery<S>::processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius)
{
    hkSimdFloat32 fraction;
    fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
    m_hasHit |= m_collector->processLeaf(leaf.m_node->m_data, leaf.m_aabb, fraction);
    __m128 d = ray.m_direction.m_quad;
    ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
}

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

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&);
}   // namespace f4m_141f38aa0

// @f4 0x141f38b00
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdDynamicTree::DefaultTree48Storage,hkcdTreeQueriesStacks::   hkcdtreequeriesinternals.inl:319
namespace f4m_141f38b10 {
struct hkAabb
{
    float min[4];
    float max[4];
};

namespace hkcdDynamicTree
{
    struct CodecRawUint
    {
        char pad[0x28];
        unsigned int m_value;

        unsigned int getLeafData() const { return m_value; }
    };
    struct DynamicStorage32 {};

    template <class S>
    struct Tree
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUint* m_node;
            unsigned int m_index;
        };

        template <class Q>
        void processLeaf(Q& q, const NodeContext& leaf) const { q.processLeaf(leaf); }
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
    {
    public:
        char data[40];
    };
}

namespace hkcdTreeQueriesStacks
{
    template <int N, class T>
    struct Dynamic
    {
        T data[N];
    };
}

class hkCollector
{
public:
    virtual void dummy0();
    virtual int collect(unsigned int index, const hkAabb& aabb);
};

class hkCollectorOwner
{
public:
    hkCollector* collector;
};

template <class Storage>
struct WrappedAabbQuery
{
    hkCollector* collector;

    int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
    {
        return collector->collect(leaf.m_node->getLeafData(), leaf.m_aabb);
    }
};

template <template <int, class> class Stack, int N, int M>
struct hkcdTreeQueries
{
    template <class Q>
    struct BaseWrapper
    {
        Q* m_query;
    };

    template <class Q>
    struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<Q>
    {
        unsigned int m_continue;
        hkAabb m_aabb;

        void processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
        {
            m_continue = m_continue && this->m_query->processLeaf(leaf);
        }
    };

    template <class T, int Dummy>
    struct UnaryTrampoline
    {
        template <class Storage, class S, class Q>
        static void processLeaf(const Storage& tree, S&, Q& query,
                                const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context);
    };
};

// src: PC_PDB_2019 0x141f38b10
template <template <int, class> class Stack, int N, int M>
template <class T, int Dummy>
template <class Storage, class S, class Q>
void hkcdTreeQueries<Stack, N, M>::UnaryTrampoline<T, Dummy>::processLeaf(const Storage& tree, S&, Q& query,
        const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context)
{
    tree.processLeaf(query, context);
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<hkcdDynamicTree::DefaultTree48Storage, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> > >(const hkcdDynamicTree::DefaultTree48Storage&, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> >&, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&);
}   // namespace f4m_141f38b10

// @f4 0x141f38b70
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdDynamicTree::DefaultTree48Storage,hkcdTreeQueriesStacks::   hkcdtreequeriesinternals.inl:319
namespace f4m_141f38b80 {
struct Object_141f38b80
{
    virtual void unk00() = 0;
    virtual uint32_t calculate(int value, void* context, __m128& out) = 0;
};

struct Holder_141f38b80
{
    Object_141f38b80* object;            
    uint32_t flags;                      
    uint32_t unk0c;                      
};

struct ValueHolder_141f38b80
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    int32_t value;                       
};

struct Context_141f38b80
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t valueHolderAddress;         
};

struct Wrapper_141f38b80
{
    Holder_141f38b80* holder;            
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    __m128 vec;                          
};

void hkcdTreeQueries_UnaryTrampoline_processLeaf(void* unused1, void* unused2, Wrapper_141f38b80* wrapper, Context_141f38b80* context)
{
    Holder_141f38b80* holder = wrapper->holder;
    __m128 original = wrapper->vec;
    uint64_t valueHolderAddress = context->valueHolderAddress;
    Object_141f38b80* object = holder->object;

    __m128 out = _mm_shuffle_ps(original, original, 0xff);
    int value = ((ValueHolder_141f38b80*)valueHolderAddress)->value;
    uint32_t result = object->calculate(value, context, out);
    holder->flags |= result;

    __m128 fresh = wrapper->vec;
    __m128 mixed = _mm_unpackhi_ps(fresh, out);
    fresh = _mm_shuffle_ps(fresh, mixed, 0xc4);
    wrapper->vec = fresh;
}
}   // namespace f4m_141f38b80

// @f4 0x141f38bd0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdDynamicTree::DefaultTree48Storage,hkcdTreeQueriesStacks::   hkcdtreequeriesinternals.inl:319
namespace f4m_141f38be0 {
struct Object_141f38be0
{
    virtual void unk00() = 0;
    virtual uint32_t unk08(int value, void* context, __m128& out) = 0;
};

struct Holder_141f38be0
{
    Object_141f38be0* object;            
    uint32_t flags;                      
    uint32_t unk0c;                      
};

struct ValueHolder_141f38be0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    int32_t value;                       
};

struct Context_141f38be0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t valueHolderAddress;         
};

struct Wrapper_141f38be0
{
    Holder_141f38be0* holder;            
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    __m128 vec;                          
};

void hkcdTreeQueries_UnaryTrampoline_processLeaf_2(void* unused1, void* unused2, Wrapper_141f38be0* wrapper, Context_141f38be0* context)
{
    Holder_141f38be0* holder = wrapper->holder;
    __m128 original = wrapper->vec;
    uint64_t valueHolderAddress = context->valueHolderAddress;
    Object_141f38be0* object = holder->object;

    __m128 out = _mm_shuffle_ps(original, original, 0xff);
    int value = ((ValueHolder_141f38be0*)valueHolderAddress)->value;
    uint32_t result = object->unk08(value, context, out);
    holder->flags |= result;

    __m128 fresh = wrapper->vec;
    __m128 mixed = _mm_unpackhi_ps(fresh, out);
    fresh = _mm_shuffle_ps(fresh, mixed, 0xc4);
    wrapper->vec = fresh;
}
}   // namespace f4m_141f38be0

// @f4 0x141f38c30
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AllPairsWrapper<WrappedAllPairsQuery<hkcdDynamicTree::DefaultTree48Storage> >::processLeaves<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage   hkcdtreequeriesinternals.inl:1265
namespace f4m_141f38c40 {
struct InnerContext {
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Context {
    uint8_t unknown000[0x20];
    InnerContext* unknown020;
};

struct Target {
    virtual void unknown000();
    virtual void unknown008(uint32_t firstValue, Context* context, uint32_t secondValue, Context* source);
};

struct Holder {
    Target* unknown000;
};

struct Wrapper {
    Holder* unknown000;
};

void hkcdTreeQueries_AllPairsWrapper_processLeaves(Wrapper* wrapper, Context* context, Context* source)
{
    Holder* holder = wrapper->unknown000;
    InnerContext* inner = context->unknown020;
    Target* target = holder->unknown000;
    InnerContext* sourceInner = source->unknown020;
    uint32_t firstValue = inner->unknown028;
    target->unknown008(firstValue, context, sourceInner->unknown028, source);
}
}   // namespace f4m_141f38c40

// @f4 0x141f38fe0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::rayCast<hkcdDynamicTree::DefaultTree48Storage,WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >   hkcdtreequeries.inl:333
namespace f4m_141f38ff0 {
namespace hkcdDynamicTree { class DefaultTree48Storage; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction)
    {
        hkVector4f direction;
        direction.setSub(end, start);
        direction.setXYZ_W(direction, fraction);
        direction.zeroIfTrue(direction.equalZero());
        hkVector4f inverse;
        inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_origin = start;
        m_direction = direction;
        m_invDirection = inverse;
    }
};

template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree&, const hkcdRay&, Query&);
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkVector4f& from, const hkVector4f& to,
                                 Query& query, const hkSimdFloat32& fraction);
};

// src: PC_PDB_2019 0x141f38ff0
template <class Stack, int Capacity, int Flags>
template <class Tree, class Query>
hkSimdFloat32 hkcdTreeQueries<Stack, Capacity, Flags>::rayCast(const Tree& tree, const hkVector4f& from,
                                                               const hkVector4f& to, Query& query,
                                                               const hkSimdFloat32& fraction)
{
    hkcdRay ray;
    ray.setEndPoints(from, to, fraction);
    return rayCast(tree, ray, query);
}
template hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast<
    hkcdDynamicTree::DefaultTree48Storage, WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >(
    const hkcdDynamicTree::DefaultTree48Storage&, const hkVector4f&, const hkVector4f&,
    WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>&, const hkSimdFloat32&);
}   // namespace f4m_141f38ff0

// @f4 0x141f39250
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::tryInsert<unsigned int>   hkcddynamictree.inl:165
namespace f4m_141f39260 {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
  struct MetricData {
    hkVector4f m_center, m_extent;
    explicit MetricData(const hkAabb &box) {
      m_center.setAdd(box.m_max, box.m_min);
      m_extent.setSub(box.m_max, box.m_min);
    }
  };
  template <class Codec>
  int metricSelect(const MetricData &leaf, const Codec *__restrict a,
                   const Codec *__restrict b) const {
    hkVector4f cx, cy, ex, ey;
    const hkAabb ax = a->m_aabb, ay = b->m_aabb;
    ax.getCenter2(cx);
    ax.getExtents(ex);
    ay.getCenter2(cy);
    ay.getExtents(ey);
    cx.sub(leaf.m_center);
    ex.add(leaf.m_extent);
    cy.sub(leaf.m_center);
    ey.add(leaf.m_extent);
    return (ex.horizontalAdd<3>() * cx.lengthSquared<3>()) >
           (ey.horizontalAdd<3>() * cy.lengthSquared<3>());
  }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent;
  Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
  hkArray<Codec> m_nodes;
  NodeId m_firstFree;
  hkResult reserveNodes(int count);
  NodeId allocateNode() {
    if (!m_firstFree)
      reserveNodes(1);
    NodeId result = m_firstFree;
    m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
    return result;
  }
  Codec &node(NodeId id) { return m_nodes.begin()[id]; }
  NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  NodeId m_root;
  template <class Key>
  NodeId tryInsert(const hkAabb &bounds, Key key, hkResult &result);
};
// src: PC_PDB_2019 0x141f39260
template <>
template <>
NodeId Tree<DynamicStorage32>::tryInsert<unsigned>(const hkAabb &aabb,
                                                   unsigned data,
                                                   hkResult &res) {
  if (!m_firstFree && reserveNodes(1) != HK_SUCCESS) {
    res = HK_FAILURE;
    return ~NodeId(0);
  }
  NodeId leaf = m_firstFree;
  m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(leaf)]);
  res = HK_SUCCESS;
  Node &entry = node(leaf);
  entry.m_children[0] = 0;
  entry.m_children[1] = data;
  entry.m_aabb = aabb;
  hkAabb bounds = node(leaf).m_aabb;
  NodeId root = m_root;
  if (root) {
    NodeId branch = allocateNode();
    Node *sibling = &node(root);
    Node *parent = &node(branch);
    NodeId left;
    while ((left = sibling->m_children[0]) != 0) {
      Node *children[2] = {&node(left), &node(sibling->m_children[1])};
      sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
      AnisotropicMetric::MetricData metric(bounds);
      sibling = children[metricSelect(metric, children[0], children[1]) != 0];
    }
    NodeId parentId = id(parent);
    if (sibling->m_parent) {
      NodeId old = sibling->m_parent;
      const bool right = node(old).m_children[1] == id(sibling);
      node(old).m_children[right] = parentId;
    } else {
      m_root = parentId;
    }
    parent->m_parent = sibling->m_parent;
    parent->m_children[0] = id(sibling);
    parent->m_children[1] = leaf;
    sibling->m_parent = parentId;
    node(leaf).m_parent = parentId;
    const hkAabb siblingBounds = sibling->m_aabb;
    parent->m_aabb.setUnion(siblingBounds, bounds);
  } else {
    m_root = leaf;
    node(leaf).m_parent = 0;
  }
  ++m_numLeaves;
  return leaf;
}
} // namespace hkcdDynamicTree
}   // namespace f4m_141f39260

// @f4 0x141f39590
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::DefaultTree48Storage,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<WrappedAabbHitsQu   hkcdtreequeries.inl:84
namespace f4m_141f395a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f395a0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f395a0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f395a0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f395a0;

struct DynamicStack_141f395a0 {
    Slot_141f395a0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f395a0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f395a0(int32_t cap);
    __forceinline ~DynamicStack_141f395a0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f395a0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f395a0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f395a0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f395a0(hkLifoAllocator_141f395a0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f395a0(hkLifoAllocator_141f395a0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f395a0::DynamicStack_141f395a0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f395a0* alloc = (hkLifoAllocator_141f395a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f395a0) + 0x7f) & ~0x7f;
    Slot_141f395a0* p = (Slot_141f395a0*)FastBlockAlloc_141f395a0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f395a0::~DynamicStack_141f395a0() {
    Slot_141f395a0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f395a0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f395a0* alloc = (hkLifoAllocator_141f395a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f395a0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f395a0));
    }
}

extern "C" void hkcdTreeQueries_unary(const void* tree, DynamicStack_141f395a0& stack, void* query);

// src: PC_PDB_2019 0x141f395a0
void unary_141f395a0(const void* tree, void* query) {
    DynamicStack_141f395a0 stack(64);
    hkcdTreeQueries_unary(tree, stack, query);
}
}   // namespace f4m_141f395a0

// @f4 0x141f396c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::DefaultTree48Storage,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuer   hkcdtreequeries.inl:84
namespace f4m_141f396d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f396d0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f396d0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f396d0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f396d0;

struct DynamicStack_141f396d0 {
    Slot_141f396d0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f396d0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f396d0(int32_t cap);
    __forceinline ~DynamicStack_141f396d0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f396d0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f396d0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f396d0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f396d0(hkLifoAllocator_141f396d0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f396d0(hkLifoAllocator_141f396d0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f396d0::DynamicStack_141f396d0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f396d0* alloc = (hkLifoAllocator_141f396d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f396d0) + 0x7f) & ~0x7f;
    Slot_141f396d0* p = (Slot_141f396d0*)FastBlockAlloc_141f396d0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f396d0::~DynamicStack_141f396d0() {
    Slot_141f396d0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f396d0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f396d0* alloc = (hkLifoAllocator_141f396d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f396d0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f396d0));
    }
}

extern "C" void hkcdTreeQueries_unary_2(const void* tree, DynamicStack_141f396d0& stack, void* query);

// src: PC_PDB_2019 0x141f396d0
void unary_141f396d0(const void* tree, void* query) {
    DynamicStack_141f396d0 stack(64);
    hkcdTreeQueries_unary_2(tree, stack, query);
}
}   // namespace f4m_141f396d0

// @f4 0x141f397f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::DefaultTree48Storage,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<WrappedClosestPointQuery   hkcdtreequeries.inl:84
namespace f4m_141f39800 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f39800 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f39800 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f39800*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f39800;

struct DynamicStack_141f39800 {
    Slot_141f39800* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f39800* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f39800(int32_t cap);
    __forceinline ~DynamicStack_141f39800();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f39800 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f39800* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f39800* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f39800(hkLifoAllocator_141f39800* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f39800(hkLifoAllocator_141f39800* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f39800::DynamicStack_141f39800(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f39800* alloc = (hkLifoAllocator_141f39800*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f39800) + 0x7f) & ~0x7f;
    Slot_141f39800* p = (Slot_141f39800*)FastBlockAlloc_141f39800(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f39800::~DynamicStack_141f39800() {
    Slot_141f39800* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f39800) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f39800* alloc = (hkLifoAllocator_141f39800*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f39800(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f39800));
    }
}

extern "C" void hkcdTreeQueries_unary_3(const void* tree, DynamicStack_141f39800& stack, void* query);

// src: PC_PDB_2019 0x141f39800
void unary_141f39800(const void* tree, void* query) {
    DynamicStack_141f39800 stack(64);
    hkcdTreeQueries_unary_3(tree, stack, query);
}
}   // namespace f4m_141f39800

// @f4 0x141f3aae0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::DefaultTree48Storage,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynami   hkcdtreequeries.inl:84
namespace f4m_141f3aaf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f3aaf0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f3aaf0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f3aaf0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f3aaf0;

struct DynamicStack_141f3aaf0 {
    Slot_141f3aaf0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f3aaf0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f3aaf0(int32_t cap);
    __forceinline ~DynamicStack_141f3aaf0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141f3aaf0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141f3aaf0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141f3aaf0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f3aaf0(hkLifoAllocator_141f3aaf0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f3aaf0(hkLifoAllocator_141f3aaf0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141f3aaf0::DynamicStack_141f3aaf0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f3aaf0* alloc = (hkLifoAllocator_141f3aaf0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f3aaf0) + 0x7f) & ~0x7f;
    Slot_141f3aaf0* p = (Slot_141f3aaf0*)FastBlockAlloc_141f3aaf0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f3aaf0::~DynamicStack_141f3aaf0() {
    Slot_141f3aaf0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f3aaf0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f3aaf0* alloc = (hkLifoAllocator_141f3aaf0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141f3aaf0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141f3aaf0));
    }
}

extern "C" void hkcdTreeQueries_unary_4(const void* tree, DynamicStack_141f3aaf0& stack, void* query);

// src: PC_PDB_2019 0x141f3aaf0
void unary_141f3aaf0(const void* tree, void* query) {
    DynamicStack_141f3aaf0 stack(64);
    hkcdTreeQueries_unary_4(tree, stack, query);
}
}   // namespace f4m_141f3aaf0

// @f4 0x141f3aca0
// hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage> >::Dynamic<64,hkcdTreeQuer   hkcdtreequeriesstacks.inl:61
namespace f4m_141f3acb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* p = m_cur;
        void* nextPtr = static_cast<char*>(p) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
inline T* hkAllocateStack(int n) {
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
template <typename T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
        T* p = n ? hkAllocateStack<T>(n) : 0;
        this->m_data = p;
        m_localMemory = p;
        this->m_capacityAndFlags = n | 0x80000000;
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};
namespace hkcdDynamicTree { class DefaultTree48Storage; }
template <template <int, class> class STACK, int N, int M>
struct hkcdTreeQueries {
    template <class A, class B>
    struct SlotPair { int m_a; int m_b; };
};
namespace hkcdTreeQueriesStacks {
template <int N, class T>
struct Dynamic {
    Dynamic(int reserve);
    hkLocalArray<T> m_stack;   // 00
};
}
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage, hkcdDynamicTree::DefaultTree48Storage> SlotPair48;

// src: PC_PDB_2019 0x141f3acb0
template <>
hkcdTreeQueriesStacks::Dynamic<64, SlotPair48>::Dynamic(int reserve) : m_stack(reserve > 64 ? reserve : 64) {}
}   // namespace f4m_141f3acb0

// @f4 0x141f3ae00
// hkLocalArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage> >::hkLocalArray<hkcdTreeQueries<hkcdTreeQueries   hklocalarray.h:35
namespace f4m_141f3ae10 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator_141f3ae10 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray_141f3ae10 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray_141f3ae10(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x141f3ae10
hkLocalArray_141f3ae10::hkLocalArray_141f3ae10(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint64_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator_141f3ae10* lifo = static_cast<hkLifoAllocator_141f3ae10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f3ae10

// @f4 0x141f3afc0
// hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage>,hkContainerHeapAllocator>::~hkArray<hkcdTreeQueries<   hkarray.inl:533
namespace f4m_141f3afd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f3afd0)

struct hkMemoryAllocator_141f3afd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f3afd0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f3afd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f3afd0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f3afd0<Elem_141f3afd0>;
}   // namespace f4m_141f3afd0

// @f4 0x141f3b0f0
// hkcdDynamicTree::DefaultTree48Storage::operator new   hkcddynamictree.h:518
namespace f4m_141f3b100 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdDynamicTree_DefaultTree48Storage_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_141f3b100

// @f4 0x141f3b120
// hkcdDynamicAabbTree::operator delete   hkcddynamicaabbtree.h:25
namespace f4m_141f3b130 {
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

void hkcdDynamicAabbTree_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f3b130

// @f4 0x141f3b180
// hkcdDynamicAabbTree::`scalar deleting destructor'
namespace f4m_141f3b190 {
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

extern void hkcdDynamicAabbTree_dtor(hkReferencedObject* self);

void* hkcdDynamicAabbTree_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkcdDynamicAabbTree_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141f3b190

// @f4 0x141f3b1e0
// hkArrayBase<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f3b1f0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f3b1f0

// @f4 0x141f3b240
// hkArrayBase<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage> >::_expandOne   hkarray.inl:361
namespace f4m_141f3b250 {
// src: PC_PDB_2019 0x141f3b250
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed_141f3b250
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f3b250
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_141f3b250>;
}   // namespace f4m_141f3b250

// @f4 0x141f3b2a0
// hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f3b2b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f3b2b0)

struct hkMemoryAllocator_141f3b2b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f3b2b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f3b2b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f3b2b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f3b2b0<Elem_141f3b2b0>;
}   // namespace f4m_141f3b2b0

// @f4 0x141f3b350
// hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage>,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141f3b360 {
struct QwordArray_141f3b360 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_141f3b360* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_141f3b360* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141f3b360

// @f4 0x141f3be20
// WrappedAabbHitsQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf   hkcdaabbtreeinternals.h:115
namespace f4m_141f3be30 {
struct Sub20 {
    char pad[0x28];
    int m_28;
};

struct Arg_141f3be30 {
    char pad[0x20];
    Sub20* m_20;
};

struct Obj_141f3be30 {
    hkArray<int, hkContainerTempAllocator>* m_arr;
    hkResult* m_res;

    void WrappedAabbHitsQuery_processLeaf(const Arg_141f3be30* arg);
};

void Obj_141f3be30::WrappedAabbHitsQuery_processLeaf(const Arg_141f3be30* arg) {
    if (*m_res == HK_SUCCESS) {
        hkResult res = m_arr->reserve(m_arr->getSize() + 1);
        if (res != HK_SUCCESS) {
            *m_res = HK_FAILURE;
            return;
        }
        int val = arg->m_20->m_28;
        m_arr->pushBackUnchecked(val);
    }
}
}   // namespace f4m_141f3be30

// @f4 0x141f3bee0
// WrappedClosestPointQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf   hkcdaabbtreeinternals.h:156
namespace f4m_141f3bef0 {
// src: PC_PDB_2019 0x141f3bef0
// WrappedClosestPointQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf

class hkSimdFloat32;

class hkVector4f {
public:
    __m128 m_quad;

    inline void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    inline void setMax(const hkVector4f& v) { m_quad = _mm_max_ps(m_quad, v.m_quad); }
    inline void setMin(const hkVector4f& v) { m_quad = _mm_min_ps(m_quad, v.m_quad); }
    inline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
    inline hkSimdFloat32 distanceToSquared(const hkVector4f& v) const;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    inline void operator=(const hkSimdFloat32& v) { m_real = v.m_real; }
    inline bool operator<(const hkSimdFloat32& v) const {
        return _mm_ucomilt_ss(m_real, v.m_real) != 0;
    }
};

inline hkSimdFloat32 hkVector4f::distanceToSquared(const hkVector4f& v) const {
    hkVector4f d;
    d.setSub(*this, v);
    hkSimdFloat32 r;
    __m128 s = _mm_mul_ps(d.m_quad, d.m_quad);
    __m128 a = _mm_shuffle_ps(s, s, 0x55);
    __m128 b = _mm_shuffle_ps(s, s, 0x00);
    __m128 c = _mm_shuffle_ps(s, s, 0xaa);
    a = _mm_add_ps(a, b);
    a = _mm_add_ps(a, c);
    r.m_real = a;
    return r;
}

namespace hkcdAabbTreeQueries {
struct ClosestPointCollector {
    virtual ~ClosestPointCollector();
    virtual hkSimdFloat32* process(
        hkSimdFloat32& scratch, unsigned int key, const void* leaf,
        const hkVector4f* point, hkVector4f* cp, hkSimdFloat32* distance);
};
}

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_index; };
struct DynamicStorage32;
template <typename Storage> class Tree;
template <> class Tree<DynamicStorage32> {
public:
    struct NodeContext {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}

struct WrappedClosestPointQuery {
    unsigned int m_bestIndex;
    char pad0[12];
    hkVector4f m_closestPoint;
    hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext NodeContext;

extern "C" unsigned int WrappedClosestPointQuery_processLeaf(
    WrappedClosestPointQuery* this_,
    const NodeContext& leaf,
    const hkVector4f& point,
    hkSimdFloat32& distanceSquared)
{
    hkVector4f cp = point;
    hkSimdFloat32 dsq;

    if (this_->m_collector) {
        const hkcdDynamicTree::CodecRawUint* node = leaf.m_node;
        unsigned int key = node->m_index;
        hkcdAabbTreeQueries::ClosestPointCollector* c = this_->m_collector;
        hkSimdFloat32 scratch;
        dsq = *c->process(scratch, key, &leaf, &point, &cp, &distanceSquared);
    } else {
        cp.setMax(leaf.m_aabbMin);
        cp.setMin(leaf.m_aabbMax);
        dsq = cp.distanceToSquared(point);
    }

    if (dsq < distanceSquared) {
        distanceSquared = dsq;
        this_->m_closestPoint = cp;
        this_->m_bestIndex = leaf.m_node->m_index;
    }
    return 1;
}
}   // namespace f4m_141f3bef0

// @f4 0x141f3bfa0
// WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf   hkcdaabbtreeinternals.h:34
namespace f4m_141f3bfb0 {
struct State_141f3bfb0;
struct Source_141f3bfb0;

struct Object_141f3bfb0 {
    virtual void unk00();
    virtual uint32_t unk08(uint32_t value, Source_141f3bfb0* source, __m128* output);
};

struct State_141f3bfb0 {
    Object_141f3bfb0* object;              
    uint32_t flags;                        
};

struct SubObject_141f3bfb0 {
    uint8_t unk00[0x28];                   
    uint32_t value;                        
};

struct Source_141f3bfb0 {
    uint8_t unk00[0x20];                   
    SubObject_141f3bfb0* subObject;        
};

struct Data_141f3bfb0 {
    uint8_t unk00[0x10];                   
    __m128 vector;                         
};

uint32_t WrappedRaycastQuery_processLeaf(State_141f3bfb0* state, Source_141f3bfb0* source, Data_141f3bfb0* data)
{
    __m128 original = data->vector;
    __m128 broadcast = _mm_shuffle_ps(original, original, 0xff);
    __m128 output;
    _mm_store_ps(reinterpret_cast<float*>(&output), broadcast);

    Object_141f3bfb0* object = state->object;
    uint32_t result = object->unk08(source->subObject->value, source, &output);
    state->flags |= result;

    __m128 current = data->vector;
    __m128 unpacked = _mm_unpackhi_ps(current, output);
    current = _mm_shuffle_ps(current, unpacked, 0xc4);
    data->vector = current;

    return result;
}
}   // namespace f4m_141f3bfb0

// @f4 0x141f3c000
// WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf   hkcdaabbtreeinternals.h:42
namespace f4m_141f3c010 {
// src: PC_PDB_2019 0x141f3c010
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
    void processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius);
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class S>
void WrappedRaycastQuery<S>::processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius)
{
    hkSimdFloat32 fraction;
    fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
    m_hasHit |= m_collector->processLeaf(leaf.m_node->m_data, leaf.m_aabb, fraction);
    __m128 d = ray.m_direction.m_quad;
    ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
}

template void WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&, hkcdRay&, hkSimdFloat32&);
}   // namespace f4m_141f3c010

// @f4 0x141f3c060
// WrappedAllPairsQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaves   hkcdaabbtreeinternals.h:211
namespace f4m_141f3c070 {
typedef unsigned int hkUint32;

// Axis-aligned bounding box: min and max corners, each padded to a 16-byte lane.
struct hkAabb
{
    float m_min[4];
    float m_max[4];
};

namespace hkcdDynamicTree
{
    // Storage node of the dynamic tree: a bounding box followed by the packed payload
    // (child indices for internal nodes, the caller's key for leaves).
    class CodecRawUint
    {
    public:
        hkAabb m_aabb;          // 0x00
        hkUint32 m_index;       // 0x20
        hkUint32 m_flags;       // 0x24
        hkUint32 m_key;         // 0x28
    };

    struct DynamicStorage32
    {
    };

    struct DefaultTree48Storage
    {
    };

    template <class STORAGE>
    class Tree
    {
    public:
        // A node visited by a query, with the box and index it was reached with.
        struct NodeContext
        {
            hkAabb m_aabb;              // 0x00
            const CodecRawUint* m_node; // 0x20
            hkUint32 m_index;           // 0x28
        };
    };
}

namespace hkcdAabbTreeQueries
{
    // Receives every pair of leaves whose boxes the tree visits together.
    class AllPairsCollector
    {
    public:
        virtual ~AllPairsCollector() {}

        virtual void addPair(hkUint32 keyA, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& a,
                             hkUint32 keyB, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& b) = 0;
    };
}

// src: PC_PDB_2019 0x141f3c070
template <class TREE>
class WrappedAllPairsQuery
{
public:
    hkcdAabbTreeQueries::AllPairsCollector* m_collector; // 0x00

    void processLeaves(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& a, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& b)
    {
        m_collector->addPair(a.m_node->m_key, a, b.m_node->m_key, b);
    }
};

template class WrappedAllPairsQuery<hkcdDynamicTree::DefaultTree48Storage>;
}   // namespace f4m_141f3c070

// @f4 0x141f3c090
// hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage,hkcdDynamicTree::DefaultTree48Storage> >::push   hkcdtreequeriesstacks.inl:64
namespace f4m_141f3c0a0 {
struct QwordArray_141f3b360;

struct QwordArray_141f3c0a0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_141f3b360*,uint32_t);

uint64_t* hkcdTreeQueriesStacks_Dynamic_push(QwordArray_141f3c0a0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_141f3b360*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141f3c0a0

// @f4 0x141f3c340
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::update   hkcddynamictree.inl:193
namespace f4m_141f3c350 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

namespace hkcdDynamicTree {

struct AnisotropicMetric {
    static int selectBranch(hkVector4fParameter extent, hkVector4fParameter center,
                            const hkAabb& aabbA, const hkAabb& aabbB) {
        hkAabb boxA = aabbA; hkAabb boxB = aabbB;
        hkVector4f sumA; sumA.setAdd(boxA.m_max, boxA.m_min); sumA.sub(center);
        hkVector4f extA; extA.setSub(boxA.m_max, boxA.m_min); extA.add(extent);
        hkVector4f sumB; sumB.setAdd(boxB.m_max, boxB.m_min); sumB.sub(center);
        hkVector4f extB; extB.setSub(boxB.m_max, boxB.m_min); extB.add(extent);
        hkSimdFloat32 costA = extA.horizontalAdd<3>() * sumA.lengthSquared<3>();
        hkSimdFloat32 costB = extB.horizontalAdd<3>() * sumB.lengthSquared<3>();
        return costA.isGreater(costB) ? 1 : 0;
    }
};

template <typename T>
struct CodecRaw {
    hkAabb m_aabb;
    hkUint32 m_parent;
    hkUint32 m_children[2];
};

struct CodecRawUint : public CodecRaw<unsigned int> {};

template <int N, typename Metric, typename Codec>
struct DynamicStorage : public Metric {
    hkArray<Codec, hkContainerHeapAllocator> m_nodes;
    hkUint32 m_firstFree;

    hkResult reserveNodes(int numNodes);

    hkUint32 getHandle(const Codec* node) const {
        return static_cast<hkUint32>(node - m_nodes.begin());
    }

    Codec* getNode(hkUint32 handle) {
        return m_nodes.begin() + handle;
    }

    void freeNode(int handle) {
        *reinterpret_cast<hkUint32*>(&m_nodes[handle]) = m_firstFree;
        m_firstFree = static_cast<hkUint32>(handle);
    }

    hkUint32 allocNode() {
        if (!m_firstFree) {
            reserveNodes(1);
        }
        hkUint32 handle = m_firstFree;
        m_firstFree = *reinterpret_cast<hkUint32*>(&m_nodes[static_cast<int>(handle)]);
        return handle;
    }
};

template <typename Codec>
struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, Codec> {};

struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint> {};

template <typename Storage>
struct Tree : public Storage {
    void update(hkUint32 leaf, const hkAabb& aabb);

    hkUint32 m_numLeaves;
    hkUint32 m_path;
    hkUint32 m_root;
};

} // namespace hkcdDynamicTree

// src: PC_PDB_2019 0x141f3c350
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::update(hkUint32 handle, const hkAabb& aabb)
{
    Tree* tree = this;
    hkcdDynamicTree::CodecRawUint* nodes = tree->m_nodes.begin();
    int rootHandle = static_cast<int>(tree->m_root);
    hkAabb oldAabb = nodes[handle].m_aabb;

    if (handle != static_cast<unsigned int>(rootHandle)) {
        hkcdDynamicTree::CodecRawUint* parent = nodes + nodes[handle].m_parent;
        hkUint32 siblingHandle = parent->m_children[1 - (parent->m_children[1] == handle)];
        hkcdDynamicTree::CodecRawUint* sibling = nodes + siblingHandle;
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            hkUint32 gpHandle = parent->m_parent;
            hkUint32 sibIdx = tree->getHandle(sibling);
            tree->m_nodes.begin()[gpHandle].m_children[tree->m_nodes.begin()[gpHandle].m_children[1] == nodes[handle].m_parent] = sibIdx;
            tree->freeNode(static_cast<int>(nodes[handle].m_parent));

            hkcdDynamicTree::CodecRawUint* p = tree->getNode(sibling->m_parent);
            do {
                hkUint32 parentHandle = p->m_parent;
                hkUint32 curHandle = tree->getHandle(p);
                hkcdDynamicTree::CodecRawUint* cur = tree->getNode(curHandle);
                hkAabb combined = tree->getNode(cur->m_children[0])->m_aabb;
                combined.includeAabb(tree->getNode(cur->m_children[1])->m_aabb);
                cur->m_aabb = combined;
                hkVector4fComparison maxOk = oldAabb.m_max.lessEqual(combined.m_max);
                hkVector4fComparison minOk = combined.m_min.lessEqual(oldAabb.m_min);
                hkVector4fComparison both;
                both.setAnd(minOk, maxOk);
                if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
                    break;
                }
                p = parentHandle ? tree->getNode(parentHandle) : 0;
            } while (p);
        } else {
            tree->freeNode(rootHandle);
            tree->m_root = tree->getHandle(sibling);
            sibling->m_parent = 0;
        }
    } else {
        tree->m_root = 0;
    }

    tree->m_nodes.begin()[handle].m_aabb = aabb;
    hkAabb leafAabb = tree->m_nodes.begin()[handle].m_aabb;

    hkUint32 curRoot = tree->m_root;
    if (curRoot) {
        hkUint32 newParentHandle = tree->allocNode();
        hkcdDynamicTree::CodecRawUint* newParent = tree->getNode(newParentHandle);

        hkcdDynamicTree::CodecRawUint* node = tree->getNode(curRoot);
        hkUint32 child0 = node->m_children[0];
        if (child0) {
            hkVector4f center;
            center.setAdd(leafAabb.m_max, leafAabb.m_min);
            hkVector4f extent;
            extent.setSub(leafAabb.m_max, leafAabb.m_min);
            do {
                hkcdDynamicTree::CodecRawUint* children[2];
                children[0] = tree->getNode(child0);
                children[1] = tree->getNode(node->m_children[1]);
                node->m_aabb.includeAabb(leafAabb);
                node = children[hkcdDynamicTree::AnisotropicMetric::selectBranch(extent, center, children[0]->m_aabb, children[1]->m_aabb)];
                child0 = node->m_children[0];
            } while (child0);
        }

        hkUint32 npHandle = tree->getHandle(newParent);
        if (node->m_parent) {
            hkUint32 pHandle = node->m_parent;
            hkUint32 nodeHandle = tree->getHandle(node);
            tree->m_nodes.begin()[pHandle].m_children[tree->m_nodes.begin()[pHandle].m_children[1] == nodeHandle] = npHandle;
        } else {
            tree->m_root = npHandle;
        }
        newParent->m_parent = node->m_parent;
        newParent->m_children[0] = tree->getHandle(node);
        newParent->m_children[1] = handle;
        node->m_parent = npHandle;
        tree->m_nodes.begin()[handle].m_parent = npHandle;
        hkAabb newAabb = node->m_aabb;
        newAabb.includeAabb(leafAabb);
        newParent->m_aabb = newAabb;
    } else {
        tree->m_root = handle;
        tree->m_nodes.begin()[handle].m_parent = 0;
    }
}
}   // namespace f4m_141f3c350
