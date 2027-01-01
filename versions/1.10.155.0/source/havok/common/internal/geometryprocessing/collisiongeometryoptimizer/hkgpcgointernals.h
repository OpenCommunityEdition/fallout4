#pragma once
#include "havok/common/base/container/tree/hksortedtree.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgo.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/jobqueue/hkgpjobqueue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hkBool;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkgpCgoInternal;
template <class T> class hkArrayBase;

struct hkgpCgoInternal : public hkgpCgo {
    struct HTriangle {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        HTriangle(hkgpIndexedMeshDefinitions::Triangle *);
        hkgpIndexedMeshDefinitions::Triangle * triangle() const;
        bool operator<(const hkgpCgoInternal::HTriangle &) const;
        bool operator==(const hkgpCgoInternal::HTriangle &) const;
        hkgpIndexedMeshDefinitions::Triangle * operator->() const;
    private:
        hkgpIndexedMeshDefinitions::Triangle * m_triangle;  // 0x0
    };
    struct VertexInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkArray<int, hkContainerHeapAllocator> m_planes;  // 0x0
        hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator> m_ring;  // 0x10
        hkArray<int, hkContainerHeapAllocator> m_cluster;  // 0x20
        float m_error;  // 0x30
        bool m_isFixed;  // 0x34
        bool m_isNaked;  // 0x35
        int m_material;  // 0x38
    };
    struct Action {
        Action(unsigned int, unsigned int);
        hkBool isLocked() const;
        unsigned int m_flip : 1;  // 0x0
        unsigned int m_collapse : 1;  // 0x0
    };
    struct Set {
        bool operator>(const hkgpCgoInternal::Set &) const;
        float m_error;  // 0x0
        int m_index;  // 0x4
    };
    struct EdgeInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static int compare(const hkgpCgoInternal::EdgeInfo *, const hkgpCgoInternal::EdgeInfo *);
        hkgpIndexedMeshDefinitions::Edge m_edge;  // 0x0
        hkVector4f m_vertex;  // 0x10
        float m_error;  // 0x20
        hkgpCgoInternal::Action m_action;  // 0x24
        int m_nodeIndex;  // 0x28
        int m_invalidIndex;  // 0x2c
    };
    struct TriangleInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_plane;  // 0x0
        hkgpCgoInternal::EdgeInfo * m_edges[3];  // 0x10
        int m_planes[3];  // 0x28
        int m_cid;  // 0x34
        bool m_removed;  // 0x38
    };
    struct ICollapse : public hkgpIndexedMesh::IEdgeCollapse {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual void bind(hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Edge);
        virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *> &, const hkgpIndexedMeshDefinitions::Vertex *, const hkgpIndexedMeshDefinitions::Vertex *);
        virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle *);
        virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex *);
        hkgpCgoInternal * m_instance;  // 0x8
        hkgpCgoInternal::VertexInfo * m_vertex;  // 0x10
    };
    struct ProcessConfig {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void reset();
        hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator> m_ring;  // 0x0
        hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;  // 0x10
        hkSimdFloat32 m_vtxError;  // 0x20
        hkSimdFloat32 m_vertexW;  // 0x30
        int m_edgeIndices[2];  // 0x40
        hkVector4f m_edgeVertices[2];  // 0x50
        hkgpCgoInternal::Action m_action;  // 0x70
        hkSimdFloat32 m_maxError;  // 0x80
        hkVector4f m_vertex;  // 0x90
    };
    struct UpdateJob {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        UpdateJob(hkgpCgoInternal *, hkgpCgoInternal::EdgeInfo **, int);
        void run();
        hkgpCgoInternal * m_instance;  // 0x0
        hkgpCgoInternal::EdgeInfo ** m_edges;  // 0x8
        int m_count;  // 0x10
    };
    struct ErrorCollector {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void operator()(int, const hkgpCgoInternal::EdgeInfo *);
        hkArray<float, hkContainerHeapAllocator> m_values;  // 0x0
    };
    template <class T>
    struct ArrayCollector {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ArrayCollector(hkArray<T, hkContainerHeapAllocator> &);
        void operator()(const T &);
        hkArray<T, hkContainerHeapAllocator> & m_items;
    };
    struct ProcessedVertex {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_vertex;  // 0x0
        hkSimdFloat32 m_error;  // 0x10
        bool m_valid;  // 0x20
    };
    struct ICustomMetric {
        virtual ~ICustomMetric();
        virtual void onReset(hkgpCgoInternal *) = 0;
        virtual void onBake() = 0;
        virtual void onLoad(hkGeometry *) = 0;
        virtual void onUpdate(hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::ProcessConfig &) = 0;
        virtual bool canCollapse(hkgpCgoInternal::EdgeInfo *, const hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator> &) const = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    typedef hkgpIndexedMesh Mesh;
    typedef hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16> EdgeTree;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkgpCgoInternal();
    ~hkgpCgoInternal();
    void reset();
    void bake();
    void load(hkGeometry *);
    void analyze(hkArray<hkgpCgo::ClusterData, hkContainerHeapAllocator> &) const;
    bool update();
    hkgpCgoInternal::EdgeInfo * getBestEdge();
    void getErrors(hkArray<float, hkContainerHeapAllocator> &) const;
    void updateEdge(hkgpCgoInternal::ProcessConfig &, hkgpCgoInternal::EdgeInfo *);
    void updateEdge(hkgpCgoInternal::EdgeInfo *);
    void updatePlane(const hkgpIndexedMeshDefinitions::Triangle *);
    void computeError(const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkVector4f &, hkSimdFloat32 &) const;
    bool projectVertex(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkVector4f &) const;
    bool processVertex(const hkgpCgoInternal::ProcessConfig &, const hkVector4f &, hkgpCgoInternal::ProcessedVertex &) const;
    bool checkTwist(int, int, const hkVector4f &, const hkArrayBase<hkgpCgoInternal::HTriangle> &) const;
    bool checkInside(const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkVector4f &) const;
    bool solveVertex(hkgpCgoInternal::ProcessConfig &, bool, const hkVector4f &) const;
    bool collapseEdge(hkgpCgoInternal::EdgeInfo *);
    void flipEdge(hkgpCgoInternal::EdgeInfo *);
    hkgpCgoInternal::EdgeInfo * getEdgeInfo(hkgpIndexedMeshDefinitions::Edge) const;
    void setEdgeInfo(hkgpIndexedMeshDefinitions::Edge, hkgpCgoInternal::EdgeInfo *);
    void invalidateEdgeInfo(hkgpCgoInternal::EdgeInfo *);
    void removeEdgeInfoFromInvalidQueue(hkgpCgoInternal::EdgeInfo *);
    void getRing(int, int, hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator> &) const;
    void getPlanes(int, int, hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    bool checkIntegrity() const;
    hkgpCgo::Config m_config;  // 0x0
    hkgpCgoInternal::ICustomMetric * m_cstMetric;  // 0x50
    hkGeometry * m_geometry;  // 0x58
    hkgpIndexedMesh m_topology;  // 0x60
    hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator> m_vertices;  // 0xf0
    hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator> m_triangles;  // 0x100
    hkArray<hkgpCgoInternal::EdgeInfo, hkContainerHeapAllocator> m_edgesStorage;  // 0x110
    hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16> m_edgesTree;  // 0x120
    hkArray<hkgpCgoInternal::EdgeInfo *, hkContainerHeapAllocator> m_invalidEdges;  // 0x150
    hkArray<hkgpCgoInternal::Set, hkContainerHeapAllocator> m_sets;  // 0x160
    hkgpJobQueue m_jobQueue;  // 0x170
    hkCriticalSection m_lock;  // 0x218
};
