#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141978030
// hkgpIndexedMesh::hkgpIndexedMesh   hkgpindexedmesh.cpp:49
namespace f4m_141978040 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    uint8_t pad3c[0x4];
    void* m40; // +0x40
    int m48; // +0x48
    unsigned int m4c; // +0x4c
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    int m60; // +0x60
    uint8_t pad64[0x4];
    void* m68; // +0x68
    int m70; // +0x70
    unsigned int m74; // +0x74
    uint8_t pad78[0x8];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
};

extern unsigned char DAT_142de14c0[];
void hkgpIndexedMesh_reset(void*);

void* hkgpIndexedMesh_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m0)[0] = DAT_142de14c0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    (&apArg1->m4c)[0] = 0xffffffff;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m5c)[0] = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    (&apArg1->m74)[0] = 0x80000000;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m8c = 0x80000000;
    hkgpIndexedMesh_reset(apArg1);
    return apArg1;
}
}   // namespace f4m_141978040

// @f4 0x1419780c0
// hkgpIndexedMesh::reset   hkgpindexedmesh.cpp:55
namespace f4m_1419780d0 {
extern void hkgpAbstractMeshDefinitions_List_reset(void *);
extern void hkgpAbstractMeshDefinitions_List_reset_2(void *);
extern void hkMapBase_clear(void *);
extern void hkMapBase_reserve(void *, hkMemoryAllocator &, int);
struct EdgeRecord {
  hkUlong key, value;
};
struct EdgeMap {
  hkArray<hkArray<EdgeRecord>> m_buckets;
  int m_numItems;
  __forceinline void clear() {
    m_buckets.clear();
    m_numItems = 0;
  }
  __forceinline void setBucketsCount(int count) {
    clear();
    m_buckets.setSize(count);
    for (int i = 0; i < count; ++i)
      m_buckets[i].clear();
  }
};
class hkgpIndexedMesh {
public:
  virtual void reset();
  char m_header[8];
  char m_vertices[24], m_triangles[24];
  char m_vMap[16];
  EdgeMap m_eMap;
  hkArray<hkUlong> m_invalidTriangles;
  int m_nakedEdges;
  struct SetInfos {
    hkArray<int> m_indices;
  };
  hkArray<SetInfos> m_sets;
};
// src: PC_PDB_2019 0x1419780d0
void hkgpIndexedMesh::reset() {
  hkgpAbstractMeshDefinitions_List_reset(m_vertices);
  hkgpAbstractMeshDefinitions_List_reset_2(m_triangles);
  hkMapBase_clear(m_vMap);
  m_eMap.clear();
  hkMapBase_reserve(m_vMap, hkContainerHeapAllocator::s_alloc, 1031);
  m_eMap.setBucketsCount(1031);
  m_nakedEdges = 0;
  m_invalidTriangles.clear();
  m_sets.clear();
}
}   // namespace f4m_1419780d0

// @f4 0x141978390
// hkgpIndexedMesh::appendFromMesh   hkgpindexedmesh.cpp:68
namespace f4m_1419783a0 {
struct Inner_1419783a0
{
    uint64_t unk00;
    uint64_t unk08;
    void* pointer;
};

struct Node_1419783a0
{
    Node_1419783a0* __restrict next;
    uint64_t unk08;
    Inner_1419783a0* first;
    Inner_1419783a0* second;
    Inner_1419783a0* third;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* arg3;
    uint32_t unk44;
    uint32_t arg4;
    uint64_t unk48;
};

struct Info_1419783a0
{
    void* first;
    void* second;
    void* third;
};

struct Source_1419783a0
{
    uint64_t unk00;
    int64_t unk08;
    uint32_t unk10;
    uint64_t unk20;
    uint64_t unk18;
    uint64_t unk28;
    Node_1419783a0* head;
};

extern void hkgpIndexedMesh_appendTriangle(void* owner, Info_1419783a0* info, void* arg3, uint64_t arg4, uint32_t arg5) throw();
void hkgpIndexedMesh_appendFromMesh(void* __restrict owner, Source_1419783a0* __restrict source)
{
    uint8_t marker;
    Node_1419783a0* __restrict node = (&source->head)[0];
    void* active;
    active = node ? &marker : 0;
    while (active)
    {
        uint32_t arg4;
        arg4 = node->arg4;
        void* arg3;
        arg3 = (&node->arg3)[0];
        Info_1419783a0 info;
        info.first = (((node->first)))->pointer;
        (&info.second)[0] = node->second->pointer;
        info.third = node->third->pointer;
        hkgpIndexedMesh_appendTriangle(owner, &info, arg3, arg4, 0);
        node = node->next;
        active = node ? &marker : 0;
    }
}
}   // namespace f4m_1419783a0

// @f4 0x141978490
// hkgpIndexedMesh::appendTriangle   hkgpindexedmesh.cpp:87
namespace f4m_1419784a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkGeometry
{
    struct Triangle
    {
        int32_t vertices[3];
        int32_t unknown00c;
    };
}

struct hkgpIndexedMesh
{
    struct hkgpIndexedMeshDefinitions::Triangle* appendTriangle(uint64_t const* const indices, uint64_t material, int indexA, int indexB);
};

