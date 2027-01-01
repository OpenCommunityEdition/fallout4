#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x1419f2f80
// hkgpCgoInternal::collapseEdge   hkgpcgointernals.cpp:1033
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419f2f90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct hkgpCgo {
  struct Tracker {
    virtual ~Tracker();
    virtual void flipEdge(int a, int b) = 0;
    virtual void collapseEdge(int a, int b, const hkVector4f &vertex, float error) = 0;
    virtual void updateCluster(const int *indices, int count, int clusterId) = 0;
  };
  struct Config {
    int m_semantic, m_combinator;
    float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
    float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
    int m_maxVertices;
    hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
    hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
    Tracker *m_tracker;
    int m_solverAccuracy;
    float m_minDistance, m_minConvergence;
    hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
  };
};
namespace hkgpIndexedMeshDefinitions {
struct Vertex;
}
struct hkgpIndexedMeshDefinitions::Vertex {
  void *m_listLinks[2];
  hkUlong m_index;
  int m_lidx, m_numRefs;
};
namespace hkgpIndexedMeshDefinitions {
struct Triangle {
  void *m_listLinks[2];
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  hkUlong m_index;
};
struct Edge {
  Triangle *m_triangle;
  int m_index;
  int start() const { return int(m_triangle->m_vertices[m_index]->m_index); }
  int end() const { return int(m_triangle->m_vertices[(hkLong(9) >> (m_index * 2)) & 3]->m_index); }
};
} // namespace hkgpIndexedMeshDefinitions
using hkgpIndexedMeshDefinitions::Edge;
using hkgpIndexedMeshDefinitions::Triangle;
using hkgpIndexedMeshDefinitions::Vertex;
class hkgpIndexedMesh : public hkReferencedObject {
public:
  char m_topologyStorage[128];
  struct IVertexRemoval {
    virtual ~IVertexRemoval() {}
    virtual void removeVertex(Vertex *) = 0;
  };
  struct ITriangleRemoval : IVertexRemoval {
    virtual void removeTriangle(Triangle *) = 0;
  };
  struct IEdgeCollapse : ITriangleRemoval {
    virtual bool validTriangleSet(const hkArrayBase<Triangle *> &, const Vertex *, const Vertex *) = 0;
    virtual void bind(Edge, Edge) = 0;
  };
  void collapseEdge(Edge edge, Edge *edgeOut, IEdgeCollapse *itrf);
};
struct hkGeometry : hkReferencedObject {
  hkArray<hkVector4f> m_vertices;
};
struct hkgpCgoInternal : public hkgpCgo {
public:
  struct HTriangle {
    Triangle *m_triangle;
  };
  struct Action {
    unsigned m_flip : 1, m_collapse : 1;
  };
  struct EdgeInfo {
    Edge m_edge;
    hkVector4f m_vertex;
    float m_error;
    Action m_action;
  };
  struct VertexInfo {
    hkArray<int> m_planes;
    hkArray<HTriangle> m_ring;
    hkArray<int> m_cluster;
    float m_error;
    bool m_isFixed, m_isNaked;
    int m_material;
  };
  struct TriangleInfo {
    hkVector4f m_plane;
    EdgeInfo *m_edges[3];
    int m_planes[3], m_cid;
    bool m_removed;
  };
  class ICollapse : public hkgpIndexedMesh::IEdgeCollapse {
  public:
    hkgpCgoInternal *m_instance;
    VertexInfo *m_vertex;
    ICollapse(hkgpCgoInternal *instance, VertexInfo *vertex) : m_instance(instance), m_vertex(vertex) {}
    virtual void removeVertex(Vertex *);
    virtual void removeTriangle(Triangle *);
    virtual bool validTriangleSet(const hkArrayBase<Triangle *> &, const Vertex *, const Vertex *);
    virtual void bind(Edge, Edge);
  };
  struct ICustomMetric {
  public:
    virtual ~ICustomMetric();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual bool canCollapse(EdgeInfo *edge, const hkArray<HTriangle> &ring);
  };
  hkgpCgo::Config m_config;
  ICustomMetric *m_cstMetric;
  hkGeometry *m_geometry;
  hkgpIndexedMesh m_topology;
  hkArray<VertexInfo> m_vertices;
  hkArray<TriangleInfo> m_triangles;
  void flipEdge(EdgeInfo *);
  bool checkTwist(int, int, const hkVector4f &, const hkArrayBase<HTriangle> &) const;
  void invalidateEdgeInfo(EdgeInfo *);
  void updatePlane(const Triangle *);
  bool collapseEdge(EdgeInfo *);
};
extern const char DAT_142df14e8[];
extern void computeUnionOfSortedArray(const hkArray<hkgpCgoInternal::HTriangle> &first,
                          const hkArray<hkgpCgoInternal::HTriangle> &second,
                          hkArray<hkgpCgoInternal::HTriangle> &merged);
