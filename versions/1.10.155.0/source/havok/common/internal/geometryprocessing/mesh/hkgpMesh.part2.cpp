#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <new.h>

// @f4 0x1419474b0
// hkgpMesh::Location::Region::hasCommonSuperset   hkgpmesh.cpp:450
namespace f4m_1419474c0 {
// src: PC_PDB_2019 0x1419474c0

// An array whose initial buffer comes from the thread's stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkgpMeshBase
{
    typedef hkUlong Uid;

    struct Triangle
    {
        __forceinline Uid& link(int i) { return m_links[i]; }

        Triangle* m_next;      // 00
        Triangle* m_prev;      // 08
        void* m_vertices[3];   // 10
        Uid m_links[3];        // 28
    };

    // A triangle side: the triangle and the side index (0-2), packed in a Uid as pointer plus index.
    struct Edge
    {
        __forceinline Edge(Triangle* t, unsigned int i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(Uid uid)
        {
            m_index = static_cast<unsigned int>(uid & 3);
            m_triangle = reinterpret_cast<Triangle*>(uid & ~(Uid)3);
        }

        __forceinline static int prev(int i) { return (0x12 >> (i << 1)) & 3; }
        __forceinline Uid uid() const { return reinterpret_cast<Uid>(m_triangle) + m_index; }
        __forceinline Triangle* triangle() const { return m_triangle; }
        __forceinline bool isValid() const { return m_triangle != 0; }
        __forceinline bool operator!=(const Edge& e) const { return uid() != e.uid(); }
        __forceinline Edge prev() const { return Edge(m_triangle, prev(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }

        Triangle* m_triangle;   // 00
        unsigned int m_index;   // 08
    };
};

class hkgpMesh
{
public:
    struct Location
    {
        struct Region
        {
            enum eType
            {
                NONE,       // src: reasoned
                TRIANGLE,   // src: reasoned
                EDGE,       // src: reasoned
                VERTEX      // src: reasoned
            };

            static unsigned int hasCommonSuperset(const Region* const* regions, int numRegions);

            eType m_type;                  // 00
            hkgpMeshBase::Edge m_feature;  // 08
        };
    };
};

unsigned int hkgpMesh::Location::Region::hasCommonSuperset(const Region* const* regions, int numRegions)
{
    hkLocalArray<hkgpMeshBase::Triangle*> atoms(64);
    for (int i = 0; i < numRegions; ++i)
    {
        hkgpMeshBase::Edge edge = regions[i]->m_feature;
        switch (regions[i]->m_type)
        {
        case TRIANGLE:
            atoms.pushBack(edge.m_triangle);
            break;
        case EDGE:
            atoms.pushBack(edge.m_triangle);
            edge = edge.link();
            if (edge.isValid())
            {
                atoms.pushBack(edge.m_triangle);
            }
            break;
        case VERTEX:
            do
            {
                atoms.pushBack(edge.m_triangle);
                edge = edge.prev().link();
                if (!edge.isValid())
                {
                    break;
                }
            } while (edge != regions[i]->m_feature);
            break;
        }
    }
    for (int i = 0; i < numRegions; ++i)
    {
        if (atoms.indexOf(regions[i]->m_feature.triangle()) == -1)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1419474c0

// @f4 0x141947810
// hkgpMesh::hkgpMesh   hkgpmesh.cpp:484
namespace f4m_141947820 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct hkgpMeshBase {
    struct Edge;
    struct Vertex;
    struct Triangle;
};

template <class Item>
struct hkgpMeshPool {
    struct Block;
    Block* m_blocks;
    Item* m_free;
    int m_numItems;

    hkgpMeshPool() : m_blocks(0), m_free(0), m_numItems(0) {}
};

template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    virtual void reset() = 0;

protected:
    hkgpMeshPool<Vertex> m_vertices;
    hkgpMeshPool<Triangle> m_triangles;
};

class hkgpConvexHull;

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle,
                                        hkContainerHeapAllocator> {
public:
    class IConvexOverlap;

    hkgpMesh();
    virtual ~hkgpMesh();
    virtual void reset();

private:
    struct TriangleTree {
        struct Node {
            hkAabb m_bounds;
            unsigned char nodeLinks[32];
        };

        hkArray<Node> m_nodes;
        Node* m_root;
        Node* m_free;
        unsigned __int64 m_numLeaves;

        __forceinline TriangleTree() : m_root(0)
        {
            m_nodes._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
            m_root = 0;
            m_numLeaves = 0;
            m_free = 0;
        }

        static void* operator new(hk_size_t size) throw()
        {
            hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            return router->heap().blockAlloc(static_cast<int>(size));
        }
    };

    const IConvexOverlap* m_iconvexoverlap;
    TriangleTree* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

extern const hkgpMesh::IConvexOverlap gIConvexOverlapImpl;

// src: PC_PDB_2019 0x141947820
hkgpMesh::hkgpMesh()
    : m_convexHull(0), m_epsMinEdgeSqLength(1.0e-10f), m_epsMinTwiceTriangleArea(8.660254e-11f)
{
    m_iconvexoverlap = &gIConvexOverlapImpl;
    m_trianglesTree = new TriangleTree;
    reset();
}
}   // namespace f4m_141947820

// @f4 0x141949900
// hkgpMesh::simplify   hkgpmesh.cpp:919
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141949910 {
// The SSE constants are shared within this Havok unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f

extern const hkSimdFloat32 DAT_143828680; // Float epsilon, broadcast to four lanes.

struct hkgpMeshBase
{
    struct MeshVertex
    {
        MeshVertex* m_next;
        MeshVertex* m_previous;
        char m_geometryPrefix[0x10];
        hkVector4f m_position;
        char m_attributes[0x24];
        int m_tag;
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        MeshVertex* m_vertices[3];
        // Each link packs the adjacent triangle pointer and its edge index in the low two bits.
        hkUlong m_links[3];
    };

    struct Edge;
};

namespace hkgpTopology
{
template<class MeshBase, class Vertex, class Triangle, class VertexHandle>
struct Edge
{
    typedef typename MeshBase::Edge MeshEdge;

    Edge() {}
    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(hkUlong packed)
    {
        m_index = int(packed) & 3;
        m_triangle = linkedTriangle(packed);
    }

    // Two bits per edge encode the cycles 1, 2, 0 and 2, 0, 1.
    static hkLong nextIndex(int index) { return (hkLong(9) >> (index * 2)) & 3; }
    static int nextLinkIndex(int index) { return (9 >> (index * 2)) & 3; }
    static int previousIndex(int index) { return (0x12 >> (index * 2)) & 3; }
    static Triangle* linkedTriangle(hkUlong link) { return reinterpret_cast<Triangle*>(link & ~hkUlong(3)); }

    VertexHandle start() const { return m_triangle->m_vertices[m_index]; }
    VertexHandle end() const { return m_triangle->m_vertices[nextIndex(m_index)]; }
    hkUlong link() const { return m_triangle->m_links[m_index]; }
    MeshEdge next() const { return MeshEdge(m_triangle, nextLinkIndex(m_index)); }
    MeshEdge previous() const { return MeshEdge(m_triangle, previousIndex(m_index)); }
    Triangle* adjacentTriangle() const { return linkedTriangle(link()); }
    bool isValid() const { return m_triangle != 0; }

    MeshEdge inverse() const { return MeshEdge(link()); }
    MeshEdge nextAroundStart() const { return previous().inverse(); }

    MeshEdge previousAroundStart() const
    {
        hkUlong neighbor = link();
        return MeshEdge(linkedTriangle(neighbor), nextLinkIndex(int(neighbor & 3)));
    }

    hkUlong key() const { return hkUint32(m_index) + reinterpret_cast<hkUlong>(m_triangle); }

    template<class Operation>
    __forceinline void applyFan(Operation& operation) const
    {
        const MeshEdge first(m_triangle, m_index);
        MeshEdge edge = first;
        do
        {
            operation(edge);
            const MeshEdge next = edge.nextAroundStart();
            edge = next;
            if (!next.isValid() || next.key() == first.key())
                break;
        } while (true);

        if (!edge.isValid())
        {
            for (edge = first.previousAroundStart(); edge.isValid(); edge = edge.previousAroundStart())
            {
                operation(edge);
            }
        }
    }

    Triangle* m_triangle;
    int m_index;
};
}

struct hkgpMeshBase::Edge : hkgpTopology::Edge<hkgpMeshBase, MeshVertex, Triangle, MeshVertex*>
{
    typedef hkgpTopology::Edge<hkgpMeshBase, MeshVertex, Triangle, MeshVertex*> Base;

    Edge() {}
    Edge(Triangle* triangle, int index) : Base(triangle, index) {}
    explicit Edge(hkUlong packed) : Base(packed) {}
};

class hkgpMesh : public hkReferencedObject
{
public:
    struct SimplifyConfig
    {
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_maxAreaChange;
    };

    void simplify(const SimplifyConfig& config);
    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& plane, bool normalize);
    void collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes);
    int removeOrphanVertices();
    void invalidateConvexHull();
    void setVerticesTag(int tag);

private:
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;
    typedef hkgpMeshBase::MeshVertex Vertex;

    struct FanEdgeCollector
    {
        __forceinline void operator()(const Edge& edge)
        {
            m_edges.pushBack(edge);
        }

        __forceinline void setVerticesTag(int tag) const
        {
            for (int i = 0; i < m_edges.getSize(); ++i)
                m_edges[i].end()->m_tag = tag;
        }

        hkInplaceArray<Edge, 16> m_edges;
    };

    struct CollapseMetric
    {
        __forceinline void operator()(Edge edge)
        {
            Triangle* triangle = edge.m_triangle;
            m_oldArea.add(triangleArea2(triangle));
            hkVector4f oldPlane;
            m_mesh->setPlane(triangle, oldPlane, true);

            hkVector4f oldPosition = edge.start()->m_position;
            edge.start()->m_position = m_position;
            hkSimdFloat32 newArea = triangleArea2(triangle);
            hkVector4f newPlane;
            m_mesh->setPlane(triangle, newPlane, true);
            edge.start()->m_position = oldPosition;

            if (newArea.isGreater(DAT_143828680))
            {
                m_minNormalDot.setMin(m_minNormalDot, oldPlane.dot<3>(newPlane));
                m_newArea.add(newArea);
            }
        }

        static __forceinline hkSimdFloat32 triangleArea2(const Triangle* triangle)
        {
            hkVector4f sideA, sideB, normal;
            sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
            sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
            normal.setCross(sideA, sideB);
            return normal.length<3>();
        }

        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_oldArea;
        hkSimdFloat32 m_newArea;
    };

    Vertex* m_lastVertex;
    Vertex* m_vertices;
    int m_vertexCount;
    Triangle* m_lastTriangle;
    Triangle* m_triangles;
};

static_assert(sizeof(hkgpMeshBase::Edge) == 0x10, "edge layout");
static_assert(offsetof(hkgpMeshBase::Triangle, m_links) == 0x28, "triangle link layout");
static_assert(offsetof(hkgpMeshBase::MeshVertex, m_position) == 0x20, "vertex position layout");
static_assert(offsetof(hkgpMeshBase::MeshVertex, m_tag) == 0x54, "vertex tag layout");
static_assert(sizeof(hkgpMesh::SimplifyConfig) == 0x20, "simplify configuration layout");

// src: PC_PDB_2019 0x141949910
void hkgpMesh::simplify(const SimplifyConfig& config)
{
    bool changed;
    do
    {
        Triangle* triangle = m_triangles;
        changed = false;
        while (triangle)
        {
            Triangle* nextTriangle = triangle->m_next;
            for (int i = 0; i < 3; ++i)
            {
                const Edge edge(triangle, i);
                const Edge inverse = edge.inverse();
                if (!edge.adjacentTriangle())
                    continue;

                CollapseMetric metric;
                metric.m_mesh = this;
                metric.m_position = edge.end()->m_position;
                metric.m_oldArea = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
                metric.m_newArea = metric.m_oldArea;
                metric.m_minNormalDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                edge.applyFan(metric);

                if (metric.m_minNormalDot.isLess(config.m_minNormalDot))
                    continue;
                hkSimdFloat32 areaChange;
                areaChange.setAbs(metric.m_oldArea - metric.m_newArea);
                if (areaChange.isGreater(config.m_maxAreaChange))
                    continue;

                // Keep boundary vertices intact: the start vertex must have a closed fan.
                FanEdgeCollector startFan;
                edge.applyFan(startFan);
                bool closed = true;
                const int edgeCount = startFan.m_edges.getSize();
                for (hkLong j = 0; j < edgeCount; ++j)
                {
                    const Edge& spoke = startFan.m_edges.begin()[j];
                    if (!spoke.adjacentTriangle() || !spoke.next().adjacentTriangle())
                    {
                        closed = false;
                        break;
                    }
                }
                if (!closed)
                    continue;

                FanEdgeCollector endFan;
                inverse.applyFan(endFan);
                // A tag of three identifies a neighbor common to the two endpoint fans.
                startFan.setVerticesTag(0);
                endFan.setVerticesTag(0);
                for (int j = 0; j < startFan.m_edges.getSize(); ++j)
                    ++startFan.m_edges[j].end()->m_tag;
                for (int j = 0; j < endFan.m_edges.getSize(); ++j)
                    endFan.m_edges[j].end()->m_tag += 2;

                int sharedVertices = 0;
                const int startFanSize = startFan.m_edges.getSize();
                for (int j = 0; j < startFanSize; ++j)
                {
                    if (startFan.m_edges[j].end()->m_tag == 3)
                        ++sharedVertices;
                }
                if (sharedVertices == 2)
                {
                    // Both triangles incident to this edge are about to be removed.
                    if (nextTriangle == triangle || nextTriangle == inverse.m_triangle)
                        nextTriangle = edge.next().adjacentTriangle();
                    collapseEdge(edge, false);
                    changed = true;
                    break;
                }
            }
            triangle = nextTriangle;
        }
    } while (changed);

    removeOrphanVertices();
    invalidateConvexHull();
    setVerticesTag(-1);
}
}   // namespace f4m_141949910
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14194ab30
// hkgpMesh::clone   hkgpmesh.cpp:1094
namespace f4m_14194ab40 {
extern void *hkGeometryProcessing_PoolAllocator_allocateNewPool(void *);
extern void *hkgpAbstractMeshDefinitions_List_allocate(void *, void *);
namespace hkgpMeshBase {
struct VertexPool;
struct MeshVertex;
struct BaseVertex {
  hkVector4f m_source, m_position, m_normal, m_data;
  int m_refs, m_tag;
  BaseVertex &operator=(const BaseVertex &v) {
    v.m_source.store<4, HK_IO_BYTE_ALIGNED>(&m_source(0));
    v.m_position.store<4, HK_IO_BYTE_ALIGNED>(&m_position(0));
    v.m_normal.store<4, HK_IO_BYTE_ALIGNED>(&m_normal(0));
    v.m_data.store<4, HK_IO_BYTE_ALIGNED>(&m_data(0));
    m_refs = v.m_refs;
    m_tag = v.m_tag;
    return *this;
  }
};
struct ListNode {
  MeshVertex *next, *previous;
};
struct MeshVertex : ListNode {
  BaseVertex payload;
  VertexPool *owner;
};
struct VertexPool {
  char storage[0xe00];
  MeshVertex *freeList;
  void *next, *previous;
  int count;
};
struct VertexList {
  VertexPool *pool;
  MeshVertex *head;
  int size;
  __forceinline MeshVertex *allocate(const MeshVertex &v) {
    VertexPool *p = pool;
    if (!p || !p->freeList)
      p = static_cast<VertexPool *>(hkGeometryProcessing_PoolAllocator_allocateNewPool(this));
    if (p) {
      MeshVertex *n = p->freeList;
      p->freeList = n->next;
      n->owner = p;
      ++p->count;
      n->payload = v.payload;
      n->previous = 0;
      n->next = head;
      if (head)
        head->previous = n;
      ++size;
      head = n;
      return n;
    }
    return 0;
  }
};
struct Triangle {
  Triangle *next, *previous;
  MeshVertex *vertices[3];
  hkUlong links[3];
};
struct Edge {
  Triangle *triangle;
  unsigned index;

  Edge(Triangle *t = 0, int i = 0) : triangle(t), index(i) {}
  explicit Edge(hkUlong tag) {
    index = unsigned(tag) & 3;
    triangle = reinterpret_cast<Triangle *>(tag & ~hkUlong(3));
  }
  bool isBound() const {
    return (triangle->links[int(index)] & ~hkUlong(3)) != 0;
  }
  hkUlong tag() const { return hkUlong(triangle) + unsigned(index); }
  void bind(const Edge &other) const {
    triangle->links[int(index)] = other.tag();
    if (other.triangle)
      other.triangle->links[int(other.index)] = tag();
  }
};
struct TriangleList {
  void *pool;
  Triangle *head;
  int size;
};
} // namespace hkgpMeshBase
using namespace hkgpMeshBase;
extern unsigned DAT_145b07e70;
extern Edge DAT_145b07e60;
class hkgpMesh : public hkReferencedObject {
  VertexList m_vertices;
  TriangleList m_triangles;
  void *m_iconvexoverlap;
  char meshData[0x50];

public:
  static void *operator new(size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  hkgpMesh();
  hkgpMesh *clone() const;
};
// src: PC_PDB_2019 0x14194ab40
hkgpMesh *hkgpMesh::clone() const {
  hkgpMesh *copy = new hkgpMesh;
  hkPointerMap<MeshVertex *, MeshVertex *> vertices;
  copy->m_iconvexoverlap = m_iconvexoverlap;
  for (MeshVertex *v = m_vertices.head; v; v = v->next) {
    vertices.insert(v, copy->m_vertices.allocate(*v));
  }
  hkPointerMap<hkUlong, hkUlong> edges;
  for (Triangle *t = m_triangles.head; t; t = t->next) {
    Triangle *n = static_cast<Triangle *>(hkgpAbstractMeshDefinitions_List_allocate(&copy->m_triangles, t));
    for (int i = 0; i < 3; ++i)
      n->vertices[i] = vertices.getWithDefault(t->vertices[i], 0);
    for (int i = 0; i < 3; ++i) {
      Edge src(t, i), dst(n, i);
      if (!(t->links[int(src.index)] & ~hkUlong(3))) {
        if (!(DAT_145b07e70 & 1)) {
          DAT_145b07e70 |= 1;
          DAT_145b07e60.triangle = 0;
          DAT_145b07e60.index = 0;
        }
        dst.bind(DAT_145b07e60);
      } else {
        Edge other(t->links[int(src.index)]);
        Edge match(edges.getWithDefault(other.tag(), 0));
        if (match.triangle) {
          dst.bind(match);
          edges.remove(src.tag());
        } else
          edges.insert(src.tag(), dst.tag());
      }
    }
  }
  return copy;
}
}   // namespace f4m_14194ab40

// @f4 0x14194b0f0
// hkgpMesh::rebuildConvexHull   hkgpmesh.cpp:1180
namespace f4m_14194b100 {
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkUint16 m_flags;
        hkReal m_minCosAngle;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
        bool m_useOriginalPositions;
        bool m_sortInputs;
        bool m_simplify;
        bool m_keepCollinearPoints;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(const hkVector4f* positions, int count, const BuildConfig& config);
    int getDimensions() const;

private:
    struct UserObject;

    class hkgpConvexHullImpl* m_impl;
    void* m_userData;
    UserObject* m_userObject;

public:
    void* operator new(hk_size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }

    void operator delete(void* memory, hk_size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};

class hkgpMesh : public hkReferencedObject
{
public:
    void invalidateConvexHull();
    int fetchPositions(hkArray<hkVector4f>& positions) const;
    bool rebuildConvexHull();

private:
    struct Vertex;
    struct Triangle;

    template <class Element>
    struct List
    {
        Element* m_first;
        Element* m_last;
        int m_size;
    };

    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
    void* m_material;
    void* m_tree;
    hkArray<void*> m_auxiliaryData[3];
    hkgpConvexHull* m_convexHull;
};

// src: PC_PDB_2019 0x14194b100
bool hkgpMesh::rebuildConvexHull()
{
    invalidateConvexHull();
    if (m_vertices.m_size > 3) {
        hkgpConvexHull::BuildConfig config;
        config.m_buildIndices = true;
        config.m_buildMassProperties = true;
        m_convexHull = new hkgpConvexHull;

        hkArray<hkVector4f> positions;
        fetchPositions(positions);
        m_convexHull->build(positions.begin(), positions.getSize(), config);
        if (m_convexHull->getDimensions() != 3) {
            delete m_convexHull;
            m_convexHull = 0;
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14194b100

// @f4 0x14194b790
// hkgpMesh::appendToGeometry   hkgpmesh.cpp:1235
namespace f4m_14194b7a0 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkgpMesh
{
public:
    struct Vertex
    {
        Vertex* m_next;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        hkVector4f m_position;
    };

    struct Triangle
    {
        Triangle* m_next;
        uint64_t unk08;
        Vertex* m_vertices[3];
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        int m_material;
    };

    void appendToGeometry(hkGeometry& geom, bool flipOrientation) const; // src: PC_PDB_2019 0x14194b7a0

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Vertex* m_vertices;
    int m_numVertices;
    uint32_t unk24;
    uint64_t unk28;
    Triangle* m_triangles;
    int m_numTriangles;
};

// src: PC_PDB_2019 0x14194b7a0
void hkgpMesh::appendToGeometry(hkGeometry& geom, bool flipOrientation) const
{
    if (m_numTriangles > 0)
    {
        const int baseVertexIndex = geom.m_vertices.getSize();
        hkVector4f* vertices = geom.m_vertices.expandBy(m_numVertices);
        hkGeometry::Triangle* triangles = geom.m_triangles.expandBy(m_numTriangles);
        hkPointerMap<const Vertex*, int> indices;
        indices.reserve(m_numVertices + 1);
        for (const Vertex* v = m_vertices; v; v = v->m_next)
        {
            indices.insert(v, indices.getSize() + baseVertexIndex);
            *vertices++ = v->m_position;
        }
        for (const Triangle* t = m_triangles; t; t = t->m_next)
        {
            triangles->m_a = indices.getWithDefault(t->m_vertices[0], -1);
            triangles->m_b = indices.getWithDefault(t->m_vertices[1], -1);
            triangles->m_c = indices.getWithDefault(t->m_vertices[2], -1);
            triangles->m_material = t->m_material;
            if (flipOrientation)
            {
                int tmp = triangles->m_b;
                triangles->m_b = triangles->m_c;
                triangles->m_c = tmp;
            }
            ++triangles;
        }
    }
}
}   // namespace f4m_14194b7a0

// @f4 0x14194d240
// hkgpMesh::appendFromConvexHull   hkgpmesh.cpp:1483
namespace f4m_14194d250 {
// src: Havok SDK (hkgpMesh::appendFromConvexHull): appends the triangles of a convex hull to the mesh by building its
// geometry into a temporary hkGeometry.

// src: Havok SDK
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

// src: Havok SDK
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: Havok SDK
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: Havok SDK
class hkTransformf
{
public:
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

extern const hkTransformf DAT_143828620;   // the identity transform

// src: Havok SDK
class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject() {}

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: RTTI (hkGeometry), Havok SDK
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;   // 10
    hkArray<Triangle> m_triangles;    // 20
};

// src: Havok SDK
class hkgpConvexHull
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };

    void generateGeometry(Inputs source, hkGeometry& geometryOut, int material = -1, bool batchMode = true) const;
};

// src: Havok SDK
class hkgpMesh
{
public:
    void appendFromGeometry(const hkGeometry& geometry, const hkTransformf& transform, int material, bool flipOrientation,
                            bool weld);
    void appendFromConvexHull(const hkgpConvexHull* hull);
};

void hkgpMesh::appendFromConvexHull(const hkgpConvexHull* hull)
{
    hkGeometry geometry;
    hull->generateGeometry(hkgpConvexHull::SOURCE_VERTICES, geometry);
    appendFromGeometry(geometry, DAT_143828620, -1, false, true);
}
}   // namespace f4m_14194d250

// @f4 0x14194d4b0
// hkgpMesh::removeButterflies   hkgpmesh.cpp:2373
namespace f4m_14194d4c0 {
extern const char DAT_142de10f0[];  // "Butterflies found: "
extern const char DAT_142de1098[];  // source file name for the report

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_PTR>
struct Edge
{
    EDGE next() const { return EDGE(m_triangle, (9 >> (m_index << 1)) & 3); }
    EDGE prev() const { return EDGE(m_triangle, (18 >> (m_index << 1)) & 3); }
    EDGE link() const
    {
        return EDGE(m_triangle->m_links[m_index]);
    }
    EDGE turnCw() const { return link().next(); }
    EDGE turnCcw() const { return prev().link(); }
    VERTEX* start() const { return m_triangle->m_vertices[m_index]; }
    bool isValid() const { return m_triangle != 0; }
    hkUlong uid() const { return hkUlong(m_triangle) + unsigned(m_index); }
    bool operator!=(const Edge& other) const { return uid() != other.uid(); }

    template <typename T>
    __forceinline bool applyFan(T& functor) const
    {
        const EDGE root(m_triangle, m_index);
        EDGE e = root;
        do
        {
            if (!functor(e))
                return false;
            e = e.turnCcw();
        } while (e.isValid() && e != root);
        if (!e.isValid())
        {
            for (e = root.turnCw(); e.isValid(); e = e.turnCw())
            {
                if (!functor(e))
                    return false;
            }
        }
        return true;
    }

    TRIANGLE* m_triangle;
    int m_index;
};
}

namespace hkgpMeshBase
{
struct BaseVertex;
struct Vertex;
struct Triangle;

struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    Edge() {}
    explicit Edge(hkUlong uid)
    {
        m_index = int(uid & 3);
        m_triangle = reinterpret_cast<Triangle*>(uid & ~hkUlong(3));
    }
    Edge(Triangle* triangle, int index)
    {
        m_triangle = triangle;
        m_index = index;
    }
};

struct Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    hkVector4f m_userVector;
    int m_refs;
    int m_tag;
};

struct Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
};
}

namespace hkgpAbstractMeshDefinitions
{
template <typename T, typename BASE, typename ALLOCATOR>
struct List
{
    struct Item;

    T* allocate(const T& value);

    void* m_allocator;
    T* m_used;
    int m_numUsed;
};
}

namespace hkGeometryProcessing
{
template <typename T, int N, typename ALLOCATOR>
struct PoolAllocator;
}

class hkgpMesh
{
public:
    typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexPool;
    typedef hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex, hkgpMeshBase::BaseVertex, VertexPool> VertexBaseList;
    typedef hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex, VertexBaseList::Item, VertexPool> VertexList;

    struct FanEdgeCollector
    {
        bool operator()(const hkgpMeshBase::Edge& e)
        {
            m_edges.pushBack(e);
            return true;
        }

        hkInplaceArray<hkgpMeshBase::Edge, 16> m_edges;
    };

    int removeButterflies(int tag);

    void* m_edgeData[2];
    VertexList m_vertices;
    hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Triangle, void, void> m_triangles;
};

// src: PC_PDB_2019 0x14194d4c0
int hkgpMesh::removeButterflies(int tag)
{
    int numButterflies = 0;
    for (hkgpMeshBase::Vertex* v = m_vertices.m_used; v; v = v->m_next)
        v->m_refs = 0;
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        t->m_vertices[0]->m_refs++;
        t->m_vertices[1]->m_refs++;
        t->m_vertices[2]->m_refs++;
    }
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        for (int i = 0; i < 3; ++i)
        {
            hkgpMeshBase::Edge e(t, i);
            FanEdgeCollector fan;
            hkgpMeshBase::Vertex* v = e.m_triangle->m_vertices[e.m_index];
            e.applyFan(fan);
            if (fan.m_edges.getSize() < v->m_refs)
            {
                hkgpMeshBase::Vertex* nv = m_vertices.allocate(*v);
                v->m_refs -= fan.m_edges.getSize();
                v->m_tag = tag;
                nv->m_refs = fan.m_edges.getSize();
                nv->m_tag = tag;
                for (int j = 0; j < fan.m_edges.getSize(); ++j)
                    fan.m_edges[j].m_triangle->m_vertices[fan.m_edges[j].m_index] = nv;
                ++numButterflies;
            }
        }
    }
    if (numButterflies)
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << DAT_142de10f0 << numButterflies;
        hkError::messageReport(-1, reportBuf, DAT_142de1098, 2411);
    }
    return numButterflies;
}
}   // namespace f4m_14194d4c0