struct hkgpIndexedMeshDefinitions::Triangle* hkgpIndexedMesh_appendTriangle_2(hkgpIndexedMesh* object, const hkGeometry::Triangle& triangle, uint64_t material)
{
    const uint64_t indices[3] = { triangle.vertices[0], triangle.vertices[1], triangle.vertices[2] };
    return object->appendTriangle(indices, material, triangle.unknown00c, 0);
}
}   // namespace f4m_1419784a0

// @f4 0x1419784d0
// hkgpIndexedMesh::appendTriangle   hkgpindexedmesh.cpp:94
namespace f4m_1419784e0 {
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
  Vertex *m_next, *m_prev;
  hkUlong m_index;
  int m_lidx, m_numRefs;
};

struct Triangle {
  Triangle *m_next, *m_prev;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  hkUlong m_index;
  int m_set, m_material, m_flags, m_lidx;

  void setVertices(Vertex *a, Vertex *b, Vertex *c) {
    m_vertices[0] = a;
    m_vertices[1] = b;
    m_vertices[2] = c;
  }
};

struct Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}
  Edge(Triangle *triangle, unsigned index = 0) : m_triangle(triangle), m_index(index) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  // Each pair of bits in 9 selects the next corner in cyclic order.
  Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (m_index << 1)) & 3]; }
  hkUlong packed() const { return reinterpret_cast<hkUlong>(m_triangle) + m_index; }

  void bind(const Edge &other) const {
    m_triangle->m_links[int(m_index)] = other.packed();
    if (other.m_triangle)
      other.m_triangle->m_links[int(other.m_index)] = packed();
  }

  static __forceinline hkUlong hashPair(hkUlong a, hkUlong b) {
    return (a * 0x3442a5) ^ (b * 0x1958e9);
  }
  __forceinline unsigned hashWithEnd(hkUlong b) const {
    const hkUlong a = start()->m_index;
    return unsigned(a < b ? hashPair(a, b) : hashPair(b, a));
  }
  unsigned hash() const { return hashWithEnd(end()->m_index); }
};
} // namespace hkgpIndexedMeshDefinitions

using namespace hkgpIndexedMeshDefinitions;

template <typename T> struct MeshList {
  void *m_allocator;
  T *m_first;
  int m_size;
};

// Each allocator receives its mesh list and returns a pointer to the new item.
extern Vertex *hkgpAbstractMeshDefinitions_List_allocate(MeshList<Vertex> *);
extern Triangle *hkgpAbstractMeshDefinitions_List_allocate_2(MeshList<Triangle> *);
extern unsigned DAT_145b07ea0;
extern Edge DAT_145b07e90;
namespace hkGeometryProcessing {
template <class T, class A = hkContainerHeapAllocator> struct HashTable {
  hkArray<hkArray<T, A>, A> m_buckets;
  int m_numItems;

  __forceinline T *find(unsigned key, const T &item) {
    hkArray<T, A> &bucket = m_buckets[key % m_buckets.getSize()];
    int i = bucket.indexOf(item);
    return i == -1 ? 0 : &bucket[i];
  }

  __forceinline void remove(unsigned key, const T &item) {
    --m_numItems;
    hkArray<T, A> &bucket = m_buckets[key % m_buckets.getSize()];
    // The presence check and the removal each search the bucket.
    if (bucket.indexOf(item) >= 0)
      bucket.removeAt(bucket.indexOf(item));
  }

  __forceinline T *insert(unsigned key, const T &item) {
    ++m_numItems;
    hkArray<T, A> &bucket = m_buckets[key % m_buckets.getSize()];
    T &entry = bucket.expandOne();
    entry = item;
    return &entry;
  }
};
} // namespace hkGeometryProcessing

class hkgpIndexedMesh : public hkReferencedObject {
public:
  MeshList<Vertex> m_vertices;
  MeshList<Triangle> m_triangles;
  hkMapBase<hkUlong, hkUlong, hkMapOperations<hkUlong>> m_vMap;

  struct EdgeMatch : Edge {
    EdgeMatch() {}
    EdgeMatch(const Edge &edge) : Edge(edge.m_triangle, edge.m_index) {}
    bool operator==(const EdgeMatch &query) const {
      return !query.m_triangle || (start() == query.end() && end() == query.start());
    }
  };
  hkGeometryProcessing::HashTable<EdgeMatch> m_eMap;
  hkArray<hkUlong> m_invalidTriangles;
  int m_nakedEdges;

  __forceinline void attach(Edge edge) {
    EdgeMatch key(edge);
    EdgeMatch *opposite = m_eMap.find(key.hash(), key);
    if (opposite) {
      opposite->m_triangle->m_links[int(opposite->m_index)] = edge.packed();
      edge.m_triangle->m_links[int(edge.m_index)] = opposite->packed();
      m_eMap.remove(key.hash(), key);
      m_nakedEdges -= 2;
    } else {
      if (!(DAT_145b07ea0 & 1)) {
        DAT_145b07ea0 |= 1;
        DAT_145b07e90.m_triangle = 0;
        DAT_145b07e90.m_index = 0;
      }
      edge.bind(DAT_145b07e90);
      const hkUlong endIndex = edge.end()->m_index;
      m_eMap.insert(key.hashWithEnd(endIndex), key);
    }
  }

  Triangle *appendTriangle(const hkUlong indices[3], hkUlong index, int material, int flags);
};