extern void computeUnionOfSortedArray_2(const hkArray<int> &first, const hkArray<int> &second, hkArray<int> &merged);
// The call swaps the four-byte plane index arrays at the start of each vertex record.
extern void hkArray_swap(hkArray<int> *first, hkArray<int> *second);
extern void hkArray_swap_2(hkArray<hkgpCgoInternal::HTriangle> *first,
                          hkArray<hkgpCgoInternal::HTriangle> *second);
extern void hkArrayBase_append(hkArrayBase<int> *self, hkMemoryAllocator &alloc, const int *data, int count);

// src: PC_PDB_2019 0x1419f2f90
bool hkgpCgoInternal::collapseEdge(EdgeInfo *e) {
  if (e->m_action.m_flip) {
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << DAT_142df14e8 << e->m_error;
      hkError::messageReport(0, reportBuf, 0, 0);
    }
    if (m_config.m_tracker)
      m_config.m_tracker->flipEdge(e->m_edge.start(), e->m_edge.end());
    flipEdge(e);
  }
  if (e->m_action.m_collapse) {
    const Edge &edge = e->m_edge;
    const int indices[] = {edge.start(), edge.end()};
    VertexInfo *vertices[] = {&m_vertices[indices[0]], &m_vertices[indices[1]]};
    VertexInfo &from = *vertices[0];
    VertexInfo &to = *vertices[1];
    hkArray<HTriangle> ring;
    computeUnionOfSortedArray(from.m_ring, to.m_ring, ring);
    hkArray<int> planes;
    computeUnionOfSortedArray_2(from.m_planes, to.m_planes, planes);
    if ((m_cstMetric && !m_cstMetric->canCollapse(e, ring)) ||
        (!m_cstMetric && !checkTwist(indices[0], indices[1], e->m_vertex, ring))) {
      invalidateEdgeInfo(e);
      return false;
    }
    if (m_config.m_buildClusters) {
      hkArrayBase_append(&to.m_cluster, hkContainerHeapAllocator::s_alloc, from.m_cluster.begin(),
                    from.m_cluster.getSize());
      from.m_cluster.clearAndDeallocate();
    }
    to.m_isFixed |= from.m_isFixed;
    to.m_error = e->m_error;
    hkArray_swap(&to.m_planes, &planes);
    hkArray_swap_2(&to.m_ring, &ring);
    from.m_ring.clearAndDeallocate();
    from.m_planes.clearAndDeallocate();
    m_geometry->m_vertices[indices[1]] = e->m_vertex;
    for (int i = 0; i < to.m_ring.getSize(); ++i)
      updatePlane(to.m_ring[i].m_triangle);
    ICollapse collapse(this, m_config.m_buildClusters ? &to : 0);
    m_topology.collapseEdge(e->m_edge, 0, &collapse);
    if (m_config.m_buildClusters) {
      int id = m_triangles[to.m_cluster[0]].m_cid;
      for (int i = 1; i < to.m_cluster.getSize(); ++i)
        id = m_triangles[to.m_cluster[i]].m_cid < id ? m_triangles[to.m_cluster[i]].m_cid : id;
      for (int i = 0; i < to.m_cluster.getSize(); ++i)
        m_triangles[to.m_cluster[i]].m_cid = id;
      hkgpCgo::Tracker *tracker = m_config.m_tracker;
      if (tracker)
        tracker->updateCluster(to.m_cluster.begin(), to.m_cluster.getSize(), id);
    }
    if (m_config.m_tracker)
      m_config.m_tracker->collapseEdge(indices[0], indices[1], e->m_vertex, e->m_error);
  }
  return true;
}
}   // namespace f4m_1419f2f90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419f34e0
// hkgpCgoInternal::flipEdge   hkgpcgointernals.cpp:1129
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419f34f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkgpIndexedMeshDefinitions {
struct Vertex {
    Vertex *m_next, *m_prev;
    hkUlong m_index;
};
struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3], m_index;
};
struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge() {}
    Edge(Triangle *t, unsigned index) : m_triangle(t), m_index(index) {}

    // Each two-bit field gives the adjacent corner for one of the three edge indices.
    unsigned nextIndex() const { return (9 >> (2 * m_index)) & 3; }
    unsigned prevIndex() const { return (18 >> (2 * m_index)) & 3; }
    Edge next() const { return Edge(m_triangle, nextIndex()); }
    Edge prev() const { return Edge(m_triangle, prevIndex()); }
    void set(Triangle *t, unsigned i) {
        m_triangle = t;
        m_index = i;
    }

    // The low bits encode the edge index in the neighboring triangle.
    Edge link() const {
        const hkUlong link = m_triangle->m_links[int(m_index)];
        Edge other;
        other.m_index = unsigned(link) & 3;
        other.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
        return other;
    }

    int start() const { return int(m_triangle->m_vertices[int(m_index)]->m_index); }
    int apex() const {
        return int(m_triangle->m_vertices[(hkLong(18) >> hkLong(2 * m_index)) & 3]->m_index);
    }
};
} // namespace hkgpIndexedMeshDefinitions
using hkgpIndexedMeshDefinitions::Edge;
using hkgpIndexedMeshDefinitions::Triangle;
class hkgpIndexedMesh : public hkReferencedObject {
  public:
    char m_topologyStorage[128];
    Edge flipEdge(Edge edge);
};
class hkgpCgoInternal {
  public:
    struct EdgeInfo {
        Edge m_edge;
    };
    struct HTriangle {
        Triangle *m_triangle;
        HTriangle(Triangle *t) : m_triangle(t) {}
        bool operator==(const HTriangle &t) const { return m_triangle == t.m_triangle; }
        bool operator<(const HTriangle &t) const { return m_triangle->m_index < t.m_triangle->m_index; }
    };
    struct VertexInfo {
        hkArray<int> m_planes;
        hkArray<HTriangle> m_ring;
        hkArray<int> m_cluster;
        float m_error;
        bool m_isFixed, m_isNaked;
        int m_material;
    };
    struct TriangleInfo {
        hkVector4f m_plane;
        EdgeInfo *m_edges[3];
        int m_planes[3], m_cid;
        bool m_removed;
    };