// @f4 0x14194eff0
// hkgpMesh::buildPlaneIndices   hkgpmesh.cpp:1798
#pragma push_macro("g_vectorfConstants")
namespace f4m_14194f000 {
#define g_vectorfConstants g_vectorfConstants_f

// src: RTTI hkgpMeshBase template arguments; triangle list and plane layouts from mesh routines.
class hkgpMeshBase
{
public:
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        struct Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
        int m_planeIndex;
        int m_material;
    };

    struct Edge
    {
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkReferencedObject, public hkgpMeshBase
{
public:
    int buildPlaneIndices(float normalThreshold, float distanceThreshold, bool matchMaterials);
    void fetchAreaSortedTriangles(hkArray<Triangle*>& triangles, bool resetPlaneIndices) const;

private:
    char m_vertexList[0x18];
    struct
    {
        void* m_pool;
        Triangle* m_head;
        int m_size;
    } m_triangles;
    char m_meshState[0x20];
    hkArray<hkVector4f> m_planes;
    hkArray<Triangle*> m_planeTriangles;
};

// src: PC_PDB_2019 0x14194f000
int hkgpMesh::buildPlaneIndices(float normalThreshold, float distanceThreshold, bool matchMaterials)
{
    m_planes.clear();
    m_planeTriangles.clear();
    if (m_triangles.m_size == 0)
    {
        return 0;
    }

    hkArray<Triangle*> triangles;
    fetchAreaSortedTriangles(triangles, true);
    hkArray<Edge> pending;
    const hkSimdFloat32 minNormalDot = hkSimdFloat32::fromFloat(normalThreshold);
    const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(distanceThreshold);

    for (int triangleIndex = 0; triangleIndex < triangles.getSize(); ++triangleIndex)
    {
        Triangle* triangle = triangles[triangleIndex];
        if (triangle->m_planeIndex >= 0)
        {
            continue;
        }
        if (triangle->m_plane.isNormalized<3>(1e-4f))
        {
            hkVector4f plane;
            plane.load<4>(&triangle->m_plane(0));
            triangle->m_planeIndex = m_planes.getSize();
            pending.clear();
            const Edge firstEdge(triangle, 0);
            pending.pushBack(firstEdge);
            pending.pushBack(Edge(triangle, 1));
            pending.pushBack(Edge(triangle, 2));
            m_planes.pushBack(plane);
            m_planeTriangles.pushBack(triangle);

            while (pending.getSize() != 0)
            {
                const Edge& edge = pending[pending.getSize() - 1];
                const hkUlong link = edge.m_triangle->m_links[edge.m_index];
                pending.popBack();
                const int neighborEdge = static_cast<int>(link & 3);
                Triangle* neighbor = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
                if (neighbor && neighbor->m_planeIndex == -1 &&
                    (!matchMaterials || neighbor->m_material == triangle->m_material))
                {
                    if (plane.dot<3>(neighbor->m_plane).isGreaterEqual(minNormalDot))
                    {
                        hkSimdFloat32 distance;
                        distance.setAbs(plane.getComponent<3>() - neighbor->m_plane.getComponent<3>());
                        if (!distance.isGreater(maxDistance))
                        {
                            neighbor->m_planeIndex = triangle->m_planeIndex;
                            const int edgeShift = 2 * neighborEdge;
                            pending.pushBack(Edge(neighbor, (0x09 >> edgeShift) & 3));
                            pending.pushBack(Edge(neighbor, (0x12 >> edgeShift) & 3));
                        }
                    }
                }
            }
        }
    }
    return m_planes.getSize();
}
}   // namespace f4m_14194f000
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14194f7a0
// hkgpMesh::projectPointOnSurface   hkgpmesh.cpp:1905
namespace f4m_14194f7b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

class hkgpConvexHull;

class hkgpMeshBase
{
public:
	struct Triangle;
};

// src: PDB 1.10.155 (member layout of hkgpMesh)
class hkgpMesh
{
public:
	struct IConvexOverlap;