// src: PC_PDB_2019 0x1419784e0
Triangle *hkgpIndexedMesh::appendTriangle(const hkUlong indices[3], hkUlong index, int material,
                                          int flags) {
  Vertex *vertices[3] = {0, 0, 0};
  if (indices[0] == indices[1] || indices[1] == indices[2] || indices[2] == indices[0]) {
    m_invalidTriangles.pushBack(index);
    return 0;
  }

  for (int i = 0; i < 3; ++i) {
    vertices[i] = reinterpret_cast<Vertex *>(m_vMap.getWithDefault(indices[i], 0));
    if (!vertices[i]) {
      vertices[i] = hkgpAbstractMeshDefinitions_List_allocate(&m_vertices);
      vertices[i]->m_lidx = m_vertices.m_size - 1;
      vertices[i]->m_index = indices[i];
      vertices[i]->m_numRefs = 0;
      m_vMap.insert(hkContainerHeapAllocator::s_alloc, indices[i],
                    reinterpret_cast<hkUlong>(vertices[i]));
    }
    ++vertices[i]->m_numRefs;
  }

  Triangle *triangle = hkgpAbstractMeshDefinitions_List_allocate_2(&m_triangles);
  triangle->setVertices(vertices[0], vertices[1], vertices[2]);
  triangle->m_material = material;
  triangle->m_flags = flags;
  triangle->m_index = index;
  triangle->m_lidx = m_triangles.m_size - 1;
  triangle->m_set = -1;

  m_nakedEdges += 3;
  for (int i = 0; i < 3; ++i)
    attach(Edge(triangle, i));
  return triangle;
}
}   // namespace f4m_1419784e0

// @f4 0x141978f20
// hkgpIndexedMesh::canFlipEdge   hkgpindexedmesh.cpp:237
namespace f4m_141978f30 {
// Havok geometry processing: tests whether the edge shared by two triangles can be flipped.

// src: Havok (class name)
class hkBool {
public:
    hkBool(bool b) { m_bool = (char)b; }

    char m_bool;
};

// src: Havok (namespace name)
namespace hkgpIndexedMeshDefinitions
{
    struct Vertex;

    // src: Havok (class name)
    struct Triangle {
        uint64_t unk00;
        uint64_t unk08;
        Vertex* m_vertices[3];  // src: reasoned name
        uintptr_t m_links[3];   // src: reasoned name (neighbour triangle | neighbour edge index)
    };

    // src: Havok (class name)
    struct Edge {
        static int next(int i) { return (9 >> (i << 1)) & 3; }
        static int prev(int i) { return (18 >> (i << 1)) & 3; }

        bool isValid() const { return m_triangle != 0; }
        Vertex* apex() const { return m_triangle->m_vertices[prev(m_index)]; }
        Edge link() const
        {
            uintptr_t value = m_triangle->m_links[m_index];
            Edge e;
            e.m_index = (int)(value & 3);
            e.m_triangle = (Triangle*)(value & ~(uintptr_t)3);
            return e;
        }
        Edge next() const
        {
            Edge e;
            e.m_triangle = m_triangle;
            e.m_index = next(m_index);
            return e;
        }
        Edge prev() const
        {
            Edge e;
            e.m_triangle = m_triangle;
            e.m_index = prev(m_index);
            return e;
        }

        Triangle* m_triangle;  // src: reasoned name
        int m_index;           // src: reasoned name
    };
}

// src: Havok (class name)
class hkgpIndexedMesh {
public:
    typedef hkgpIndexedMeshDefinitions::Edge Edge;
    typedef hkgpIndexedMeshDefinitions::Triangle Triangle;

    hkBool canFlipEdge(Edge edge) const;
};

// src: PC_PDB_2019 0x141978f30
hkBool hkgpIndexedMesh::canFlipEdge(Edge edge) const
{
    Edge other = edge.link();
    if (!other.isValid())
    {
        return false;
    }
    if (edge.apex() == other.apex())
    {
        return false;
    }
    Triangle* t0 = edge.next().link().m_triangle;
    Triangle* t1 = edge.prev().link().m_triangle;
    Triangle* t2 = other.next().link().m_triangle;
    Triangle* t3 = other.prev().link().m_triangle;
    if ((t0 && t1 && t0 == t1) || (t2 && t3 && t2 == t3) || (t0 && t3 && t0 == t3) || (t1 && t2 && t1 == t2))
    {
        return false;
    }
    return true;
}
}   // namespace f4m_141978f30