    char m_config[80];
    void *m_cstMetric, *m_geometry;
    hkgpIndexedMesh m_topology;
    hkArray<VertexInfo> m_vertices;
    hkArray<TriangleInfo> m_triangles;

    EdgeInfo *getEdgeInfo(Edge edge) const;
    void setEdgeInfo(Edge edge, EdgeInfo *edgeInfo);
    void updatePlane(const Triangle *triangle);
    void invalidateEdgeInfo(EdgeInfo *edgeInfo);
    void flipEdge(EdgeInfo *e);
};

extern void computeUnionOfSortedArray(const hkArray<hkgpCgoInternal::HTriangle> &left,
                          const hkArray<hkgpCgoInternal::HTriangle> &right,
                          hkArray<hkgpCgoInternal::HTriangle> &merged);

namespace hkAlgorithm {
template <class T> class less {
  public:
    bool operator()(const T &a, const T &b) const { return a < b; }
};
} // namespace hkAlgorithm

extern void hkAlgorithm_quickSortRecursive(hkgpCgoInternal::HTriangle *pArr, int d, int h,
                          hkAlgorithm::less<hkgpCgoInternal::HTriangle> cmpLess);

static inline void sortRing(hkgpCgoInternal::HTriangle *data, int count,
                            hkAlgorithm::less<hkgpCgoInternal::HTriangle> cmpLess =
                                hkAlgorithm::less<hkgpCgoInternal::HTriangle>()) {
    if (count > 1)
        hkAlgorithm_quickSortRecursive(data, 0, count - 1, cmpLess);
}