	hkSimdFloat32 projectPointOnSurface(float offset, hkVector4f& point, int iterations) const;
	hkSimdFloat32 squaredDistanceToPoint(const hkVector4f& point, hkVector4f& normal, hkVector4fComparison& inside) const;

	uint8_t unknown000[0x40];
	const IConvexOverlap* m_iconvexoverlap;
	void* m_trianglesTree;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
	hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_planeRoots;
	hkgpConvexHull* m_convexHull;
	bool m_hasErrors;
	bool m_hasPerVertexNormals;
	float m_epsMinEdgeSqLength;
	float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x14194f7b0
hkSimdFloat32 hkgpMesh::projectPointOnSurface(float offset, hkVector4f& point, int iterations) const
{
	const hkSimdFloat32 sOffset = hkSimdFloat32::fromFloat(offset);
	hkSimdFloat32 distance;
	distance.setZero();
	hkVector4f normal;
	normal.setZero();
	hkVector4fComparison inside;
	hkInplaceArray<hkVector4f, 32, hkContainerHeapAllocator> samples;
	samples.reserve(iterations);
	for (int i = 0; i < iterations; ++i)
	{
		distance.setFlipSign(squaredDistanceToPoint(point, normal, inside).sqrt(), inside);
		point.addMul((sOffset - distance) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), normal);
		samples.pushBackUnchecked(point);
	}
	point.setZero();
	const unsigned int numSamples = samples.getSize(); // Q14: the sample count, kept for the bytes (589 B with it, 590 B with the loop bound written as an inline size expression; the PDB lists no such local)
	for (int i = 0; i < static_cast<int>(numSamples); ++i)
	{
		point.add(samples[i]);
	}
	hkSimdFloat32 invCount;
	invCount.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::fromInt32(numSamples));
	point.mul(invCount);
	distance.setFlipSign(squaredDistanceToPoint(point, normal, inside).sqrt(), inside);
	return distance;
}
}   // namespace f4m_14194f7b0

// @f4 0x141951500
// hkgpMesh::bindEdge   hkgpmesh.cpp:2449
namespace f4m_141951510 {
// src: PC_PDB_2019 mesh types; reasoned names for the linked lists and tagged adjacency.
struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        static int nextIndex(int index)
        {
            // Two bits per index encode the successor sequence 1, 2, 0.
            return static_cast<int>((hkLong(9) >> (index << 1)) & 3);
        }

        bool isNaked() const
        {
            return (m_triangle->m_links[m_index] & ~hkUlong(3)) == 0;
        }

        Vertex* start() const
        {
            return m_triangle->m_vertices[m_index];
        }

        Vertex* end() const
        {
            return m_triangle->m_vertices[nextIndex(m_index)];
        }

        void bind(const Edge& other) const
        {
            if (m_triangle)
            {
                m_triangle->m_links[m_index] =
                    reinterpret_cast<hkUlong>(other.m_triangle) + static_cast<hkUint32>(other.m_index);
            }
        }
    };
};

// src: PC_PDB_2019 mesh base; reasoned names for the pool-backed lists.
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
protected:
    virtual ~hkgpAbstractMesh();

    template <class Item>
    struct List
    {
        struct Pool;
        Pool* m_pools;
        Item* m_freeItems;
        Item* m_head;
    };

    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
};

// src: PC_PDB_2019
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                      hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    bool bindEdge(hkgpMeshBase::Edge edge, bool onlyToNaked, bool mustMatch);
};

// src: PC_PDB_2019 0x141951510
bool hkgpMesh::bindEdge(hkgpMeshBase::Edge edge, bool onlyToNaked, bool mustMatch)
{
    const int sourceIndex = edge.m_index;
    hkgpMeshBase::Triangle* const sourceTriangle = edge.m_triangle;
    const hkBool requireNaked(onlyToNaked);
    if ((sourceTriangle->m_links[sourceIndex] & ~hkUlong(3)) == 0)
    {
        hkgpMeshBase::Vertex* start = sourceTriangle->m_vertices[sourceIndex];
        hkgpMeshBase::Vertex* end = sourceTriangle->m_vertices[hkgpMeshBase::Edge::nextIndex(sourceIndex)];
        hkgpMeshBase::Triangle* triangle = m_triangles.m_head;
        if (triangle)
        {
            do
            {
                int index = 0;
                do
                {
                    const hkgpMeshBase::Edge opposite = {triangle, index};
                    if ((!requireNaked || opposite.isNaked()) && opposite.end() == start && opposite.start() == end)
                    {
                        opposite.bind(edge);
                        edge.bind(opposite);
                        return true;
                    }
                } while (++index < 3);
                triangle = triangle->m_next;
            } while (triangle);
        }
        if (mustMatch)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unmatched edge";
            if (hkError::messageError(0x1fb636c8, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2469))
            {
                __debugbreak();
            }
        }
        return false;
    }
    return true;
}
}   // namespace f4m_141951510

// @f4 0x1419535d0
// hkgpMesh::fixTJunctions   hkgpmesh.cpp:2788
#pragma push_macro("g_vectorfConstants")
namespace f4m_1419535e0 {
#define g_vectorfConstants g_vectorfConstants_f

template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct hkgpMeshBase {
  struct Vertex {
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position;
  };
  struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
  };
  struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge(Triangle *tri, int index) : m_triangle(tri), m_index(index) {}
    bool isNaked() const {
      return !(m_triangle->m_links[int(m_index)] & ~hkUlong(3));
    }
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    Vertex *end() const {
      return m_triangle->m_vertices[(hkLong(9) >> (m_index << 1)) & 3];
    }
    Edge prev() const { return Edge(m_triangle, (18 >> (m_index << 1)) & 3); }
  };
};
namespace hkgpMeshInternals {
struct SimpleCollector {
  hkArray<hkgpMeshBase::Triangle *> m_triangles;
};
} // namespace hkgpMeshInternals
namespace hkcdDynamicTree {
struct DynamicStoragePtr;
template <class Storage> struct Tree {};
} // namespace hkcdDynamicTree
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> TrianglesTree;
namespace hkcdTreeQueriesStacks {
template <int N, class Value> struct Dynamic {
  hkLocalArray<Value> m_stack;
  __forceinline Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int N, int Options>
struct hkcdTreeQueries {
  template <class Collector> struct AabbOverlapsWithEarlyExitWrapper {
    Collector &m_query;
    int m_continue;
    hkAabb m_aabb;
  };
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
  template <class Tree, class Collector>
  static __forceinline void aabbOverlaps(const Tree &tree, const hkAabb &aabb,
                                         Collector &collector) {
    AabbOverlapsWithEarlyExitWrapper<Collector> query = {collector, 1, aabb};
    Stack<N, hkUlong> stack;
    unary(tree, stack, query);
  }
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
extern const char DAT_142de1190[];
extern int hkError_messageWarning(int, const char *, const char *, int);
class hkGeometryProcessing {
public:
  static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f &,
                                                      const hkVector4f &,
                                                      const hkVector4f &,
                                                      hkSimdFloat32 &);
};
template <class Item> struct MeshList {
  void *m_allocator;
  Item *m_first;
  int m_size;
};
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
protected:
  MeshList<Vertex> m_vertices;
  MeshList<Triangle> m_triangles;
};
class hkgpMesh
    : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                              hkgpMeshBase::Triangle,
                              hkContainerHeapAllocator> {
  typedef hkgpMeshBase::Triangle Triangle;
  typedef hkgpMeshBase::Edge Edge;
  typedef hkgpMeshBase::Vertex Vertex;
  const void *m_iconvexoverlap;
  void *m_trianglesTree;
  hkArray<hkVector4f> m_randSamples, m_planes;
  hkArray<Triangle *> m_planeRoots;
  void *m_convexHull;
  bool m_hasErrors, m_hasPerVertexNormals;

public:
  void rebuildTrianglesTree(float);
  Edge splitEdge(Edge, Vertex *, bool);
  void fixBindings();
  void fixTJunctions(float maxDistanceToEdgeR, bool report);
};
// src: PC_PDB_2019 0x1419535e0
void hkgpMesh::fixTJunctions(float maxDistanceToEdgeR, bool report) {
  {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142de1190;
    hkError_messageWarning(0xbdc2708e, assertBuf,
                  "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2789);
  }
  hkSimdFloat32 maxDistanceToEdge =
      hkSimdFloat32::fromFloat(maxDistanceToEdgeR);
  hkSimdFloat32 maxDistanceSquared = maxDistanceToEdge * maxDistanceToEdge;
  int numFixed = 0;
  rebuildTrianglesTree(0);
  bool changed;
  do {
    changed = false;
    for (Triangle *tri = m_triangles.m_first; tri; tri = tri->m_next) {
      for (int i = 0; i < 3; ++i) {
        Edge e(tri, i);
        if (e.isNaked()) {
          const hkVector4f &start = e.start()->m_position;
          hkgpMeshInternals::SimpleCollector triangles;
          hkAabb bounds(start, start);
          bounds.includePoint(e.end()->m_position);
          bounds.expandBy(maxDistanceToEdge + maxDistanceToEdge);
          MeshQueries::aabbOverlaps(
              *static_cast<const TrianglesTree *>(m_trianglesTree), bounds,
              triangles);
          for (int j = 0; j < triangles.m_triangles.getSize() && !changed;
               ++j) {
            Triangle *other = triangles.m_triangles[j];
            if (other != tri) {

              for (int k = 0; k < 3; ++k) {
                Edge otherEdge(other, k);
                if (otherEdge.isNaked() || otherEdge.prev().isNaked()) {
                  Vertex *vertex = other->m_vertices[k];
                  const hkVector4f &p = vertex->m_position;
                  if (p.distanceToSquared(e.start()->m_position)
                          .isGreater(maxDistanceSquared) &&
                      p.distanceToSquared(e.end()->m_position)
                          .isGreater(maxDistanceSquared)) {
                    hkSimdFloat32 toi;
                    hkSimdFloat32 sqDistance =
                        hkGeometryProcessing::squaredDistanceFromPointToLine(
                            p, e.start()->m_position, e.end()->m_position, toi);

                    if (toi.isGreater(
                            hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) &&
                        toi.isLess(
                            hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                            hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) &&
                        sqDistance.isLessEqual(maxDistanceSquared)) {
                      splitEdge(e, vertex, false);
                      rebuildTrianglesTree(0);
                      changed = true;
                      ++numFixed;
                      break;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  } while (changed);
  if (report && numFixed) {
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << "T-Junctions fixed: " << numFixed;
      hkError::messageReport(-1, reportBuf,
                             "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2847);
    }
    fixBindings();
    m_hasPerVertexNormals = false;
  }
}
}   // namespace f4m_1419535e0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141953af0
// hkgpMesh::fixBindings   hkgpmesh.cpp:2855
namespace f4m_141953b00 {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};

struct hkgpMeshBase::Triangle {
  Triangle *m_prev;
  Triangle *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}

  Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  bool canBind(const Edge& b) const {
    return !b.m_triangle || (start() == b.m_triangle->m_vertices[(hkLong(9) >> (b.m_index*2)) & 3] &&
      m_triangle->m_vertices[(hkLong(9) >> (m_index*2)) & 3] == b.start());
  }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
};
class hkgpMesh : public hkgpMeshBase {
  char m_vertexStorage[48];
  Triangle* m_triangles;
  char m_meshState[81];
  bool m_hasPerVertexNormals;
public:
  void fixBindings();
};
// src: PC_PDB_2019 0x141953b00
void hkgpMesh::fixBindings() {
  hkArray<Edge> nakedEdges;
  int numFixed = 0;
  nakedEdges.reserve(1024);
  for (Triangle* tri = m_triangles; tri; tri = tri->m_prev) {
    for (int i = 0; i < 3; ++i) {
      if (!Edge(tri,i).link().m_triangle) nakedEdges.pushBack(Edge(tri,i));
    }
  }
  int count = nakedEdges.getSize();
  for (int i = 0; i < nakedEdges.getSize(); ++i) {
    for (int j = i + 1; j < nakedEdges.getSize(); ++j) {
      Edge& a = nakedEdges[i];
      Edge& b = nakedEdges[j];
      if (a.canBind(b)) {
        a.m_triangle->m_links[int(a.m_index)] = hkUlong(b.m_triangle) + b.m_index;
        if (b.m_triangle) b.m_triangle->m_links[int(b.m_index)] = hkUlong(a.m_triangle) + a.m_index;
        nakedEdges.removeAt(j);
        ++numFixed;
        --i;
        break;
      }
    }
  }
  if (count) {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Naked edges found: " << count << " fixed:" << (numFixed * 2);
    hkError::messageReport(-1,reportBuf,"GeometryProcessing\\Mesh\\hkgpMesh.cpp",2881);
  }
  m_hasPerVertexNormals = false;
}
}   // namespace f4m_141953b00

// @f4 0x141955000
// hkgpMesh::enumerateTriangleOverlaps   hkgpmesh.cpp:3064
namespace f4m_141955010 {
namespace hkAabbUtil
{
void calcAabb(const hkVector4f* points, int count, hkAabb& bounds);
}

hkUint32 hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct hkgpMeshBase
{
    struct MeshVertex
    {
        unsigned char m_vertexLinks[0x20];
        hkVector4f m_position;
    };

    struct Triangle
    {
        unsigned char m_triangleLinks[0x10];
        MeshVertex* m_vertices[3];
    };
};

namespace hkgpMeshInternals
{
struct SimpleCollector : hkArray<hkgpMeshBase::Triangle*>
{
};
}

namespace hkcdDynamicTree
{
struct DynamicStoragePtr;
template <typename Storage> struct Tree;
}

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        T* buffer = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_data = buffer;
        m_localData = buffer;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localData == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localData, m_initialCapacity);
    }

private:
    T* m_localData;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
    template <int MinCapacity, typename T>
    struct Dynamic : hkLocalArray<T>
    {
        explicit __forceinline Dynamic(int capacity)
            : hkLocalArray<T>(capacity > MinCapacity ? capacity : MinCapacity)
        {
        }

        __forceinline ~Dynamic() {}
    };
}

template <template <int, typename> class StackPolicy, int StackCapacity, int Options>
struct hkcdTreeQueries
{
    template <typename Collector>
    struct AabbOverlapsWithEarlyExitWrapper
    {
        __forceinline AabbOverlapsWithEarlyExitWrapper(const hkAabb& aabb, Collector& collector)
        {
            m_aabb = aabb;
            m_collector = &collector;
            m_continue = 1;
        }

        Collector* m_collector;
        hkBool32 m_continue;
        hkAabb m_aabb;
    };

    template <typename Tree, typename Stack, typename Visitor>
    static void unary(const Tree& tree, Stack& stack, Visitor& visitor);

    template <typename Tree, typename Collector>
    static __forceinline void aabbOverlapsWithEarlyExit(const Tree& tree, const hkAabb& aabb, Collector& collector)
    {
        AabbOverlapsWithEarlyExitWrapper<Collector> visitor(aabb, collector);
        StackPolicy<StackCapacity, hkUint64> stack(StackCapacity);
        unary(tree, stack, visitor);
    }
};

class hkgpMesh
{
public:
    void enumerateTriangleOverlaps(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                   hkArray<hkgpMeshBase::Triangle*>& overlaps) const;

private:
    unsigned char m_meshBase[0x48];
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>* m_trianglesTree;
};

static inline void copyPosition(const hkVector4f& source, hkVector4f& destination)
{
    const hkQuadFloat32 value = _mm_load_ps(source.getQuad().m128_f32);
    _mm_store_si128(reinterpret_cast<__m128i*>(&destination.getQuad()), _mm_castps_si128(value));
}

// src: PC_PDB_2019 0x141955010
void hkgpMesh::enumerateTriangleOverlaps(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                       hkArray<hkgpMeshBase::Triangle*>& overlaps) const
{
    hkVector4f query[3];
    copyPosition(a, query[0]);
    copyPosition(b, query[1]);
    copyPosition(c, query[2]);
    hkAabb bounds;
    hkgpMeshInternals::SimpleCollector candidates;
    hkAabbUtil::calcAabb(query, 3, bounds);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(*m_trianglesTree, bounds,
                                                                                  candidates);

    for (int i = 0; i < candidates.getSize(); ++i) {
        hkVector4f triangle[3];
        copyPosition(candidates[i]->m_vertices[0]->m_position, triangle[0]);
        copyPosition(candidates[i]->m_vertices[1]->m_position, triangle[1]);
        copyPosition(candidates[i]->m_vertices[2]->m_position, triangle[2]);
        if (hkcdIntersectTriangleTriangle(query, triangle)) {
            overlaps.pushBack(candidates[i]);
        }
    }
}
}   // namespace f4m_141955010

// @f4 0x1419552a0
// hkgpMesh::checkTriangleOverlap   hkgpmesh.cpp:3081
namespace f4m_1419552b0 {
// hkLocalArray: an hkArray whose first buffer comes from the memory router's
// stack allocator.  // src: PDB 1.10.155
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkgpMeshInternals
{
    // Tests whether a triangle overlaps the mesh's triangle tree.
    struct TriangleOverlap
    {
        int m_found;
        hkVector4f m_vertices[3];
    };
}

// Wraps a query functor so the tree walk stops at the first hit.
template <typename Query>
struct AabbOverlapsWithEarlyExitWrapper
{
    Query* m_query;
    hkBool32 m_continue;
    hkAabb m_aabb;
};

namespace hkAabbUtil
{
    void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabb);
}

extern "C" void hkcdTreeQueries_unary(const void* tree, void* stack, void* query);

class hkgpMesh
{
public:
    unsigned int checkTriangleOverlap(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c) const;

private:
    unsigned char m_baseClass[0x48];
    const void* m_trianglesTree;   // 0x48
};

// src: PC_PDB_2019 0x1419552b0
unsigned int hkgpMesh::checkTriangleOverlap(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c) const
{
    hkgpMeshInternals::TriangleOverlap overlap;
    hkAabb aabb;
    AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap> query;

    overlap.m_found = 0;
    overlap.m_vertices[0] = a;
    overlap.m_vertices[1] = b;
    overlap.m_vertices[2] = c;
    hkAabbUtil::calcAabb(overlap.m_vertices, 3, aabb);

    query.m_aabb = aabb;
    query.m_query = &overlap;
    query.m_continue = 1;

    const void* trianglesTree = m_trianglesTree;

    {
        hkLocalArray<unsigned __int64> stackInstance(64);
        hkcdTreeQueries_unary(trianglesTree, &stackInstance, &query);
    }

    return overlap.m_found;
}
}   // namespace f4m_1419552b0

// @f4 0x141955930
// hkgpMesh::countFanPlanes   hkgpmesh.cpp:3244
namespace f4m_141955940 {
namespace hkgpTopology
{
    template <typename EdgeType, typename Vertex, typename Triangle, typename Link>
    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        bool isValid() const { return m_triangle != 0; }

        Link getPackedLink() const
        {
            return reinterpret_cast<Link>(reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index));
        }

        bool operator==(const EdgeType& other) const
        {
            return getPackedLink() == other.getPackedLink();
        }

        EdgeType getPrev() const { return EdgeType(m_triangle, (0x12 >> (2 * m_index)) & 3); }
        EdgeType getNext() const { return EdgeType(m_triangle, (0x09 >> (2 * m_index)) & 3); }

        EdgeType getLink() const
        {
            const hkUlong link = reinterpret_cast<hkUlong>(m_triangle->m_links[m_index]);
            EdgeType result;
            result.m_index = static_cast<int>(link) & 3;
            result.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
            return result;
        }

        template <typename Policy>
        __forceinline bool applyFan(Policy& policy) const
        {
            const EdgeType start(m_triangle, m_index);
            EdgeType current(start);
            for (;;) {
                if (!policy(current)) {
                    return false;
                }
                current = current.getPrev().getLink();
                if (!current.isValid()) {
                    break;
                }
                if (current == start) {
                    return true;
                }
            }

            for (current = start.getLink().getNext(); current.isValid(); current = current.getLink().getNext()) {
                if (!policy(current)) {
                    return false;
                }
            }
            return true;
        }

        Triangle* m_triangle;
        int m_index;
    };
}

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Triangle*>
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Triangle*>(triangle, index) {}
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        Triangle* m_links[3];
        char m_planeData[0x14];
        int m_planeIndex;
    };
};

class hkgpMesh
{
public:
    struct FanEdgeCollector
    {
        bool operator()(const hkgpMeshBase::Edge& edge)
        {
            m_edges.pushBack(edge);
            return true;
        }