// @f4 0x141979040
// hkgpIndexedMesh::flipEdge   hkgpindexedmesh.cpp:255
namespace f4m_141979050 {
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
    Vertex *m_next, *m_prev;
    hkUlong m_index;
    int m_lidx, m_numRefs;
};
struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    Triangle *neighbor(int edgeIndex, unsigned &oppositeIndex) const {
        hkUlong link = m_links[edgeIndex];
        oppositeIndex = static_cast<unsigned>(link) & 3;
        return reinterpret_cast<Triangle *>(link & ~hkUlong(3));
    }
    void setVertices(Vertex *a, Vertex *b, Vertex *c) {
        m_vertices[0] = a;
        m_vertices[1] = b;
        m_vertices[2] = c;
    }
};
struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge(Triangle *triangle = 0, unsigned index = 0) : m_triangle(triangle), m_index(index) {}
    Edge next() const { return Edge(m_triangle, (9 >> (2 * m_index)) & 3); }
    Edge prev() const { return Edge(m_triangle, (18 >> (2 * m_index)) & 3); }
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> hkLong(2 * m_index)) & 3]; }
    Edge link() const {
        Edge other;
        other.m_triangle = m_triangle->neighbor(int(m_index), other.m_index);
        return other;
    }
    hkUlong packed() const { return reinterpret_cast<hkUlong>(m_triangle) + m_index; }
    void bind(const Edge &other) const {
        m_triangle->m_links[int(m_index)] = other.packed();
        if (other.m_triangle) other.m_triangle->m_links[int(other.m_index)] = packed();
    }
};
}
using namespace hkgpIndexedMeshDefinitions;
class hkgpIndexedMesh {
public:
    Edge flipEdge(Edge edge);
};

// src: PC_PDB_2019 0x141979050
Edge hkgpIndexedMesh::flipEdge(Edge edge) {
    Edge opposite = edge.link();
    Triangle *left = edge.m_triangle, *right = opposite.m_triangle;
    Edge leftNext = edge.next().link(), leftPrev = edge.prev().link();
    Edge rightNext = opposite.next().link(), rightPrev = opposite.prev().link();
    Vertex *a = edge.start(), *b = opposite.start();
    Vertex *c = edge.apex(), *d = opposite.apex();
    --a->m_numRefs;
    --b->m_numRefs;
    ++c->m_numRefs;
    ++d->m_numRefs;
    left->setVertices(d, c, a);
    right->setVertices(c, d, b);
    Edge(left, 0).bind(Edge(right, 0));
    Edge(left, 1).bind(leftPrev);
    Edge(left, 2).bind(rightNext);
    Edge(right, 1).bind(rightPrev);
    Edge(right, 2).bind(leftNext);
    return Edge(left, 0);
}
}   // namespace f4m_141979050

// @f4 0x141979660
// hkgpIndexedMesh::getBothRings   hkgpindexedmesh.cpp:358
namespace f4m_141979670 {
// src: PC_PDB_2019 0x141979670

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;

    struct Vertex
    {
        char  m_pad00[0x1c];
        int   m_numTriangles;      // +0x1c
    };

    struct Triangle
    {
        Triangle* m_next;          // +0x00
        char      m_pad08[0x08];
        Vertex*   m_vertices[3];   // +0x10
    };

    struct Edge
    {
        Edge() {}
        Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}
        Edge next() const { return Edge(m_triangle, (9 >> (m_index + m_index)) & 3); }
        Triangle* m_triangle;      // +0x00
        int       m_index;         // +0x08
    };
}

namespace hkgpIndexedMeshInternals
{
    class TriangleSortLess
    {
    public:
        bool operator()(const hkgpIndexedMeshDefinitions::Triangle*,
                        const hkgpIndexedMeshDefinitions::Triangle*) const;
    };
}

namespace hkAlgorithm
{
    template <typename T, typename LESS>
    void quickSortRecursive(T* elems, int first, int last, LESS less);
}

struct TriIter
{
    TriIter(hkgpIndexedMeshDefinitions::Triangle* t) : m_t(t) {}
    operator const void*() const { return m_t ? this : 0; }
    hkgpIndexedMeshDefinitions::Triangle* m_t;
};

class hkgpIndexedMesh
{
public:
    int  getReachableRing(hkgpIndexedMeshDefinitions::Edge edge,
                          hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& ring) const;

    void getBothRings(hkgpIndexedMeshDefinitions::Edge edge,
                      hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& ring) const;

private:
    char m_pad00[0x30];
    hkgpIndexedMeshDefinitions::Triangle* m_triangles;   // +0x30
};

void hkgpIndexedMesh::getBothRings(hkgpIndexedMeshDefinitions::Edge edge,
                                   hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& ring) const
{
    hkgpIndexedMeshInternals::TriangleSortLess sortLess;

    hkgpIndexedMeshDefinitions::Triangle* tri = edge.m_triangle;
    hkgpIndexedMeshDefinitions::Vertex* v0 = tri->m_vertices[edge.m_index];
    hkgpIndexedMeshDefinitions::Vertex* v1 = tri->m_vertices[(9 >> (edge.m_index + edge.m_index)) & 3];

    ring.clear();
    ring.reserve(v1->m_numTriangles + v0->m_numTriangles);

    bool ok0 = (v0->m_numTriangles == getReachableRing(edge, ring));

    bool ok1 = (v1->m_numTriangles == getReachableRing(edge.next(), ring));

    if (!ok0 || !ok1)
    {
        for (TriIter it(m_triangles); it; it.m_t = it.m_t->m_next)
        {
            hkgpIndexedMeshDefinitions::Triangle* t = it.m_t;
            if (t->m_vertices[0] == v0 || t->m_vertices[0] == v1 ||
                t->m_vertices[1] == v0 || t->m_vertices[1] == v1 ||
                t->m_vertices[2] == v0 || t->m_vertices[2] == v1)
            {
                ring.pushBack(t);
            }
        }
    }

    if (ring.getSize() > 1)
        hkAlgorithm::quickSortRecursive(ring.begin(), 0, ring.getSize() - 1, sortLess);

    for (int ti = 0; ti < ring.getSize() - 1; ++ti)
    {
        if (ring[ti] == ring[ti + 1])
        {
            ring.removeAtAndCopy(ti);
            --ti;
        }
    }
}
}   // namespace f4m_141979670