// src: PC_PDB_2019 0x1419f34f0
void hkgpCgoInternal::flipEdge(EdgeInfo *e) {
    Edge edge = e->m_edge;
    Edge opposite = edge.link();
    Triangle *old[] = {edge.m_triangle, opposite.m_triangle};

    EdgeInfo *neighbors[4];
    Edge adjacent;
    adjacent.set(edge.m_triangle, edge.nextIndex());
    neighbors[0] = getEdgeInfo(adjacent);
    adjacent.set(edge.m_triangle, edge.prevIndex());
    neighbors[1] = getEdgeInfo(adjacent);
    adjacent.set(opposite.m_triangle, opposite.nextIndex());
    neighbors[2] = getEdgeInfo(adjacent);
    adjacent.set(opposite.m_triangle, opposite.prevIndex());
    neighbors[3] = getEdgeInfo(adjacent);

    // The first pair loses the diagonal and the opposite corners gain it.
    VertexInfo *vertices[4];
    vertices[0] = &m_vertices[edge.start()];
    vertices[1] = &m_vertices[opposite.start()];
    vertices[2] = &m_vertices[edge.apex()];
    vertices[3] = &m_vertices[opposite.apex()];

    edge = m_topology.flipEdge(e->m_edge);
    opposite = edge.link();
    setEdgeInfo(edge, e);
    setEdgeInfo(edge.next(), neighbors[1]);
    setEdgeInfo(edge.prev(), neighbors[2]);
    setEdgeInfo(opposite.next(), neighbors[3]);
    setEdgeInfo(opposite.prev(), neighbors[0]);
    updatePlane(edge.m_triangle);
    updatePlane(edge.link().m_triangle);

    vertices[0]->m_ring.removeAtAndCopy(vertices[0]->m_ring.indexOf(old[1]));
    vertices[1]->m_ring.removeAtAndCopy(vertices[1]->m_ring.indexOf(old[0]));
    vertices[2]->m_ring.pushBack(old[1]);
    vertices[3]->m_ring.pushBack(old[0]);
    {
        const int count = vertices[2]->m_ring.getSize();
        sortRing(vertices[2]->m_ring.begin(), count);
    }
    {
        const int count = vertices[3]->m_ring.getSize();
        sortRing(vertices[3]->m_ring.begin(), count);
    }

    hkArray<HTriangle> ring01;
    computeUnionOfSortedArray(vertices[0]->m_ring, vertices[1]->m_ring, ring01);
    hkArray<HTriangle> ring23;
    computeUnionOfSortedArray(vertices[2]->m_ring, vertices[3]->m_ring, ring23);
    hkArray<HTriangle> ring;
    computeUnionOfSortedArray(ring01, ring23, ring);
    for (int i = 0; i < ring.getSize(); ++i) {
        invalidateEdgeInfo(m_triangles[int(ring[i].m_triangle->m_index)].m_edges[0]);
        invalidateEdgeInfo(m_triangles[int(ring[i].m_triangle->m_index)].m_edges[1]);
        invalidateEdgeInfo(m_triangles[int(ring[i].m_triangle->m_index)].m_edges[2]);
    }
}
}   // namespace f4m_1419f34f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