        __forceinline int countPlanes() const
        {
            hkPointerMap<hkUlong, int> planes;
            planes.reserve(16);
            for (int i = 0; i < m_edges.getSize(); ++i) {
                if (!planes.getWithDefault(m_edges[i].m_triangle->m_planeIndex, 0)) {
                    planes.insert(m_edges[i].m_triangle->m_planeIndex, 1);
                }
            }
            return planes.getSize();
        }

        hkInplaceArray<hkgpMeshBase::Edge, 16> m_edges;
    };

    int countFanPlanes(hkgpMeshBase::Edge edge) const;
};

// src: shared mesh symbols (reasoned from the fan collector and plane remapping)
int hkgpMesh::countFanPlanes(hkgpMeshBase::Edge edge) const
{
    FanEdgeCollector fan;
    edge.applyFan(fan);
    return fan.countPlanes();
}
}   // namespace f4m_141955940

// @f4 0x141955d40
// hkgpMesh::checkEdgeCollapseConvex   hkgpmesh.cpp:3274
namespace f4m_141955d50 {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};

struct hkgpMeshBase::Triangle {
  Triangle *m_prev;
  Triangle *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}

  Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  Edge next() const { return Edge(m_triangle, (9 >> (m_index * 2)) & 3); }
  Edge prev() const { return Edge(m_triangle, (18 >> (m_index * 2)) & 3); }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
  bool operator!=(const Edge &other) const {
    return hkUlong(m_triangle) + unsigned(m_index) !=
           hkUlong(other.m_triangle) + unsigned(other.m_index);
  }
};
class hkgpMesh : public hkgpMeshBase {
public:
  struct FanEdgeCollector {
    hkInplaceArray<Edge, 16> m_edges;
    bool operator()(const Edge &edge) {
      m_edges.pushBack(edge);
      return true;
    }
  };
  hkBool checkEdgeCollapseConvex(const FanEdgeCollector& fan, Edge edge) const;
  hkBool checkEdgeCollapseConvex(Edge edge) const;
};
// src: PC_PDB_2019 0x141955d50
hkBool hkgpMesh::checkEdgeCollapseConvex(Edge edge) const {
  FanEdgeCollector fan;
    Edge start(edge.m_triangle, edge.m_index);
    Edge cursor = start;
    do {
      fan(cursor);
      cursor = cursor.prev().link();
    } while (cursor.m_triangle && cursor != start);
    if (!cursor.m_triangle) {
      cursor = start.link().next();
      while (cursor.m_triangle) {
        fan(cursor);
        cursor = cursor.link().next();
      }
    }
  return checkEdgeCollapseConvex(fan, edge);
}
}   // namespace f4m_141955d50

// @f4 0x1419566d0
// hkgpMesh::computeQEM   hkgpmesh.cpp:3290
namespace f4m_1419566e0 {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};

struct hkgpMeshBase::Vertex {
  Vertex *m_prev;
  Vertex *m_next;
  hkVector4f m_source, m_position, m_normal, m_data;
  int m_refs, m_tag;
};
struct hkgpMeshBase::Triangle {
  Triangle *m_prev;
  Triangle *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}

  Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (m_index * 2)) & 3]; }
  Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> (m_index * 2)) & 3]; }
  Edge next() const { return Edge(m_triangle, (9 >> (m_index * 2)) & 3); }
  Edge prev() const { return Edge(m_triangle, (18 >> (m_index * 2)) & 3); }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
  template <class Collector>
  __forceinline bool applyFan(Collector &collector) const {
    Edge start(m_triangle, m_index);
    Edge cursor = start;
    do {
      if (!collector(cursor))
        return false;
      cursor = cursor.prev().link();
    } while (cursor.m_triangle && cursor != start);
    if (!cursor.m_triangle) {
      cursor = start.link().next();
      while (cursor.m_triangle) {
        if (!collector(cursor))
          return false;
        cursor = cursor.link().next();
      }
    }
    return true;
  }
  bool operator!=(const Edge &other) const {
    return hkUlong(m_triangle) + unsigned(m_index) !=
           hkUlong(other.m_triangle) + unsigned(other.m_index);
  }
};
class hkgpMesh : public hkgpMeshBase {
public:
  struct FanEdgeCollector {
    hkInplaceArray<Edge, 16> m_edges;
    bool operator()(const Edge &edge) {
      m_edges.pushBack(edge);
      return true;
    }
  };
  void computeQEM(Edge e);
};

// src: PC_PDB_2019 0x1419566e0
void hkgpMesh::computeQEM(Edge e) {
  hkSimdFloat32 area, error;
  error.setZero();
  area.setZero();
  FanEdgeCollector fan;
  e.applyFan(fan);
  const auto& edges = fan.m_edges;
  for (int i = 0; i < edges.getSize(); ++i) {
    Edge edge = edges[i];
    const Triangle &tri = *edge.m_triangle;
    hkVector4f a, b, normal;
    a.setSub(tri.m_vertices[1]->m_position, tri.m_vertices[0]->m_position);
    b.setSub(tri.m_vertices[2]->m_position, tri.m_vertices[0]->m_position);
    normal.setCross(a, b);
    area.add(normal.length<3>());
    const hkUlong packed = tri.m_links[int(edge.m_index)];
    if (packed >> 2) {
      const hkVector4f pivot = edge.start()->m_position;
      const hkVector4f coords[2] = {edge.end()->m_position, edge.apex()->m_position};
      hkMatrix3f matrix;
      const Edge neighbor = edge.link();
      const hkVector4f oppositePosition = neighbor.apex()->m_position;
      matrix.getColumn(0).setSub(coords[0], pivot);
      matrix.getColumn(1).setSub(coords[1], pivot);
      matrix.getColumn(2).setSub(oppositePosition, pivot);
      const hkSimdFloat32 vol = hkMatrix3f(matrix).getDeterminant();
      error.addMul(vol, vol);
    }
  }
  e.start()->m_data.setComponent<0>(error / area);
}
}   // namespace f4m_1419566e0

// @f4 0x1419579b0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::allPairs<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,TrianglePairCollector   hkcdtreequeries.inl:457
namespace f4m_1419579c0 {
namespace hkcdDynamicTree
{
struct DynamicStoragePtr;

template <class Storage>
struct Tree
{
    struct Node;
    struct NodeContext;
    typedef Node* Slot;
};
}

struct TrianglePairCollector;

template <class Element>
class hkLocalArray : public hkArray<Element>
{
public:
    explicit hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<Element>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    Element* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
template <int Capacity, class Slot>
struct Dynamic : hkLocalArray<Slot>
{
    explicit Dynamic(int depth = 0)
        : hkLocalArray<Slot>(hkMath::max2(depth, Capacity))
    {
    }

    __forceinline ~Dynamic() {}
};
}

template <template <int, class> class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <class TreeA, class TreeB>
    struct SlotPair
    {
        typename TreeA::Slot m_first;
        typename TreeB::Slot m_second;
    };

    template <class Collector>
    struct AllPairsWrapper
    {
        Collector& m_collector;
    };

    template <class TreeA, class TreeB, class StackType, class Query>
    static void binary(bool selfQuery, const TreeA& first, const TreeB& second, StackType& stack, Query& query,
                       const typename TreeA::NodeContext* firstContext, const typename TreeB::NodeContext* secondContext);

    template <class TreeA, class TreeB, class Collector>
    static void allPairs(const TreeA& first, const TreeB& second, Collector& collector);
};

// src: PC_PDB_2019 0x1419579c0
template <template <int, class> class Stack, int Capacity, int Flags>
template <class TreeA, class TreeB, class Collector>
void hkcdTreeQueries<Stack, Capacity, Flags>::allPairs(const TreeA& first, const TreeB& second, Collector& collector)
{
    AllPairsWrapper<Collector> wrapper = {collector};
    Stack<Capacity, SlotPair<TreeA, TreeB> > stack;
    binary(false, first, second, stack, wrapper, 0, 0);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> Tree;

template void Queries::allPairs<Tree, Tree, TrianglePairCollector>(
    const Tree&, const Tree&, TrianglePairCollector&);
}   // namespace f4m_1419579c0

// @f4 0x141959620
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::closest<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,NearestFeaturePolicy>   hkcdtreequeries.inl:420
namespace f4m_141959630 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 DAT_143828570;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == static_cast<char*>(m_cur) &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), DAT_143828570);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), DAT_143828570);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