// @f4 0x141979a10
// hkgpIndexedMesh::removeTriangle   hkgpindexedmesh.cpp:399
namespace f4m_141979a20 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkGeometryProcessing
{
template <typename T, const int N, typename Allocator = hkContainerHeapAllocator>
struct PoolAllocator
{
    struct Item
    {
        uint8_t m_data[sizeof(T)];
        __declspec(align(16)) void* m_pool;
    };
    struct Pool
    {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };
    PoolAllocator() : m_firstPool(0) {}
    void release(T* object)
    {
        if (object)
        {
            Item* item = (Item*)object;
            Pool* pool = (Pool*)item->m_pool;
            if (0 == --pool->m_used)
                releasePool(pool);
        }
    }
    void releasePool(Pool* pool)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        if (pool->m_links[0])
            pool->m_links[0]->m_links[1] = pool->m_links[1];
        else
            m_firstPool = pool->m_links[1];
        if (pool->m_links[1])
            pool->m_links[1]->m_links[0] = pool->m_links[0];
        allocator.blockFree(pool, sizeof(Pool));
    }
    Pool* m_firstPool;
};
}

namespace hkgpAbstractMeshDefinitions
{
typedef unsigned __int64 Uid;

template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
struct List
{
    struct Item : public BASE
    {
        T* next() const { return m_next; }
        T*& next() { return m_next; }
        T* prev() const { return m_prev; }
        T*& prev() { return m_prev; }
        Item() : BASE() {}
    protected:
        Item(const Item& other) : BASE(other) {}
    private:
        T* m_next;
        T* m_prev;
    };
    List() : m_allocator(), m_used(0), m_numUsed(0), m_uid(0) {}
    void release(T* item)
    {
        T* n = item->next();
        T* p = item->prev();
        if (n)
            n->prev() = p;
        if (p)
            p->next() = n;
        else
            m_used = n;
        --m_numUsed;
        m_allocator.release(item);
    }
    ALLOCATOR m_allocator;
    T* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

template <typename VERTEX, typename BASE>
struct Vertex : public List<VERTEX, BASE>::Item
{
    typedef typename List<VERTEX, BASE>::Item tBase;
};

template <typename TRIANGLE, typename BASE, typename VERTEX>
struct Triangle : public List<TRIANGLE, BASE>::Item
{
    typedef typename List<TRIANGLE, BASE>::Item tBase;
    VERTEX vertex(int i) const { return m_vertices[i]; }
    VERTEX& vertex(int i) { return m_vertices[i]; }
    Uid link(int i) const { return m_links[i]; }
    Uid& link(int i) { return m_links[i]; }
private:
    VERTEX m_vertices[3];
    Uid m_links[3];
};
}

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef ALLOCATOR Allocator;
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;
    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> TrianglePoolAllocator;
    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename TRIANGLE::tBase, TrianglePoolAllocator> TriangleList;
    VertexList m_vertices;
    TriangleList m_triangles;
};

namespace hkgpIndexedMeshDefinitions
{
struct VertexBase
{
};
struct BaseTriangle
{
};
struct Vertex;
struct Triangle;
struct Edge;
}

namespace hkgpIndexedMeshDefinitions
{
struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
{
    unsigned __int64 m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
{
    unsigned __int64 m_index;
    int m_set;
    int m_material;
    int m_flags;
    int m_lidx;
};

struct Edge
{
    Edge(Triangle* triangle, int index) : m_index(index), m_triangle(triangle) {}
    Edge(unsigned __int64 uid) : m_index((int)(uid & 3)), m_triangle((Triangle*)(uid & ~(unsigned __int64)3)) {}
    Edge link() const { return Edge(m_triangle->link(m_index)); }
    bool isNaked() const { return (m_triangle->link(m_index) & ~(unsigned __int64)3) == 0; }
    void unbind()
    {
        if (!isNaked())
        {
            Edge l = link();
            l.m_triangle->link(l.m_index) = 0;
        }
        m_triangle->link(m_index) = 0;
    }
    int m_index;
    Triangle* m_triangle;
};
}

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
{
public:
    struct IVertexRemoval
    {
        virtual ~IVertexRemoval() {}
        virtual void vertexRemoved(hkgpIndexedMeshDefinitions::Vertex*) {}
    };
    struct ITriangleRemoval : public IVertexRemoval
    {
        virtual void triangleRemoved(hkgpIndexedMeshDefinitions::Triangle*) {}
    };
    void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle, ITriangleRemoval* itrf);
};

// src: PC_PDB_2019 0x141979a20
void hkgpIndexedMesh::removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle, ITriangleRemoval* itrf)
{
    if (itrf)
        itrf->triangleRemoved(triangle);

    for (int i = 0; i < 3; ++i)
    {
        Edge(triangle, i).unbind();

        if (--triangle->vertex(i)->m_numRefs == 0)
        {
            if (itrf)
                itrf->vertexRemoved(triangle->vertex(i));
            m_vertices.release(triangle->vertex(i));
        }
    }

    m_triangles.release(triangle);
}
}   // namespace f4m_141979a20

