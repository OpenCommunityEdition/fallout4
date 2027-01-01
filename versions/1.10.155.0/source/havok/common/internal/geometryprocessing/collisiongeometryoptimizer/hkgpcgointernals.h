#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/tree/hksortedtree.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgo.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/jobqueue/hkgpjobqueue.h"

class hkBool;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkgpCgoInternal;
template <class T> class hkArrayBase;

struct hkgpCgoInternal : public hkgpCgo {
    struct HTriangle {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HTriangle);
        HTriangle(hkgpIndexedMeshDefinitions::Triangle *triangle) : m_triangle(triangle) {}
        hkgpIndexedMeshDefinitions::Triangle *triangle() const { return m_triangle; }
        bool operator<(const HTriangle &other) const { return m_triangle->m_index < other.m_triangle->m_index; }
        bool operator==(const HTriangle &other) const { return m_triangle == other.m_triangle; }
        hkgpIndexedMeshDefinitions::Triangle *operator->() const { return m_triangle; }
    private:
        hkgpIndexedMeshDefinitions::Triangle *m_triangle;
    };
    struct VertexInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexInfo);
        hkArray<int, hkContainerHeapAllocator> m_planes;
        hkArray<HTriangle, hkContainerHeapAllocator> m_ring;
        hkArray<int, hkContainerHeapAllocator> m_cluster;
        float m_error;
        bool m_isFixed;
        bool m_isNaked;
        int m_material;
    };
    struct Action {
        Action(unsigned int flip = 0, unsigned int collapse = 0) : m_flip(flip), m_collapse(collapse) {}
        hkBool isLocked() const { return (m_flip | m_collapse) == 0; }
        unsigned int m_flip : 1;
        unsigned int m_collapse : 1;
    };
    struct Set {
        bool operator>(const Set &other) const { return m_error > other.m_error; }
        float m_error;
        int m_index;
    };
    struct EdgeInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(EdgeInfo);
        
        static int compare(const EdgeInfo *a, const EdgeInfo *b) {
            if (a == b) return 0;
            if (a->m_error < b->m_error) return -1;
            if (a->m_error > b->m_error) return 1;
            if (a->m_edge.index() < b->m_edge.index()) return -1;
            if (a->m_edge.index() > b->m_edge.index()) return 1;
            if (a->m_edge.triangle()->m_index < b->m_edge.triangle()->m_index) return -1;
            return a->m_edge.triangle()->m_index > b->m_edge.triangle()->m_index ? 1 : 0;
        }

        hkgpIndexedMeshDefinitions::Edge m_edge;
        hkVector4f m_vertex;
        float m_error;
        Action m_action;
        int m_nodeIndex;
        int m_invalidIndex;
    };
    struct TriangleInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TriangleInfo);
        hkVector4f m_plane;
        EdgeInfo *m_edges[3];
        int m_planes[3];
        int m_cid;
        bool m_removed;
    };
    struct ICollapse : public hkgpIndexedMesh::IEdgeCollapse {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ICollapse);
        virtual void bind(hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Edge);
        virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *> &, const hkgpIndexedMeshDefinitions::Vertex *, const hkgpIndexedMeshDefinitions::Vertex *);
        virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle *);
        virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex *apVertex) {}
        hkgpCgoInternal *m_instance;
        VertexInfo *m_vertex;
    };
    struct ProcessConfig {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ProcessConfig);

        void reset() {
            m_ring.clear();
            m_planes.clear();
            m_action = Action(0, 0);
        }

        hkArray<HTriangle, hkContainerHeapAllocator> m_ring;
        hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
        hkSimdFloat32 m_vtxError;
        hkSimdFloat32 m_vertexW;
        int m_edgeIndices[2];
        hkVector4f m_edgeVertices[2];
        Action m_action;
        hkSimdFloat32 m_maxError;
        hkVector4f m_vertex;
    };
    struct UpdateJob {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UpdateJob);
        UpdateJob(hkgpCgoInternal *instance, EdgeInfo **edges, int count) : m_instance(instance), m_edges(edges), m_count(count) {}

        void run() {
            ProcessConfig config;
            for (int i = 0; i < m_count; ++i) {
                m_instance->updateEdge(config, m_edges[i]);
            }
        }

        hkgpCgoInternal *m_instance;
        EdgeInfo **m_edges;
        int m_count;
    };
    struct ErrorCollector {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ErrorCollector);
        
        void operator()(int, const EdgeInfo *edge) {
            if (edge->m_error < 3.40282e+38f) {
                m_values.pushBack(edge->m_error);
            }
        }

        hkArray<float, hkContainerHeapAllocator> m_values;
    };
    template <class T>
    struct ArrayCollector {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ArrayCollector);
        ArrayCollector(hkArray<T, hkContainerHeapAllocator> &items) : m_items(items) {}
        void operator()(const T &item) { m_items.pushBack(item); }
        hkArray<T, hkContainerHeapAllocator> &m_items;
    };
    struct ProcessedVertex {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ProcessedVertex);
        hkVector4f m_vertex;
        hkSimdFloat32 m_error;
        bool m_valid;
    };
    struct ICustomMetric {
        virtual ~ICustomMetric();
        virtual void onReset(hkgpCgoInternal *) = 0;
        virtual void onBake() = 0;
        virtual void onLoad(hkGeometry *) = 0;
        virtual void onUpdate(EdgeInfo *, ProcessConfig &) = 0;
        virtual bool canCollapse(EdgeInfo *, const hkArray<HTriangle, hkContainerHeapAllocator> &) const = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ICustomMetric);
    };
    typedef hkgpIndexedMesh Mesh;
    typedef hkSortedTree<EdgeInfo *, EdgeInfo, int, 16> EdgeTree;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkgpCgoInternal);
    hkgpCgoInternal() : m_cstMetric(0), m_jobQueue(-1), m_lock(0) {}
    ~hkgpCgoInternal() { reset(); }
    void reset();
    void bake();
    void load(hkGeometry *);
    void analyze(hkArray<hkgpCgo::ClusterData, hkContainerHeapAllocator> &) const;
    bool update();
    EdgeInfo *getBestEdge();
    void getErrors(hkArray<float, hkContainerHeapAllocator> &) const;
    void updateEdge(ProcessConfig &, EdgeInfo *);
    void updateEdge(EdgeInfo *);
    void updatePlane(const hkgpIndexedMeshDefinitions::Triangle *);
    void computeError(const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkVector4f &, hkSimdFloat32 &) const;
    bool projectVertex(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkVector4f &) const;
    bool processVertex(const ProcessConfig &, const hkVector4f &, ProcessedVertex &) const;
    bool checkTwist(int, int, const hkVector4f &, const hkArrayBase<HTriangle> &) const;
    bool checkInside(const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkVector4f &) const;
    bool solveVertex(ProcessConfig &, bool, const hkVector4f &) const;
    bool collapseEdge(EdgeInfo *);
    void flipEdge(EdgeInfo *);
    EdgeInfo *getEdgeInfo(hkgpIndexedMeshDefinitions::Edge) const;
    void setEdgeInfo(hkgpIndexedMeshDefinitions::Edge, EdgeInfo *);
    void invalidateEdgeInfo(EdgeInfo *);
    void removeEdgeInfoFromInvalidQueue(EdgeInfo *);
    void getRing(int, int, hkArray<HTriangle, hkContainerHeapAllocator> &) const;
    void getPlanes(int, int, hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    bool checkIntegrity() const;
    hkgpCgo::Config m_config;
    ICustomMetric *m_cstMetric;
    hkGeometry *m_geometry;
    hkgpIndexedMesh m_topology;
    hkArray<VertexInfo, hkContainerHeapAllocator> m_vertices;
    hkArray<TriangleInfo, hkContainerHeapAllocator> m_triangles;
    hkArray<EdgeInfo, hkContainerHeapAllocator> m_edgesStorage;
    hkSortedTree<EdgeInfo *, EdgeInfo, int, 16> m_edgesTree;
    hkArray<EdgeInfo *, hkContainerHeapAllocator> m_invalidEdges;
    hkArray<Set, hkContainerHeapAllocator> m_sets;
    hkgpJobQueue m_jobQueue;
    hkCriticalSection m_lock;
};