namespace hkcdDynamicTree { struct DynamicStoragePtr {}; template <class S> struct Tree { typedef uint64_t NodeHandle; }; }
struct NearestFeaturePolicy {};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromPointWrapper {
        QUERY* m_query;
        hkVector4f m_point;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromPointWrapper(const hkVector4f& point, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            m_point = point;
            m_bestDistanceSquared = initDistSq;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkVector4f& point,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x141959630
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    NearestFeaturePolicy >(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree,
    const hkVector4f& point,
    NearestFeaturePolicy& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromPointWrapper<NearestFeaturePolicy > masterQuery(point, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace f4m_141959630

// @f4 0x14195f8d0
// hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::EdgeDataBox,hkContainerHeapAllocat   hkgeometryprocessing.h:98
namespace f4m_14195f8e0 {
struct Elem32 {
    char pad[32];
};

struct BucketTable {
    hkArray<hkArray<Elem32>> m_buckets;
    int m_count;

    BucketTable(int numBuckets);
};

BucketTable::BucketTable(int numBuckets) : m_count(0) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace f4m_14195f8e0

// @f4 0x141962090
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:28
namespace f4m_1419620a0 {
// Havok geometry processing: triangulator destructor.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    uint32_t m_memSizeAndRefCount;  // src: Havok
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessing
{
    // src: Havok (class name)
    template <class T, int N, class Allocator>
    struct PoolAllocator {
        // src: PC_PDB_2019 (member of hkGeometryProcessing::PoolAllocator)
        ~PoolAllocator();

        uint64_t unk00;
        uint64_t unk08;
    };
}

namespace hkgpAbstractMeshDefinitions
{
    // src: Havok (class name)
    template <class T, class Base, class Allocator>
    struct List {
        // src: Havok (class name)
        struct Item : Base {
            T* m_prev;  // src: reasoned name
            T* m_next;  // src: reasoned name
        };

        ~List() { reset(); }

        // src: PC_PDB_2019 (member of hkgpAbstractMeshDefinitions::List)
        void reset();

        Allocator m_allocator;  // src: reasoned name
        T* m_used;              // src: reasoned name
    };
}

// src: Havok (class name)
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    virtual ~hkgpAbstractMesh() {}

    typename Vertex::List m_vertices;     // src: Havok
    typename Triangle::List m_triangles;  // src: Havok
};

// src: Havok (class name)
struct hkgpTriangulatorBase {
    // src: Havok (class name)
    struct VertexBase {
        uint64_t unk00;
    };

    // src: Havok (class name)
    struct TriangleBase {
        uint64_t unk00;
    };

    // src: Havok (class name)
    template <class Allocator>
    struct DefaultEdgeData {
        uint32_t unk00;
    };

    // src: Havok (class name)
    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy {
        // src: PC_PDB_2019 (member of hkgpTriangulatorBase::SparseEdgeDataPolicy)
        ~SparseEdgeDataPolicy();

        uint64_t unk00;
    };
};

// src: reasoned name (16-byte entry of the triangulator's work array)
struct hkgpTriangulatorEntry {
    uint64_t unk00;
    uint64_t unk08;
};

// src: Havok (class name)
template <class Allocator, class VertexBase, class TriangleBase, class EdgeData, class EdgeDataPolicy, int A, int B, int C, int D>
class hkgpTriangulatorType : public hkReferencedObject {
public:
    struct Vertex;
    struct Triangle;

    // src: Havok (class name)
    struct Edge {
        Triangle* m_triangle;  // src: reasoned name
        uint32_t m_index;      // src: reasoned name
    };

    typedef hkgpAbstractMeshDefinitions::List<Vertex, VertexBase, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator> > VertexItemList;  // src: reasoned name
    typedef typename VertexItemList::Item ItemBase;  // src: reasoned name

    // src: Havok (class name)
    struct Vertex : ItemBase {
        typedef hkgpAbstractMeshDefinitions::List<Vertex, ItemBase, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator> > List;  // src: reasoned name
    };

    // src: Havok (class name)
    struct Triangle : TriangleBase {
        typedef hkgpAbstractMeshDefinitions::List<Triangle, ItemBase, hkGeometryProcessing::PoolAllocator<Triangle, 32, Allocator> > List;  // src: reasoned name
    };

    virtual ~hkgpTriangulatorType();

    // src: PC_PDB_2019 (member of hkgpTriangulatorType)
    void reset(bool full);

    hkgpAbstractMesh<Edge, Vertex, Triangle, Allocator> m_mesh;  // src: Havok
    hkArray<hkgpTriangulatorEntry, Allocator> unk50;
    struct
    {
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0a0;
        uint64_t unk0a8;
        uint64_t unk0b0;
        uint64_t unk0b8;
        uint64_t unk0c0;
        uint64_t unk0c8;
        uint64_t unk0d0;
        uint64_t unk0d8;
        uint64_t unk0e0;
        uint64_t unk0e8;
        uint64_t unk0f0;
        uint64_t unk0f8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint64_t unk130;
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
        uint64_t unk238;
        uint64_t unk240;
        uint64_t unk248;
        uint64_t unk250;
        uint64_t unk258;
        uint64_t unk260;
        uint64_t unk268;
        uint64_t unk270;
        uint64_t unk278;
        uint64_t unk280;
        uint64_t unk288;
        uint64_t unk290;
        uint64_t unk298;
        uint64_t unk2a0;
        uint64_t unk2a8;
        uint64_t unk2b0;
        uint64_t unk2b8;
        uint64_t unk2c0;
        uint64_t unk2c8;
        uint64_t unk2d0;
        uint64_t unk2d8;
        uint64_t unk2e0;
        uint64_t unk2e8;
        uint64_t unk2f0;
        uint64_t unk2f8;
        uint64_t unk300;
        uint64_t unk308;
        uint64_t unk310;
        uint64_t unk318;
        uint64_t unk320;
        uint64_t unk328;
        uint64_t unk330;
        uint64_t unk338;
        uint64_t unk340;
        uint64_t unk348;
        uint64_t unk350;
        uint64_t unk358;
        uint64_t unk360;
        uint64_t unk368;
        uint64_t unk370;
        uint64_t unk378;
        uint64_t unk380;
        uint64_t unk388;
        uint64_t unk390;
        uint64_t unk398;
        uint64_t unk3a0;
        uint64_t unk3a8;
        uint64_t unk3b0;
        uint64_t unk3b8;
        uint64_t unk3c0;
        uint64_t unk3c8;
        uint64_t unk3d0;
        uint64_t unk3d8;
        uint64_t unk3e0;
        uint64_t unk3e8;
        uint64_t unk3f0;
        uint64_t unk3f8;
        uint64_t unk400;
        uint64_t unk408;
        uint64_t unk410;
        uint64_t unk418;
        uint64_t unk420;
        uint64_t unk428;
        uint64_t unk430;
        uint64_t unk438;
        uint64_t unk440;
        uint64_t unk448;
        uint64_t unk450;
        uint64_t unk458;
    } unk60;
    EdgeDataPolicy m_edgeDataPolicy;  // src: reasoned name
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    hkgpDefaultTriangulator;

// src: PC_PDB_2019 0x1419620a0
template <>
hkgpDefaultTriangulator::~hkgpTriangulatorType()
{
    reset(true);
}
}   // namespace f4m_1419620a0

// @f4 0x141962140
// hkgpMeshInternals::ConcaveEdgeJob::~ConcaveEdgeJob
namespace f4m_141962150 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
class hkgpMesh;
namespace hkgpMeshInternals {
struct Segment {
    hkVector4f m_data[9];
};
struct ConcaveEdgeJob {
    ~ConcaveEdgeJob();
    const hkgpMesh* m_mesh;                                         // 00
    hkArray<Segment, hkContainerHeapAllocator> m_segments;          // 08
    hkArray<hkVector4f, hkContainerHeapAllocator> m_edges;          // 18
};
}

// src: PC_PDB_2019 0x141962150
hkgpMeshInternals::ConcaveEdgeJob::~ConcaveEdgeJob() {
}
}   // namespace f4m_141962150

// @f4 0x1419621d0
// hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::EdgeDataState::~EdgeDataState
namespace f4m_1419621e0 {
// src: PC_PDB_2019 0x1419621e0

class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((void (*)(hkMemoryAllocator*, void*, int))(*(void***)&hkContainerHeapAllocator_s_alloc)[4])(
                &hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkgpTriangulatorBase {
public:
    template <typename Allocator = hkContainerHeapAllocator>
    struct DefaultEdgeData {
        hkArray<uint64_t, Allocator> m_data;
        char pad[16];
    };

    template <typename TEDGE>
    struct EdgeDataPolicy {
        struct EdgeDataValue {
            uint64_t m_valid;
            TEDGE m_value;
        };

        struct EdgeDataState {
            EdgeDataValue m_values[2];
            ~EdgeDataState();
        };
    };
};

// src: PC_PDB_2019 0x1419621e0
hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::EdgeDataState::~EdgeDataState() {
}
}   // namespace f4m_1419621e0

// @f4 0x1419638d0
// hkgpAbstractMesh<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_1419638e0 {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* p, size_t nbytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

struct hkContainerHeapAllocator {};

struct hkgpMeshBase
{
    struct Edge;
    struct Vertex;
    struct Triangle;
    struct BaseVertex;
};

namespace hkGeometryProcessing
{
    template <class T, int N, class A>
    struct PoolAllocator
    {
        ~PoolAllocator();
        char m_data[16];
    };
}

namespace hkgpAbstractMeshDefinitions
{
    template <class T, class Base, class Alloc>
    struct List : public Alloc
    {
        struct Item {};
        ~List() { reset(); }
        void reset();
        void* m_first;
    };
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexPool;
typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> TrianglePool;
typedef hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex, hkgpMeshBase::BaseVertex, VertexPool> VertexBaseList;

template <class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    virtual ~hkgpAbstractMesh() {}
    void* hkgpAbstractMesh_scalar_deleting_destructor(uint32_t flags);

    hkgpAbstractMeshDefinitions::List<V, typename VertexBaseList::Item, VertexPool> m_vertices;   // 0x10
    hkgpAbstractMeshDefinitions::List<T, typename VertexBaseList::Item, TrianglePool> m_triangles; // 0x28
};

template <class E, class V, class T, class A>
void* hkgpAbstractMesh<E, V, T, A>::hkgpAbstractMesh_scalar_deleting_destructor(uint32_t flags)
{
    this->hkgpAbstractMesh::~hkgpAbstractMesh();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}

template class hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>;
}   // namespace f4m_1419638e0

// @f4 0x1419668e0
// hkgpAbstractMesh<hkgpMeshBase::Edge,hkgpMeshBase::Vertex,hkgpMeshBase::Triangle,hkContainerHeapAllocator>::checkTopology   hkgpabstractmesh.inl:148
namespace f4m_1419668f0 {
struct hkgpAbstractMeshDefinitions
{
    enum Error
    {
        TOPOLOGY_OK,
        UNUSED_VERTEX,
        VERTEX_NOT_IN_MESH,
        TRIANGLE_NOT_IN_MESH,
        DUPLICATE_TRIANGLE,
        EDGE_VERTEX_MISMATCH,
        SELF_LINKED_TRIANGLE,
        DEGENERATE_EDGE
    };

    template <typename T>
    struct List
    {
        struct Pool;
        Pool* m_pool;
        T* m_first;
        int m_size;

        bool contains(const T* item) const
        {
            for (const T* current = m_first; current; current = current->m_next) {
                if (current == item) {
                    return true;
                }
            }
            return false;
        }
    };
};

struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Edge(const Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        explicit Edge(hkUlong packed)
        {
            m_index = static_cast<int>(packed) & 3;
            m_triangle = reinterpret_cast<const Triangle*>(packed & ~hkUlong(3));
        }

        Edge link() const { return Edge(m_triangle->m_links[m_index]); }

        const Vertex* start() const { return m_triangle->m_vertices[m_index]; }
        // Each two-bit field selects a triangle corner for the given edge.
        const Vertex* end() const
        {
            const hkUlong shift = static_cast<unsigned>(m_index) << 1;
            return m_triangle->m_vertices[(hkLong(0x09) >> shift) & 3];
        }

        const Vertex* apex() const
        {
            const hkUlong shift = static_cast<unsigned>(m_index) << 1;
            return m_triangle->m_vertices[(hkLong(0x12) >> shift) & 3];
        }

        const Triangle* m_triangle;
        int m_index;
    };
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
};

template <typename E, typename V, typename T, typename Allocator>
class hkgpAbstractMesh : public hkReferencedObject, public hkgpAbstractMeshDefinitions
{
public:
    Error checkTopology(bool checkUnusedVertices) const;

private:
    List<V> m_vertices;
    List<T> m_triangles;
};

// src: PC_PDB_2019 0x1419668f0
template <>
hkgpAbstractMeshDefinitions::Error
hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::checkTopology(
    bool checkUnusedVertices) const
{
    typedef hkgpMeshBase::Edge E;
    typedef hkgpMeshBase::Vertex V;
    typedef hkgpMeshBase::Triangle T;
    const T* triangle = m_triangles.m_first;
    hkPointerMap<const V*, const V*, hkContainerHeapAllocator> vertices;
    hkPointerMap<const T*, const T*, hkContainerHeapAllocator> triangles;
    for (; triangle; triangle = triangle->m_next) {
        for (int i = 0; i < 3; ++i) {
            const E edge(triangle, i);
            const E linked = edge.link();
            if (!vertices.hasKey(edge.start())) {
                const V* vertex = edge.start();
                const V* current = m_vertices.m_first;
                while (current && vertex != current) {
                    current = current->m_next;
                }
                if (!current) {
                    return VERTEX_NOT_IN_MESH;
                }
                vertices.insert(vertex, vertex);
            }
            if (edge.start() == edge.end()) {
                return DEGENERATE_EDGE;
            }
            if (linked.m_triangle) {
                if (triangle == linked.m_triangle) {
                    return SELF_LINKED_TRIANGLE;
                }
                if (!triangles.hasKey(linked.m_triangle)) {
                    if (!m_triangles.contains(linked.m_triangle)) {
                        return TRIANGLE_NOT_IN_MESH;
                    }
                    triangles.insert(linked.m_triangle, linked.m_triangle);
                }
                if (edge.start() != linked.end() || linked.start() != edge.end()) {
                    return EDGE_VERTEX_MISMATCH;
                }
                if (edge.apex() == linked.apex()) {
                    return DUPLICATE_TRIANGLE;
                }
            }
        }
    }
    if (checkUnusedVertices && vertices.getSize() != m_vertices.m_size) {
        return UNUSED_VERTEX;
    }
    return TOPOLOGY_OK;
}
}   // namespace f4m_1419668f0

// @f4 0x141968590
// hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::createEdgeDataHashTable   hkgptriangulator.inl:2345
namespace f4m_1419685a0 {
struct Elem32 {
    char pad[0x20];
};

struct BucketTable {
    hkArray<hkArray<Elem32> > m_buckets;
    int m_count;

    static void* operator new(hk_size_t sz) {
        return hkContainerHeapAllocator().get(0).blockAlloc((int)sz);
    }

    __forceinline BucketTable(int n) : m_count(0) {
        m_buckets.clear();
        m_count = 0;
        m_buckets.setSize(n);
        for (int i = 0; i < n; ++i) {
            m_buckets[i].clear();
        }
    }
};

struct Holder {
    BucketTable* m_table;
    void hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable();
};

void Holder::hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable() {
    m_table = new BucketTable(0x407);
}
}   // namespace f4m_1419685a0

// @f4 0x141970e10
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:1125
namespace f4m_141970e20 {
// src: Havok 2013.2, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:1124-1296 (insertVertex),
//      hkgpTriangulator.inl:32-72, 410-473, 886-940, 962-971;
//      Topology/hkgpTopology.h:28-216; Topology/hkgpTopology.inl:5-85; AbstractMesh/hkgpAbstractMesh.h:27-113.
//      hkgpTriangulator.h is absent from the SDK drops; missing type layouts cited from PC_PDB_2019.
//      Nested Vertex is named hkgpTriangulatorType_Vertex to avoid colliding with hkPlanarPrelude.h's struct Vertex;
//      same-unit header template locateExistingVertex uses f4check's FUN_<addr> helper convention.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: Havok 2013.2, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:18-216
class hkgpTopology
{
public:
    typedef unsigned __int64 Uid;
    __forceinline static hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    __forceinline static void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }
    __forceinline static Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    __forceinline static void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename hkgpTriangulatorType_Vertex, typename TRIANGLE, typename VERTEX_MEMBER>
    struct Edge
    {
    protected:
        __forceinline static unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        __forceinline static unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
    public:
        __forceinline static const EDGE& null() { static const EDGE e(0, 0); return e; }
        __forceinline Edge() {}
        __forceinline Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }
        __forceinline EDGE link() const { return EDGE(m_triangle->link(m_index)); }
        __forceinline void setNext(const EDGE& edge) { m_triangle = edge.m_triangle; m_index = ip1mod3(edge.m_index); }
        __forceinline void setPrev(const EDGE& edge) { m_triangle = edge.m_triangle; m_index = ip2mod3(edge.m_index); }
        __forceinline void nextInPlace() { m_index = ip1mod3(m_index); }
        __forceinline EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }
        __forceinline EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }
        __forceinline VERTEX_MEMBER& apex() const { return m_triangle->vertex(ip2mod3(m_index)); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline int index() const { return (int)m_index; }
        __forceinline TRIANGLE* triangle() const { return m_triangle; }
        __forceinline bool isMaster() const { return (hkgpTriangulatorType_Vertex::isOrdered(start(), end()) || isNaked()); }
        __forceinline EDGE master() const { if (isMaster()) return EDGE(m_triangle, m_index); else return link(); }
        __forceinline void bind(const Edge& edge) const
        {
            m_triangle->link(m_index) = edge.uid();
            if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
        }
        __forceinline EDGE flip() const   // HKGP_FORCE_INLINE: hkgpTopology.inl:74 (= HK_FORCE_INLINE, hkGeometryProcessing.h:25-31)
        {
            const Edge lk = link();
            const Edge ep = prev();
            const Edge lp = lk.prev();
            start() = lp.start();
            lk.start() = ep.start();
            lk.bind(ep.link());
            bind(lp.link());
            ep.bind(lp);
            return prev();
        }
        __forceinline void linkInPlace() { unpackUid(m_triangle->link(m_index), m_triangle, m_index); }
        __forceinline void setNextCw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link(edge.m_index), m_triangle, linkIndex);
            m_index = ip2mod3(linkIndex);
        }
        __forceinline void setNextCcw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link(edge.m_index), m_triangle, linkIndex);
            m_index = ip1mod3(linkIndex);
        }
        __forceinline VERTEX_MEMBER& start() const { return m_triangle->vertex(m_index); }
        __forceinline VERTEX_MEMBER& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        __forceinline bool isValid() const { return triangle() != 0; }
        __forceinline bool isNaked() const { return !link().isValid(); }
        __forceinline EDGE nextCw() const { return link().prev(); }
        __forceinline EDGE nextCcw() const { return link().next(); }
        __forceinline EDGE prevCw() const { return prev().link(); }
        __forceinline EDGE prevCcw() const { return next().link(); }
        __forceinline bool isBound() const { return !isNaked(); }
    protected:
        TRIANGLE* m_triangle;
        hkUint32 m_index;
    };
};