// @f4 0x141979be0
// hkgpIndexedMesh::growStrip   hkgpindexedmesh.cpp:415
namespace f4m_141979bf0 {
namespace hkgpIndexedMeshDefinitions
{
struct Vertex;
struct Triangle
{
    // src: reasoned names from the mesh adjacency layout
    Vertex* m_vertices[3];
    Triangle* m_prev;
    Triangle* m_next;
    hkUlong m_neighbors[3];
    hkUlong m_userData;
    int m_material;
    int m_set;
    unsigned int m_flags;

    enum { STRIP_VISITED = 0x10 };
};

struct Edge
{
    // src: reasoned names from the triangle pointer and local edge index
    Triangle* m_triangle;
    int m_index;

    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index)
    {
    }

    explicit Edge(hkUlong neighbor)
    {
        m_index = static_cast<int>(neighbor) & 3;
        m_triangle = reinterpret_cast<Triangle*>(neighbor & ~hkUlong(3));
    }

    Edge next() const
    {
        return Edge(m_triangle, (9 >> (2 * m_index)) & 3);
    }

    Edge prev() const
    {
        return Edge(m_triangle, (0x12 >> (2 * m_index)) & 3);
    }

    Edge link() const
    {
        return Edge(m_triangle->m_neighbors[m_index]);
    }
};
}

class hkgpIndexedMesh
{
public:
    // src: PC_PDB_2019 0x141979bf0
    struct StripConfig
    {
        int m_minLength;
        int m_maxLength;
        int m_searchPasses;
    };

    void growStrip(hkgpIndexedMeshDefinitions::Edge root,
                   hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>& strip,
                   const StripConfig& config) const;
};

// src: PC_PDB_2019 0x141979bf0
void hkgpIndexedMesh::growStrip(
    hkgpIndexedMeshDefinitions::Edge root,
    hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>& strip,
    const StripConfig& config) const
{
    using hkgpIndexedMeshDefinitions::Triangle;

    const int set = root.m_triangle->m_set;
    strip.clear();
    strip.pushBack(root);
    root.m_triangle->m_flags |= Triangle::STRIP_VISITED;

    while (strip.getSize() + 2 < config.m_maxLength)
    {
        if (strip.getSize() & 1)
        {
            root = root.next().link();
        }
        else
        {
            root = root.prev().link();
        }
        if (!root.m_triangle || (root.m_triangle->m_flags & Triangle::STRIP_VISITED) ||
            root.m_triangle->m_set != set)
        {
            break;
        }

        strip.pushBack(root);
        root.m_triangle->m_flags |= Triangle::STRIP_VISITED;
    }
}
}   // namespace f4m_141979bf0

// @f4 0x14197a9c0
// hkgpIndexedMesh::getSetTriangles   hkgpindexedmesh.cpp:592
namespace f4m_14197a9d0 {
// src: PC_PDB_2019 0x14197a9d0
// hkgpIndexedMesh::getSetTriangles: appends every triangle of the given set to the array.

namespace hkgpIndexedMeshDefinitions
{
struct Triangle
{
    Triangle* m_next;
    char pad08[0x48 - 0x8];
    int m_setId;
};
}

template <class T>
class hkgpListIterator
{
public:
    explicit hkgpListIterator(T* first) : m_item(first) {}

    operator const void*() const { return m_item ? this : 0; }
    T* operator()() const { return m_item; }
    void next() { m_item = m_item->m_next; }

    T* m_item;
};

class hkgpIndexedMesh
{
public:
    typedef hkgpListIterator<hkgpIndexedMeshDefinitions::Triangle> TriangleIterator;

    void getSetTriangles(int set, hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& triangles) const;

    TriangleIterator getTriangleIterator() const { return TriangleIterator(m_firstTriangle); }

    char pad00[0x30];
    hkgpIndexedMeshDefinitions::Triangle* m_firstTriangle;
};

void hkgpIndexedMesh::getSetTriangles(int set,
                                      hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& triangles) const
{
    for (TriangleIterator ti = getTriangleIterator(); ti; ti.next())
    {
        if (ti()->m_setId == set)
            triangles.pushBack(ti());
    }
}
}   // namespace f4m_14197a9d0

// @f4 0x14197aa60
// hkgpIndexedMesh::deleteSetTriangles   hkgpindexedmesh.cpp:601
namespace f4m_14197aa70 {
class Allocator_14197aa70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_14197aa70 {
    void** data;       
    uint32_t size;     
    uint32_t capacity; 
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkgpIndexedMesh_getSetTriangles(void* object, void* arg2, ItemList_14197aa70* list);
void hkgpIndexedMesh_removeTriangle(void* object, void* element, int flags);

static inline Allocator_14197aa70* GlobalAllocator_14197aa70()
{
    return reinterpret_cast<Allocator_14197aa70*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkgpIndexedMesh_deleteSetTriangles(void* object, void* arg2)
{
    ItemList_14197aa70 list;
    list.data = 0;
    list.size = 0;
    list.capacity = 0x80000000;
    hkgpIndexedMesh_getSetTriangles(object, arg2, &list);

    for (int i = 0; i < (int)list.size; ++i)
        hkgpIndexedMesh_removeTriangle(object, list.data[i], 0);

    uint32_t capacity = list.capacity;
    list.size = 0;
    if ((int)capacity >= 0)
        GlobalAllocator_14197aa70()->unk20(list.data, (capacity & 0x3fffffff) * 8);
}
}   // namespace f4m_14197aa70

// @f4 0x14197aba0
// hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkgpIndexedMeshDefinitions::Vertex *>::applyFan<hkgpIndexedMeshInternals::Ri   hkgptopology.inl:103
namespace f4m_14197abb0 {
struct hkgpIndexedMeshDefinitions {
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpIndexedMeshDefinitions::Triangle {
    char data[0x28];
    unsigned long long links[3];
};

namespace hkgpTopology {
template <typename E, typename V, typename T, typename VP>
struct Edge {
    T* triangle;
    int index;

    Edge() {}
    Edge(T* t, int i) : triangle(t), index(i) {}
    explicit Edge(unsigned long long link)
    {
        index = (int)(link & 3);
        triangle = (T*)(link & ~3ull);
    }
    static int nextIndex(int i) { return (9 >> (i * 2)) & 3; }
    static int prevIndex(int i) { return (0x12 >> (i * 2)) & 3; }
    // Edge across the previous side, keeping the stored side index.
    E backLink() const
    {
        E prev(triangle, prevIndex(index));
        unsigned long long link = prev.triangle->links[prev.index];
        return E(link);
    }
    // Edge across this side, turned to the next side of the neighbour.
    E forwardLink() const
    {
        unsigned long long link = triangle->links[index];
        E e(link);
        e.index = nextIndex(e.index);
        return e;
    }
    bool operator==(const Edge& o) const { return (char*)triangle + (unsigned)index == (char*)o.triangle + (unsigned)o.index; }
    template <typename F> bool applyFan(F& fnc) const;
};
}

struct hkgpIndexedMeshDefinitions::Edge : hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex*> {
    Edge() {}
    Edge(unsigned long long link) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(link) {}
    Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
};

namespace hkgpIndexedMeshInternals {
struct RingCollector {
    hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& m_ring;
    int m_cardinality;
    void operator()(const hkgpIndexedMeshDefinitions::Edge& e)
    {
        ++m_cardinality;
        m_ring.pushBack(e.triangle);
    }
};
}

typedef hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex*> EdgeT;

// src: PC_PDB_2019 0x14197abb0
template <>
template <>
bool EdgeT::applyFan<hkgpIndexedMeshInternals::RingCollector>(hkgpIndexedMeshInternals::RingCollector& fnc) const
{
    hkgpIndexedMeshDefinitions::Edge base(triangle, index);
    hkgpIndexedMeshDefinitions::Edge curr = base;
    do {
        fnc(curr);
        curr = curr.backLink();
        if (!curr.triangle) {
            curr = base.forwardLink();
            while (curr.triangle) {
                fnc(curr);
                curr = curr.forwardLink();
            }
            return true;
        }
    } while (!(curr == base));
    return true;
}
}   // namespace f4m_14197abb0

// @f4 0x14197b060
// hkAlgorithm::quickSortRecursive<hkgpIndexedMeshDefinitions::Triangle *,hkgpIndexedMeshInternals::TriangleSortLess>   hksort.inl:92
namespace f4m_14197b070 {
namespace hkgpIndexedMeshDefinitions
{
    struct Triangle
    {
        uint64_t         unk00;
        uint64_t         unk08;
        uint64_t         unk10;
        uint64_t         unk18;
        uint64_t         unk20;
        uint64_t         unk28;
        uint64_t         unk30;
        uint64_t         unk38;
        unsigned __int64 m_index;
        int              m_set;
        int              m_material;
        int              m_flags;
        int              m_lidx;
    };
}

namespace hkgpIndexedMeshInternals
{
    class TriangleSortLess
    {
    public:
        bool operator()(const hkgpIndexedMeshDefinitions::Triangle* a, const hkgpIndexedMeshDefinitions::Triangle* b) const
        {
            return a->m_index < b->m_index;
        }
    };
}

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x14197b070
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkgpIndexedMeshDefinitions::Triangle* TrianglePtr;
    template void quickSortRecursive<TrianglePtr, hkgpIndexedMeshInternals::TriangleSortLess>(
        TrianglePtr* pArr, int d, int h, hkgpIndexedMeshInternals::TriangleSortLess cmpLess);
}
}   // namespace f4m_14197b070

// @f4 0x14197b750
// hkgpIndexedMesh::IEdgeCollapse::operator delete   hkgpindexedmesh.h:151
namespace f4m_14197b760 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_IEdgeCollapse_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_14197b760

// @f4 0x14197b790
// hkgpIndexedMesh::ITriangleRemoval::operator delete   hkgpindexedmesh.h:141
namespace f4m_14197b7a0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_ITriangleRemoval_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_14197b7a0

// @f4 0x14197b7d0
// hkgpIndexedMesh::IVertexRemoval::operator delete   hkgpindexedmesh.h:131
namespace f4m_14197b7e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_IVertexRemoval_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_14197b7e0

// @f4 0x14197b950
// hkgpIndexedMeshInternals::RingCollector::operator()   hkgpindexedmesh.cpp:37
namespace f4m_14197b960 {
struct PtrArray_14197c4a0;

struct PtrArray_14197b960 {
    void** data;        
    uint32_t size;      
    uint32_t capacityBits; 
};

struct PtrArrayOwner_14197b960 {
    PtrArray_14197b960* array;  
    uint32_t unk08;             
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray_14197c4a0*,uint32_t);

bool hkgpIndexedMeshInternals_RingCollector_op_call(PtrArrayOwner_14197b960* owner, void** source)
{
    owner->unk08++;
    PtrArray_14197b960* array = owner->array;
    void* value = *source;

    if (array->size == (array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray_14197c4a0*)array, 8);

    array->data[(int64_t)(int32_t)array->size] = value;
    array->size++;
    return true;
}
}   // namespace f4m_14197b960

// @f4 0x14197ba00
// hkgpIndexedMeshInternals::DefaultEdgeCollapseInterface::`scalar deleting destructor'
namespace f4m_14197ba10 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de1458[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de1458);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14197ba10

// @f4 0x14197ba40
// hkgpIndexedMesh::IEdgeCollapse::`scalar deleting destructor'
namespace f4m_14197ba50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de1458[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_IEdgeCollapse_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de1458);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14197ba50

// @f4 0x14197ba80
// hkgpIndexedMesh::ITriangleRemoval::`scalar deleting destructor'
namespace f4m_14197ba90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de1458[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_ITriangleRemoval_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de1458);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14197ba90

// @f4 0x14197bac0
// hkgpIndexedMesh::IVertexRemoval::`scalar deleting destructor'
namespace f4m_14197bad0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de1458[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_IVertexRemoval_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de1458);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14197bad0

// @f4 0x14197bb00
// hkgpIndexedMesh::`scalar deleting destructor'
namespace f4m_14197bb10 {
// src: PC_PDB_2019 0x14197bb10
// hkgpIndexedMesh's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkgpIndexedMesh : public hkReferencedObject
{
public:
    virtual ~hkgpIndexedMesh();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkgpIndexedMesh) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkgpIndexedMesh_scalar_deleting_destructor(unsigned int auiFlags);