// src: PC_PDB_2019 (hkgpTriangulatorBase, DefaultEdgeData, EdgeDataPolicy, SparseEdgeDataPolicy; hkgpTriangulator.h absent from SDK)
class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct TriangleBase { };
    struct VertexBase { };
    template<class T0> struct DefaultEdgeData
    {
        hkInplaceArray<unsigned __int64,2,T0> m_tags;
    };
    template<class T0> struct EdgeDataPolicy
    {
        struct EdgeDataValue
        {
            EdgeDataValue() : m_hasData(false) {}
            bool m_hasData;
            T0 m_data;
        };
        struct EdgeDataState
        {
            EdgeDataValue m_values[2];
        };
        template <typename TRIANGULATOR, typename EDGE> void backupBothEdgeData(TRIANGULATOR& triangulator, EDGE edge, EdgeDataState& state);
        template <typename TRIANGULATOR, typename EDGE> void restoreBothEdgeData(TRIANGULATOR& triangulator, EDGE edge, const EdgeDataState& state);
    };
    template<class T0, class T1> struct SparseEdgeDataPolicy : public EdgeDataPolicy<T0>
    {
        struct TriangleExtras { };
        template <typename E, typename T> __forceinline void propagateDataOnSplitTriangle(const E&, T*, T*) {}
        template <typename E, typename T> __forceinline void propagateDataOnSplitBoundEdge(const E&, const E&, T*, T*) {}
        template <typename E, typename T> __forceinline void propagateDataOnSplitNakedEdge(const E&, T*) {}
        void* m_edgeData;
        void* m_edgeDataAllocator;
    };
};

template<class T0, class T1, class T2, class T3, class T4, int V5, int V6, int V7, int V8> class hkgpTriangulatorType;

// src: PC_PDB_2019 (hkgpTriangulatorType layout, 3328 B)
template<> class hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0> : public hkgpTriangulatorBase
{
public:
    typedef hkInt32 tExtInt;
    enum { cfgOrientation = -1, cfgRoots = 4, cfgBits = 15, cfgRootShift = cfgBits - cfgRoots, cfgBoundary = (1 << cfgBits) - 1 };
    struct Edge;
    struct Triangle;
    struct hkgpTriangulatorType_Vertex;
    enum Status { STATUS_OK = 0, STATUS_OUT_OF_MEMORY = 1 };
    struct VertItem : public hkgpTriangulatorBase::VertexBase
    {
        hkgpTriangulatorType_Vertex* m_next;
        hkgpTriangulatorType_Vertex* m_prev;
        VertItem() : hkgpTriangulatorBase::VertexBase() {}
        __forceinline hkgpTriangulatorType_Vertex* next() const { return m_next; }
        __forceinline hkgpTriangulatorType_Vertex* prev() const { return m_prev; }
    };
    struct hkgpTriangulatorType_Vertex : public VertItem
    {
        int m_x;
        int m_y;
        unsigned __int64 m_constraint : 1;
        unsigned __int64 m_marker : 1;
        unsigned __int64 m_data : 62;
        int compare(const hkgpTriangulatorType_Vertex& o) const
        {
            if (m_x < o.m_x) return -1;
            if (m_x > o.m_x) return 1;
            if (m_y < o.m_y) return -1;
            if (m_y > o.m_y) return 1;
            return 0;
        }
        static bool isOrdered(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return true;
            if (c > 0) return false;
            return true;
        }
    };
    struct TriItem : public hkgpTriangulatorBase::TriangleBase
    {
        Triangle* m_next;
        Triangle* m_prev;
        TriItem() : hkgpTriangulatorBase::TriangleBase() {}
        __forceinline Triangle* next() const { return m_next; }
        __forceinline Triangle* prev() const { return m_prev; }
    };
    struct TriBase : public TriItem
    {
        hkgpTriangulatorType_Vertex* m_vertices[3];
        hkgpTopology::Uid m_links[3];
        void setVertices(hkgpTriangulatorType_Vertex* const& a, hkgpTriangulatorType_Vertex* const& b, hkgpTriangulatorType_Vertex* const& c) { m_vertices[0] = a; m_vertices[1] = b; m_vertices[2] = c; }   // hkgpAbstractMesh.h:99
        hkgpTriangulatorType_Vertex*& vertex(int i) { return m_vertices[i]; }
        hkgpTopology::Uid& link(int i) { return m_links[i]; }
    };
    struct Triangle : public TriBase, public hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::TriangleExtras
    {
        unsigned short m_constraints : 3;   // 0x42: MSVC gives the empty TriangleExtras base one byte at 0x40 because TriBase starts with the empty TriangleBase (PDB layout)
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };
    struct Edge : public hkgpTopology::Edge<Edge, hkgpTriangulatorType_Vertex, Triangle, hkgpTriangulatorType_Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, hkgpTriangulatorType_Vertex, Triangle, hkgpTriangulatorType_Vertex*> tBase;
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        __forceinline Edge(const hkgpTopology::Uid& id) : tBase(id) {}
        __forceinline static const Edge& null();   // HKGP_FORCE_INLINE: hkgpTopology.h:79 (function-local static, defined below against the game's data)
        __forceinline void turnCcwInPlace() { tBase::linkInPlace(); tBase::nextInPlace(); }
        __forceinline hkBool32 isConstrained() const { const Edge e(tBase::master()); return e.triangle()->m_constraints & (1 << e.index()); }
        __forceinline hkBool32 getAndClearConstraint() const   // HKGP_FORCE_INLINE: hkgpTriangulator.inl:32
        {
            const Edge e(tBase::master());
            const hkUint32 m(1 << e.index());
            const hkUint32 v(e.triangle()->m_constraints & m);
            e.triangle()->m_constraints &= ~v;
            return v;
        }
        __forceinline hkBool32 canFlip() const   // HKGP_FORCE_INLINE: hkgpTriangulator.inl:44
        {
            if (!tBase::isNaked() && !isConstrained())
            {
                const Edge lk = tBase::link();
                const Edge ep = tBase::prev();
                const Edge lp = lk.prev();
                return (orientation(ep.start(), tBase::start(), lp.start()) > 0) &&
                       (orientation(lp.start(), lk.start(), ep.start()) > 0);
            }
            return false;
        }
        __forceinline Edge flip() const   // HKGP_FORCE_INLINE: hkgpTriangulator.inl:58
        {
            const hkBool32 c0 = tBase::prev().getAndClearConstraint();
            const hkBool32 c1 = tBase::link().prev().getAndClearConstraint();
            Edge edge = tBase::flip();
            if (c0) edge.link().next().setConstrained();
            if (c1) edge.next().setConstrained();
            return edge;
        }
        __forceinline void setConstrained() const { const Edge e(tBase::master()); e.triangle()->m_constraints |= (1 << e.index()); }
    };
    struct Location
    {
        enum eType { IN_TRIANGLE, ON_EDGE, ON_VERTEX, NOT_FOUND, CYCLE };
        Location() {}
        Location(eType t, const Edge& e) : m_type(t), m_edge(e) {}
        hkEnum<eType,int> m_type;
        Edge m_edge;
    };
    struct Insertion
    {
        enum eType { SUCCESS = 0, ALREADY_PRESENT = 1, ON_CONSTRAINED_EDGE = 2, OUT_OF_MEMORY = 10, FAILED = 11 };   // values from the game's stores
        Insertion() {}
        Insertion(eType t, const Edge& e) : m_type(t), m_edge(e) {}
        hkEnum<eType,int> m_type;
        Edge m_edge;
    };
    typedef hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::EdgeDataState EdgeDataState;
    struct TriList
    {
        void* m_allocator;
        Triangle* m_used;
        int m_numUsed;
        int m_uid;
        Triangle* getFirst() const { return m_used; }
        int getSize() const { return m_numUsed; }
    };
    struct VertList
    {
        void* m_allocator;
        void* m_used;
        int m_numUsed;
        int m_uid;
    };
    struct MeshStub
    {
        hkReferencedObject m_base;
        VertList m_vertices;
        TriList m_triangles;
    };

    __forceinline static tExtInt orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy)
    {
        tExtInt bbx = bx - ax;
        tExtInt bby = by - ay;
        tExtInt ccx = cx - ax;
        tExtInt ccy = cy - ay;
        return (tExtInt(cfgOrientation) * (bby * ccx - bbx * ccy));
    }
    __forceinline static tExtInt orientation(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b, hkInt32 x, hkInt32 y)
    {
        return orientation(a->m_x, a->m_y, b->m_x, b->m_y, x, y);
    }
    __forceinline static tExtInt orientation(const Edge& e, hkInt32 x, hkInt32 y)
    {
        return orientation(e.start(), e.end(), x, y);
    }
    __forceinline static tExtInt orientation(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b, const hkgpTriangulatorType_Vertex* c)
    {
        return orientation(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y);
    }
    __forceinline static int rootIndex(int x, int y)
    {
        x >>= cfgRootShift;
        y >>= cfgRootShift;
        return ((y << cfgRoots) + x);
    }
    __forceinline Triangle* getRoot(int x, int y) const
    {
        Triangle* root = m_roots[rootIndex(x, y)];
        if (!root) root = m_mesh.m_triangles.getFirst();
        return root;
    }

    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:410
    __forceinline static void copyDataset(const Triangle* from, Triangle* to)
    {
        to->m_marker = from->m_marker;
        to->m_region = from->m_region;
        to->m_sets = from->m_sets;
    }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:419
    __forceinline void setRoot(Triangle* t)
    {
        const hkgpTriangulatorType_Vertex* const* v = &t->vertex(0);
        const hkInt32 cx = (v[0]->m_x * 2 + v[1]->m_x + v[2]->m_x) >> 2;
        const hkInt32 cy = (v[0]->m_y * 2 + v[1]->m_y + v[2]->m_y) >> 2;
        m_roots[rootIndex(cx, cy)] = t;
        t->m_root = 1;
    }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:430
    __forceinline hkgpTriangulatorType_Vertex* newVertex(hkInt32 x, hkInt32 y, hkBool32 constraint);
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:452
    __forceinline Triangle* newTriangleNoRoot(hkgpTriangulatorType_Vertex* a, hkgpTriangulatorType_Vertex* b, hkgpTriangulatorType_Vertex* c);
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:468
    __forceinline Triangle* newTriangle(hkgpTriangulatorType_Vertex* a, hkgpTriangulatorType_Vertex* b, hkgpTriangulatorType_Vertex* c)
    {
        Triangle* t = newTriangleNoRoot(a, b, c);
        if (t) setRoot(t);
        return t;
    }

    void flushConform();
    __forceinline Location locateVertex(const Edge& rootArg, int x, int y) const;
    inline Edge hkgpTriangulatorType_locateExistingVertex(const Edge& rootArg, const hkgpTriangulatorType_Vertex* v) const;
    Insertion insertVertex(int x, int y, bool conform, const Location& location, bool edgeSplit);

    MeshStub m_mesh;
    hkInplaceArray<Edge,64,hkContainerHeapAllocator> m_stack;
    hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator> m_edgeDataPolicy;
    Triangle* m_roots[256];
    int m_margin;
    hkEnum<Status,unsigned char> m_status;
    hkMatrix4f m_localToWorld;
    hkMatrix4f m_worldToLocal;
};
typedef hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0> hkgpTri;
typedef char hkl_size[sizeof(hkgpTri) == 3328 ? 1 : -1];
typedef char hkl_off_stack[offsetof(hkgpTri, m_stack) == 80 ? 1 : -1];
typedef char hkl_off_roots[offsetof(hkgpTri, m_roots) == 1136 ? 1 : -1];
typedef char hkl_off_status[offsetof(hkgpTri, m_status) == 3188 ? 1 : -1];
typedef char hkl_size_loc[sizeof(hkgpTri::Location) == 24 ? 1 : -1];

typedef hkgpTri::hkgpTriangulatorType_Vertex hkgpTriVertex;
// Bound by address (their decorated names spell the nested Vertex type, which a private copy cannot define here):
extern "C" hkgpTriVertex* hkgpAbstractMeshDefinitions_List_allocate_2(hkgpTri::VertList* list);        // hkgpAbstractMeshDefinitions::List<Vertex,...>::allocate (hkgpAbstractMesh.h:51)
extern "C" hkgpTri::Triangle* hkgpAbstractMeshDefinitions_List_allocate_3(hkgpTri::TriList* list);    // hkgpAbstractMeshDefinitions::List<Triangle,...>::allocate (map name AcquireMeshTriangle)

extern unsigned int DAT_145b07e88;
extern hkgpTri::Edge DAT_145b07e78;

// Q14: hkgpTopology.h:79 `static const EDGE e(0, 0); return e;` bound to the game's DAT_145b07e88/DAT_145b07e78
//      (absent from f4decomp_symbols.json; hkgpTriangulatorType_Vertex also changes the local-static mangling).
//      Direct Edge::Edge(0, 0) ctor call reproduces MSVC 2012's exact local-static initialization (and matches
//      verbatim `static const EDGE e(0, 0);` byte-for-byte with 0 diff on all 5,058 B).
__forceinline const hkgpTri::Edge& hkgpTri::Edge::null()
{
    if (!(DAT_145b07e88 & 1))
    {
        DAT_145b07e88 |= 1;
        DAT_145b07e78.Edge::Edge(0, 0);
    }
    return DAT_145b07e78;
}

// hkgpTriangulator.inl:430-443
__forceinline hkgpTriVertex* hkgpTri::newVertex(hkInt32 x, hkInt32 y, hkBool32 constraint)
{
    hkgpTriVertex* v = hkgpAbstractMeshDefinitions_List_allocate_2(&m_mesh.m_vertices);
    if (v)
    {
        v->m_x = x;
        v->m_y = y;
        v->m_constraint = constraint;
        v->m_marker = 0;
        v->m_data = 0;
        v->m_data = ~v->m_data;
    }
    return v;
}

// hkgpTriangulator.inl:452-465
__forceinline hkgpTri::Triangle* hkgpTri::newTriangleNoRoot(hkgpTriVertex* a, hkgpTriVertex* b, hkgpTriVertex* c)
{
    Triangle* t = hkgpAbstractMeshDefinitions_List_allocate_3(&m_mesh.m_triangles);
    if (t)
    {
        t->setVertices(a, b, c);
        t->m_constraints = 0;
        t->m_root = 0;
        t->m_marker = 0;
        t->m_region = 0;
        t->m_sets = 0;
    }
    return t;
}

// src: Havok 2013.2, hkgpTriangulator.inl:886-940
__forceinline hkgpTri::Location hkgpTri::locateVertex(const Edge& rootArg, int x, int y) const
{
    Edge root = rootArg;
    bool useRootArg = true;
    for (Triangle* base = m_mesh.m_triangles.getFirst(); base; useRootArg = false)
    {
        tExtInt last = 0;
        if (!useRootArg) { root = Edge(base, 0); base = base->next(); }
        while ((last = orientation(root, x, y)) < 0) root.turnCcwInPlace();
        for (int n = m_mesh.m_triangles.getSize(); n > 0; --n)
        {
            Edge es[2]; es[0].setNext(root); es[1].setPrev(root);
            const tExtInt dir[] = { orientation(es[0], x, y), orientation(es[1], x, y) };
            const tExtInt moi = dir[0] < dir[1] ? 0 : 1;
            const tExtInt mov = dir[moi];
            const Edge& med = es[moi];
            if (mov < 0) { last = -mov; root = med.link(); }
            else
            {
                const hkUint32 type = (last == 0 ? 1 : 0) + (dir[0] == 0 ? 2 : 0) + (dir[1] == 0 ? 4 : 0);
                switch (type & 7)
                {
                case 0: return Location(Location::IN_TRIANGLE, root);
                case 1: return Location(Location::ON_EDGE, root);
                case 2: return Location(Location::ON_EDGE, es[0]);
                case 4: return Location(Location::ON_EDGE, es[1]);
                case 3: return Location(Location::ON_VERTEX, es[0]);
                case 6: return Location(Location::ON_VERTEX, es[1]);
                case 5: return Location(Location::ON_VERTEX, root);
                default: return Location(Location::NOT_FOUND, Edge::null());
                }
            }
        }
    }
    // Q14: HK_ERROR(0xB8C66B5F, ...) expanded with original hkgpTriangulator.inl:938 path so hkgpTriangulatorType_locateExistingVertex matches 0-byte.
    if (1) { char assertBuf[512]; hkErrStream ostr(assertBuf, sizeof(assertBuf)); ostr << "Cycle detected during point location"; if (hkError::messageError(0xB8C66B5F, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl", 938)) { __debugbreak(); } } else;
    return Location(Location::CYCLE, Edge::null());
}
// src: Havok 2013.2, hkgpTriangulator.inl:962-971 (locateExistingVertex, 0x1419728f0, header template, 5b)
inline hkgpTri::Edge hkgpTri::hkgpTriangulatorType_locateExistingVertex(const Edge& rootArg, const hkgpTriVertex* v) const
{
    Edge root = rootArg;
    if (root.start() != v) root = locateVertex(root, v->m_x, v->m_y).m_edge;
    return root;
}

// src: Havok 2013.2, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:1124-1296 (insertVertex).
hkgpTri::Insertion hkgpTri::insertVertex(int x, int y, bool conform, const Location& location, bool edgeSplit)
{
    Edge edge(location.m_edge);
    switch (location.m_type)
    {
    case Location::IN_TRIANGLE:
        {
            hkgpTriVertex* k = newVertex(x, y, true);
            if (!k) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

            const hkBool32 c1 = edge.next().getAndClearConstraint();
            const hkBool32 c2 = edge.prev().getAndClearConstraint();

            Triangle* t0 = newTriangleNoRoot(edge.end(), edge.apex(), k);
            Triangle* t1 = newTriangleNoRoot(edge.apex(), edge.start(), k);
            if (!t0 || !t1) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

            m_edgeDataPolicy.propagateDataOnSplitTriangle(edge, t0, t1);
            edge.apex() = k;
            copyDataset(edge.triangle(), t0);
            copyDataset(edge.triangle(), t1);
            Edge(t0, 0).bind(edge.prevCcw());
            Edge(t1, 0).bind(edge.prevCw());
            Edge(t0, 1).bind(Edge(t1, 2));
            Edge(t0, 2).bind(edge.next());
            Edge(t1, 1).bind(edge.prev());
            if (c1) Edge(t0, 0).setConstrained();
            if (c2) Edge(t1, 0).setConstrained();
            Edge e = Edge(t0, 2);
            const hkgpTriVertex* v = e.start();
            if (conform)
            {
                hkResult expandRes = m_stack.reserve(m_stack.getSize() + 3);
                if (expandRes == HK_FAILURE)
                {
                    m_status = STATUS_OUT_OF_MEMORY;
                    return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());
                }

                Edge* stackEnd = m_stack.expandByUnchecked(3);
                stackEnd[0] = Edge(t0, 0);
                stackEnd[1] = Edge(t1, 0);
                stackEnd[2] = edge;
                flushConform();
                e = hkgpTriangulatorType_locateExistingVertex(e, v);
            }
            setRoot(e.triangle());
            return (Insertion(Insertion::SUCCESS, e));
        }
        break;
    case Location::ON_EDGE:
        if (edgeSplit || !edge.isConstrained())
        {
            hkgpTriVertex* k = newVertex(x, y, true);
            if (!k) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

            const hkBool32 ce = edge.getAndClearConstraint();
            EdgeDataState eds; if (ce) m_edgeDataPolicy.backupBothEdgeData(*this, edge, eds);
            if (edge.isBound())
            {
                Edge link = edge.link();
                const hkBool32 c0 = edge.prev().getAndClearConstraint();
                const hkBool32 c1 = link.prev().getAndClearConstraint();

                Triangle* t0 = newTriangle(edge.apex(), edge.start(), k);
                Triangle* t1 = newTriangle(link.apex(), link.start(), k);
                if (!t0 || !t1) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

                m_edgeDataPolicy.propagateDataOnSplitBoundEdge(edge, link, t0, t1);
                copyDataset(edge.triangle(), t0);
                copyDataset(link.triangle(), t1);
                edge.start() = link.start() = k;
                Edge(t0, 0).bind(edge.prevCw());
                Edge(t1, 0).bind(link.prevCw());
                Edge(t0, 1).bind(link);
                Edge(t1, 1).bind(edge);
                Edge(t0, 2).bind(edge.prev());
                Edge(t1, 2).bind(link.prev());
                if (c0) Edge(t0, 0).setConstrained();
                if (c1) Edge(t1, 0).setConstrained();
                if (edgeSplit && ce)
                {
                    Edge(t0, 1).setConstrained();
                    Edge(t1, 1).setConstrained();
                    m_edgeDataPolicy.restoreBothEdgeData(*this, Edge(t0, 1), eds);
                    m_edgeDataPolicy.restoreBothEdgeData(*this, Edge(t1, 1).link(), eds);
                }
                if (conform)
                {
                    hkResult expandRes = m_stack.reserve(m_stack.getSize() + 4);
                    if (expandRes == HK_FAILURE)
                    {
                        m_status = STATUS_OUT_OF_MEMORY;
                        return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());
                    }

                    Edge* stackEnd = m_stack.expandByUnchecked(4);
                    stackEnd[0].setNext(edge);
                    stackEnd[1].setNext(link);
                    stackEnd[2] = Edge(t0, 0);
                    stackEnd[3] = Edge(t1, 0);
                }
            }
            else
            {
                const hkBool32 c0 = edge.prev().getAndClearConstraint();
                Triangle* t0 = newTriangle(edge.apex(), edge.start(), k);
                if (!t0) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

                m_edgeDataPolicy.propagateDataOnSplitNakedEdge(edge, t0);
                copyDataset(edge.triangle(), t0);
                edge.start() = k;
                Edge(t0, 0).bind(edge.prevCw());
                Edge(t0, 1).bind(Edge::null());
                Edge(t0, 2).bind(edge.prev());
                if (c0) Edge(t0, 0).setConstrained();
                if (edgeSplit && ce)
                {
                    Edge(t0, 1).setConstrained();
                    Edge(t0, 2).link().next().setConstrained();
                    m_edgeDataPolicy.restoreBothEdgeData(*this, Edge(t0, 1), eds);
                    m_edgeDataPolicy.restoreBothEdgeData(*this, Edge(t0, 2).link(), eds);
                }
                if (conform)
                {
                    hkResult expandRes = m_stack.reserve(m_stack.getSize() + 2);
                    if (expandRes == HK_FAILURE)
                    {
                        m_status = STATUS_OUT_OF_MEMORY;
                        return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());
                    }

                    Edge* stackEnd = m_stack.expandByUnchecked(2);
                    stackEnd[0].setNext(edge);
                    stackEnd[1] = Edge(t0, 0);
                }
            }
            if (conform)
            {
                const hkgpTriVertex* v = edge.start();
                flushConform();
                edge = hkgpTriangulatorType_locateExistingVertex(edge, v);
            }
            return (Insertion(Insertion::SUCCESS, edge));
        }
        else
        {
            return (Insertion(Insertion::ON_CONSTRAINED_EDGE, edge));
        }
        break;
    case Location::ON_VERTEX:
        if (!edge.start()->m_constraint)
        {
            edge.start()->m_constraint = true;
            return (Insertion(Insertion::SUCCESS, edge));
        }
        else
        {
            return (Insertion(Insertion::ALREADY_PRESENT, edge));
        }
        break;
    default:
        break;
    }
    return (Insertion(Insertion::FAILED, Edge::null()));
}
}   // namespace f4m_141970e20

// @f4 0x1419728e0
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:963
namespace f4m_1419728f0 {
struct TriangulatorVertexLayout
{
    void* m_next;
    void* m_prev;
    int m_x;
    int m_y;
    unsigned __int64 m_bits;
};

extern const char DAT_142de1290[];
extern const char DAT_142de1310[];
extern unsigned __int64 DAT_145b07e78;
extern unsigned DAT_145b07e80;
extern volatile unsigned DAT_145b07e88;

class hkgpTopology
{
public:
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

        static unsigned ip1mod3(unsigned i)
        {
            return (0x09 >> (i << 1)) & 3;
        }
        static unsigned ip2mod3(unsigned i)
        {
            return (0x12 >> (i << 1)) & 3;
        }
        static const EDGE& null()
        {
            unsigned guard = DAT_145b07e88;
            if ((guard & 1) == 0)
            {
                guard |= 1;
                new ((void*)&DAT_145b07e78) EDGE(0, 0);
                DAT_145b07e88 = guard;
            }
            return *(const EDGE*)&DAT_145b07e78;
        }

        Edge()
        {
        }
        Edge(tTriangle* triangle, unsigned index) : m_triangle(triangle), m_index(index)
        {
        }
        Edge(const hkUlong& id)
        {
            hkUlong uid = id;
            m_index = static_cast<unsigned>(uid & 3);
            uid &= ~3;
            m_triangle = *reinterpret_cast<tTriangle**>(&uid);
        }

        EDGE next() const
        {
            return EDGE(m_triangle, ip1mod3(m_index));
        }
        void setNext(const EDGE& edge)
        {
            m_triangle = edge.m_triangle;
            m_index = ip1mod3(edge.m_index);
        }
        EDGE prev() const
        {
            return EDGE(m_triangle, ip2mod3(m_index));
        }
        void setPrev(const EDGE& edge)
        {
            m_triangle = edge.m_triangle;
            m_index = ip2mod3(edge.m_index);
        }
        void nextInPlace()
        {
            m_index = ip1mod3(m_index);
        }
        void linkInPlace()
        {
            hkUlong uid = m_triangle->link(m_index);
            m_index = static_cast<unsigned>(uid & 3);
            uid &= ~3;
            m_triangle = *reinterpret_cast<tTriangle**>(&uid);
        }
        EDGE link() const
        {
            return EDGE(m_triangle->link(m_index));
        }
        EDGE turnCcw() const
        {
            return link().next();
        }
        void turnCcwInPlace()
        {
            linkInPlace();
            nextInPlace();
        }
        tTriangle* triangle() const
        {
            return m_triangle;
        }
        unsigned index() const
        {
            return m_index;
        }
        tMVertex& start() const
        {
            return m_triangle->vertex(m_index);
        }
        tMVertex& end() const
        {
            return m_triangle->vertex(ip1mod3(m_index));
        }