    uint8_t unk10[0x90 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkgpIndexedMesh::hkgpIndexedMesh_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkgpIndexedMesh::~hkgpIndexedMesh();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14197bb10

// @f4 0x14197c490
// hkgpIndexedMeshInternals::RingCollector::appendTriangle   hkgpindexedmesh.cpp:38
namespace f4m_14197c4a0 {
struct PtrArray_14197c4a0 {
    void** data;       
    uint32_t size;     
    uint32_t capacity; 
};

struct PtrArrayHolder_14197c4a0 {
    PtrArray_14197c4a0* array;  
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PtrArray_14197c4a0* array, uint32_t itemSize);

void hkgpIndexedMeshInternals_RingCollector_appendTriangle(PtrArrayHolder_14197c4a0* holder, void* value)
{
    PtrArray_14197c4a0* array = holder->array;

    if (array->size == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->size] = value;
    array->size++;
}
}   // namespace f4m_14197c4a0

// @f4 0x14197c5b0
// hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>::clear   hkgeometryprocessing.h:107
namespace f4m_14197c5c0 {
// src: PC_PDB_2019 0x14197c5c0
// Havok/Common/Internal/GeometryProcessing/IndexedMesh/hkgpIndexedMesh.cpp
typedef void (*DeallocateFn)(void* self, void* p, unsigned int bytes);
struct Alloc { DeallocateFn* vtbl; };
extern "C" { extern Alloc hkContainerHeapAllocator_s_alloc; }

namespace hkgpIndexedMesh { struct EdgeMatch { }; }
struct hkContainerHeapAllocator { };

template <typename T, typename A> struct hkArray {
    T* m_data; int m_size; int m_capacityAndFlags;
    void clearAndDeallocate() {
        m_size = 0;
        if (!(m_capacityAndFlags < 0))
            hkContainerHeapAllocator_s_alloc.vtbl[4](&hkContainerHeapAllocator_s_alloc, m_data, (unsigned int)((m_capacityAndFlags & 0x3fffffff) * 16));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryProcessing {
template <typename T, typename A> class HashTable {
public:
    hkArray< hkArray<T, A>, A > m_buckets;
    int m_numItems;
    void clear();
};
template <typename T, typename A>
void HashTable<T, A>::clear() {
    hkArray<T, A>* data = m_buckets.m_data;
    int n = m_buckets.m_size;
    int i = n - 1;
    for (; i >= 0; --i) { data[i].clearAndDeallocate(); }
    m_numItems = 0;
    m_buckets.m_size = 0;
}
template class HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>;
}
}   // namespace f4m_14197c5c0

// @f4 0x14197d490
// hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>::setBucketsCount   hkgeometryprocessing.inl:24
namespace f4m_14197d4a0 {
struct Elem16 {
    hkUint64 a;
    hkUint64 b;
};

struct BucketTable {
    hkArray<hkArray<Elem16>> m_buckets;
    int m_count;

    void hkGeometryProcessing_HashTable_setBucketsCount(int numBuckets);
};

void BucketTable::hkGeometryProcessing_HashTable_setBucketsCount(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace f4m_14197d4a0