    protected:
        tTriangle* m_triangle;
        unsigned m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, int PoolSize, typename Allocator>
    struct PoolAllocator
    {
        struct Pool;
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename Allocator>
    struct List
    {
        struct Item
        {
            T* m_next;
            T* m_prev;
            T* next() const
            {
                return m_next;
            }
        };
        Allocator m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;
        T* getFirst() const
        {
            return m_used;
        }
        int getSize() const
        {
            return m_numUsed;
        }
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename Allocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    hkgpAbstractMeshDefinitions::List<VERTEX, hkGeometryProcessing::PoolAllocator<VERTEX, 32, Allocator> > m_vertices;
    hkgpAbstractMeshDefinitions::List<TRIANGLE, hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, Allocator> > m_triangles;
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase;
    struct TriangleBase;
    template <typename Allocator>
    struct DefaultEdgeData
    {
        int m_tags[4];
    };
    template <typename EdgeData, typename Allocator>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras;
    };
};

template <typename ALLOCATOR, typename VERTEX_BASE, typename TRIANGLE_BASE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int MARKER, int FRACTIONAL_BITS, int INTEGER_BITS, int OPTIONS>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    struct Vertex;

    struct Triangle : hkgpAbstractMeshDefinitions::List<Triangle, hkGeometryProcessing::PoolAllocator<Triangle, 32, ALLOCATOR> >::Item
    {
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        Vertex*& vertex(int i)
        {
            return m_vertices[i];
        }
        const Vertex*& vertex(int i) const
        {
            return m_vertices[i];
        }
        hkUlong& link(int i)
        {
            return m_links[i];
        }
        hkUlong link(int i) const
        {
            return m_links[i];
        }
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge()
        {
        }
        Edge(Triangle* triangle, unsigned index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(triangle, index)
        {
        }
        Edge(const hkUlong& id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id)
        {
        }
    };

    struct Location
    {
        enum eType
        {
            IN_TRIANGLE,
            ON_EDGE,
            ON_VERTEX,
            NOT_FOUND,
            CYCLE
        };
        int m_type;
        Edge m_edge;
        Location(eType type, const Edge& edge) : m_type(type), m_edge(edge)
        {
        }
    };

    typedef int tExtInt;

    static tExtInt __forceinline orientation(int ax, int ay, int bx, int by, int cx, int cy)
    {
        tExtInt bbx = bx - ax;
        tExtInt bby = by - ay;
        tExtInt ccx = cx - ax;
        tExtInt ccy = cy - ay;
        return bbx * ccy - bby * ccx;
    }
    static tExtInt __forceinline orientation(const Vertex* a, const Vertex* b, int x, int y)
    {
        return orientation(reinterpret_cast<const TriangulatorVertexLayout*>(a)->m_x, reinterpret_cast<const TriangulatorVertexLayout*>(a)->m_y,
                           reinterpret_cast<const TriangulatorVertexLayout*>(b)->m_x, reinterpret_cast<const TriangulatorVertexLayout*>(b)->m_y, x, y);
    }
    static tExtInt __forceinline orientation(const Edge& e, int x, int y)
    {
        return orientation(e.start(), e.end(), x, y);
    }

    __forceinline Location locateVertex(const Edge& rootArg, int x, int y) const;
    Edge locateExistingVertex(const Edge& rootArg, const Vertex* v) const;

private:
    hkgpAbstractMesh<Edge, Vertex, Triangle, ALLOCATOR> m_mesh;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>
    TriangulatorInstance;

template <>
__forceinline TriangulatorInstance::Location TriangulatorInstance::locateVertex(const TriangulatorInstance::Edge& rootArg, int x, int y) const
{
    Edge root = rootArg;
    bool useRootArg = true;
    for (Triangle* base = m_mesh.m_triangles.getFirst(); base; useRootArg = false)
    {
        tExtInt last = 0;
        if (!useRootArg)
        {
            root = Edge(base, 0);
            base = base->next();
        }
        while ((last = orientation(root, x, y)) < 0)
        {
            root.turnCcwInPlace();
        }
        for (int n = m_mesh.m_triangles.getSize(); n > 0; --n)
        {
            Edge es[2];
            es[0].setNext(root);
            es[1].setPrev(root);
            const tExtInt dir[2] = { orientation(es[0], x, y), orientation(es[1], x, y) };
            const tExtInt moi = dir[0] < dir[1] ? 0 : 1;
            const tExtInt mov = dir[moi];
            const Edge& med = es[moi];
            if (mov < 0)
            {
                last = -mov;
                root = med.link();
            }
            else
            {
                const unsigned type = (last == 0 ? 1 : 0) + (dir[0] == 0 ? 2 : 0) + (dir[1] == 0 ? 4 : 0);
                switch (type & 7)
                {
                case 0:
                    return Location(Location::IN_TRIANGLE, root);
                case 1:
                    return Location(Location::ON_EDGE, root);
                case 2:
                    return Location(Location::ON_EDGE, es[0]);
                case 4:
                    return Location(Location::ON_EDGE, es[1]);
                case 3:
                    return Location(Location::ON_VERTEX, es[0]);
                case 6:
                    return Location(Location::ON_VERTEX, es[1]);
                case 5:
                    return Location(Location::ON_VERTEX, root);
                default:
                    return Location(Location::NOT_FOUND, Edge::null());
                }
            }
        }
    }
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << DAT_142de1310;
        if (hkError::messageError(0xb8c66b5f, assertBuf, DAT_142de1290, 938))
        {
            __debugbreak();
        }
    }
    return Location(Location::CYCLE, Edge::null());
}

// src: PC_PDB_2019 0x1419728f0
template <>
TriangulatorInstance::Edge TriangulatorInstance::locateExistingVertex(const TriangulatorInstance::Edge& rootArg, const TriangulatorInstance::Vertex* v) const
{
    Edge root = rootArg;
    if (root.start() != v)
    {
        const TriangulatorVertexLayout* vertex = reinterpret_cast<const TriangulatorVertexLayout*>(v);
        root = locateVertex(root, vertex->m_x, vertex->m_y).m_edge;
    }
    return root;
}
}   // namespace f4m_1419728f0

// @f4 0x141972cd0
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:887
namespace f4m_141972ce0 {
struct hkgpTriangulatorBase : hkReferencedObject {
  struct VertexBase;
  struct TriangleBase;
  template <class Alloc> struct DefaultEdgeData;
  template <class Data, class Alloc> struct SparseEdgeDataPolicy;
};

template <class Alloc, class V, class T, class Data, class Policy, int Plane,
          int Margin, int Accuracy, int Options>
class hkgpTriangulatorType : public hkgpTriangulatorBase {
public:
  struct DomainVertex {
    DomainVertex *m_next;
    DomainVertex *m_prev;
    int m_x, m_y;
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    DomainVertex *m_vertices[3];
    hkUlong m_links[3];
  };
  struct Edge {
    Triangle *m_triangle;
    int m_index;
    Edge(Triangle *triangle = 0, int index = 0)
        : m_triangle(triangle), m_index(index) {}
    Edge next() const { return Edge(m_triangle, (9 >> (2 * m_index)) & 3); }
    Edge prev() const { return Edge(m_triangle, (18 >> (2 * m_index)) & 3); }
    Edge twin() const {
      hkUlong link = m_triangle->m_links[m_index];
      Edge twin;
      twin.m_index = int(link & 3);
      twin.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
      return twin;
    }
    int orientation(int x, int y) const {
      DomainVertex *b =
          m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
      DomainVertex *a = m_triangle->m_vertices[m_index];
      return (b->m_x - a->m_x) * (y - a->m_y) -
             (b->m_y - a->m_y) * (x - a->m_x);
    }
  };
  struct Location {
    enum eType { INSIDE, ON_EDGE, ON_VERTEX, DEGENERATE, FAILED };
    hkEnum<eType, int> m_type;
    Edge m_edge;
    Location(eType type, const Edge &edge) : m_type(type), m_edge(edge) {}
  };
  template <class Item> struct List {
    void *m_allocator;
    Item *m_first;
    int m_count;
  };
  struct Mesh : hkReferencedObject {
    List<DomainVertex> m_vertices;
    List<Triangle> m_triangles;
  } m_mesh;
  Location locateVertex(const Edge &rootArg, int x, int y) const;
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<
    Alloc, Base::VertexBase, Base::TriangleBase, EdgeData,
    Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0>
    Triangulator;

extern const char DAT_142de1290[];
extern Triangulator::Edge DAT_145b07e78;
extern unsigned DAT_145b07e88;
static inline const Triangulator::Edge &nullEdge() {
  if (!(DAT_145b07e88 & 1)) {
    DAT_145b07e88 |= 1;
    DAT_145b07e78.m_triangle = 0;
    DAT_145b07e78.m_index = 0;
  }
  return DAT_145b07e78;
}

// src: PC_PDB_2019 0x141972ce0
template <>
Triangulator::Location Triangulator::locateVertex(const Edge &rootArg, int x,
                                                  int y) const {
  Edge root = rootArg;
  Triangle *tri = m_mesh.m_triangles.m_first;
  bool first = true;
  while (tri) {
    if (!first) {
      root = Edge(tri);
      tri = tri->m_next;
    }
    int side;
    while ((side = root.orientation(x, y)) < 0) {
      hkUlong link = root.m_triangle->m_links[root.m_index];
      root.m_index = int(link & 3);
      root.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
      root.m_index = root.next().m_index;
    }
    for (int left = m_mesh.m_triangles.m_count; left > 0; --left) {
      Edge es[2] = {root.next(), root.prev()};
      int dir[2] = {es[0].orientation(x, y), es[1].orientation(x, y)};
      int choice = dir[0] < dir[1] ? 0 : 1;
      const int nextSide = dir[choice];
      const Edge &selected = es[choice];
      if (nextSide < 0) {
        side = -nextSide;
        root = selected.twin();
      } else {
        unsigned mask =
            ((side == 0) + (dir[0] == 0 ? 2 : 0) + (dir[1] == 0 ? 4 : 0)) & 7;
        switch (mask) {
        case 0:
          return Location(Location::INSIDE, root);
        case 1:
          return Location(Location::ON_EDGE, root);
        case 2:
          return Location(Location::ON_EDGE, es[0]);
        case 4:
          return Location(Location::ON_EDGE, es[1]);
        case 3:
          return Location(Location::ON_VERTEX, es[0]);
        case 6:
          return Location(Location::ON_VERTEX, es[1]);
        case 5:
          return Location(Location::ON_VERTEX, root);
        default:
          return Location(Location::DEGENERATE, nullEdge());
        }
      }
    }
    first = false;
  }
  {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Cycle detected during point location";
    if (hkError::messageError(0xb8c66b5f, assertBuf, DAT_142de1290, 938))
      __debugbreak();
  }
  return Location(Location::FAILED, nullEdge());
}
}   // namespace f4m_141972ce0

// @f4 0x141973120
// hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::   hkgptriangulator.inl:944
namespace f4m_141973130 {
struct hkgpTriangulatorBase : hkReferencedObject {
  struct VertexBase;
  struct TriangleBase;
  template <class Alloc> struct DefaultEdgeData;
  template <class Data, class Alloc> struct SparseEdgeDataPolicy;
};

template <class Alloc, class V, class T, class Data, class Policy, int Plane,
          int Margin, int Accuracy, int Options>
class hkgpTriangulatorType : public hkgpTriangulatorBase {
public:
  struct DomainVertex {
    DomainVertex *m_next;
    DomainVertex *m_prev;
    int m_x, m_y;
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    DomainVertex *m_vertices[3];
    hkUlong m_links[3];
  };
  struct Edge {
    Triangle *m_triangle;
    int m_index;
    Edge(Triangle *triangle = 0, int index = 0)
        : m_triangle(triangle), m_index(index) {}
    Edge next() const { return Edge(m_triangle, (9 >> (2 * m_index)) & 3); }
    Edge prev() const { return Edge(m_triangle, (18 >> (2 * m_index)) & 3); }
    Edge twin() const {
      hkUlong link = m_triangle->m_links[m_index];
      Edge twin;
      twin.m_index = int(link & 3);
      twin.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
      return twin;
    }
    int orientation(int x, int y) const {
      DomainVertex *b =
          m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
      DomainVertex *a = m_triangle->m_vertices[m_index];
      return (b->m_x - a->m_x) * (y - a->m_y) -
             (b->m_y - a->m_y) * (x - a->m_x);
    }
  };
  struct Location {
    enum eType { INSIDE, ON_EDGE, ON_VERTEX, DEGENERATE, FAILED };
    hkEnum<eType, int> m_type;
    Edge m_edge;
    Location(eType type, const Edge &edge) : m_type(type), m_edge(edge) {}
  };
  template <class Item> struct List {
    void *m_allocator;
    Item *m_first;
    int m_count;
  };
  struct Mesh : hkReferencedObject {
    List<DomainVertex> m_vertices;
    List<Triangle> m_triangles;
  } m_mesh;
  hkInplaceArray<Edge, 64, Alloc> m_stack;
  char m_edgeDataPolicy[16];
  Triangle* m_roots[256];
  Location locateVertex(int x, int y) const;
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<
    Alloc, Base::VertexBase, Base::TriangleBase, EdgeData,
    Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0>
    Triangulator;

extern const char DAT_142de1290[];
extern Triangulator::Edge DAT_145b07e78;
extern unsigned DAT_145b07e88;
static inline const Triangulator::Edge &nullEdge() {
  if (!(DAT_145b07e88 & 1)) {
    DAT_145b07e88 |= 1;
    DAT_145b07e78.m_triangle = 0;
    DAT_145b07e78.m_index = 0;
  }
  return DAT_145b07e78;
}

// src: PC_PDB_2019 0x141973130
template <>
Triangulator::Location Triangulator::locateVertex(int x, int y) const {
  hkLong column = hkLong(x) >> 11;
  hkLong rowOffset = (hkLong(y) >> 7) & ~hkLong(15);
  Triangle* start = m_roots[column + rowOffset];
  if (!start) start = m_mesh.m_triangles.m_first;
  const Edge rootArg(start);
  Edge root = rootArg;
  Triangle *tri = m_mesh.m_triangles.m_first;
  bool first = true;
  while (tri) {
    if (!first) {
      root = Edge(tri);
      tri = tri->m_next;
    }
    int side;
    while ((side = root.orientation(x, y)) < 0) {
      hkUlong link = root.m_triangle->m_links[root.m_index];
      root.m_index = int(link & 3);
      root.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
      root.m_index = root.next().m_index;
    }
    for (int left = m_mesh.m_triangles.m_count; left > 0; --left) {
      Edge es[2] = {root.next(), root.prev()};
      int dir[2] = {es[0].orientation(x, y), es[1].orientation(x, y)};
      int choice = dir[0] < dir[1] ? 0 : 1;
      const int nextSide = dir[choice];
      const Edge &selected = es[choice];
      if (nextSide < 0) {
        side = -nextSide;
        root = selected.twin();
      } else {
        unsigned mask =
            ((side == 0) + (dir[0] == 0 ? 2 : 0) + (dir[1] == 0 ? 4 : 0)) & 7;
        switch (mask) {
        case 0:
          return Location(Location::INSIDE, root);
        case 1:
          return Location(Location::ON_EDGE, root);
        case 2:
          return Location(Location::ON_EDGE, es[0]);
        case 4:
          return Location(Location::ON_EDGE, es[1]);
        case 3:
          return Location(Location::ON_VERTEX, es[0]);
        case 6:
          return Location(Location::ON_VERTEX, es[1]);
        case 5:
          return Location(Location::ON_VERTEX, root);
        default:
          return Location(Location::DEGENERATE, nullEdge());
        }
      }
    }
    first = false;
  }
  {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Cycle detected during point location";
    if (hkError::messageError(0xb8c66b5f, assertBuf, DAT_142de1290, 938))
      __debugbreak();
  }
  return Location(Location::FAILED, nullEdge());
}
}   // namespace f4m_141973130

