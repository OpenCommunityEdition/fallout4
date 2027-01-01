#pragma once
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

class hkBool;
class hkgpIndexedMesh;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

struct hkgpIndexedMeshDefinitions {
    struct VertexBase {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int compare(const hkgpIndexedMeshDefinitions::Vertex &) const;
        unsigned __int64 m_index;  // 0x10
        int m_lidx;  // 0x18
        int m_numRefs;  // 0x1c
    };
    struct BaseTriangle {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkgpIndexedMeshDefinitions::Vertex *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int getNumRefs() const;
        unsigned __int64 m_index;  // 0x40
        int m_set;  // 0x48
        int m_material;  // 0x4c
        int m_flags;  // 0x50
        int m_lidx;  // 0x54
    };
    struct Edge : public hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *> {
        Edge(unsigned __int64);
        Edge(hkgpIndexedMeshDefinitions::Triangle *, unsigned int);
        Edge();
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> {
public:
    struct Flags {
        enum _ {
            DEFAULT,
            BOUNDARY_0,
            BOUNDARY_1,
            BOUNDARY_2 = 4,
            DETACHED = 8,
            MARKER = 16,
        };
    };
    struct EdgeMatch {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        EdgeMatch(const hkgpIndexedMeshDefinitions::Edge &);
        EdgeMatch();
        unsigned __int64 getHash() const;
        bool operator==(const hkgpIndexedMesh::EdgeMatch &) const;
        hkgpIndexedMeshDefinitions::Edge m_edge;  // 0x0
    };
    struct SortByAscendingReferences {
        bool operator()(const hkgpIndexedMeshDefinitions::Triangle *, const hkgpIndexedMeshDefinitions::Triangle *) const;
    };
    struct StripConfig {
        StripConfig();
        int m_minLength;  // 0x0
        int m_maxLength;  // 0x4
        int m_searchPasses;  // 0x8
    };
    struct SetInfos {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkArray<int, hkContainerHeapAllocator> m_links;  // 0x0
    };
    struct EdgeBarrier {
        virtual ~EdgeBarrier();
        virtual bool isBlocked(hkgpIndexedMeshDefinitions::Edge) const;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct IVertexRemoval {
        virtual ~IVertexRemoval();
        virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex *) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct ITriangleRemoval : public hkgpIndexedMesh::IVertexRemoval {
        virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle *) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual ~ITriangleRemoval();
    };
    struct IEdgeCollapse : public hkgpIndexedMesh::ITriangleRemoval {
        virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *> &, const hkgpIndexedMeshDefinitions::Vertex *, const hkgpIndexedMeshDefinitions::Vertex *) = 0;
        virtual void bind(hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Edge) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual ~IEdgeCollapse();
    };
    typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> Parent;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkgpIndexedMesh();
    virtual void reset();
    void appendFromMesh(const hkgpIndexedMesh &);
    void appendFromGeometry(const hkGeometry &);
    hkgpIndexedMeshDefinitions::Triangle * appendTriangle(const unsigned __int64 *, unsigned __int64, int, int);
    hkgpIndexedMeshDefinitions::Triangle * appendTriangle(const hkGeometry::Triangle &, unsigned __int64);
    void collapseEdge(const hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &, hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Edge *, hkgpIndexedMesh::IEdgeCollapse *);
    void collapseEdge(hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Edge *, hkgpIndexedMesh::IEdgeCollapse *);
    hkBool canFlipEdge(hkgpIndexedMeshDefinitions::Edge) const;
    hkgpIndexedMeshDefinitions::Edge flipEdge(hkgpIndexedMeshDefinitions::Edge);
    hkBool canSplitEdge(hkgpIndexedMeshDefinitions::Edge) const;
    hkgpIndexedMeshDefinitions::Edge splitEdge(hkgpIndexedMeshDefinitions::Edge);
    void getBothRings(hkgpIndexedMeshDefinitions::Edge, hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &) const;
    int getReachableRing(hkgpIndexedMeshDefinitions::Edge, hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &) const;
    void removeTriangle(hkgpIndexedMeshDefinitions::Triangle *, hkgpIndexedMesh::ITriangleRemoval *);
    void growStrip(hkgpIndexedMeshDefinitions::Edge, hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator> &, const hkgpIndexedMesh::StripConfig &) const;
    void generateStrips(hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, const hkgpIndexedMesh::StripConfig &) const;
    void computeSets(const hkgpIndexedMesh::EdgeBarrier &);
    void getSetVertices(int, hkArray<hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator> &) const;
    void getSetTriangles(int, hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &) const;
    void deleteSetTriangles(int);
    hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator> m_vMap;  // 0x40
    hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> m_eMap;  // 0x50
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_invalidTriangles;  // 0x68
    int m_nakedEdges;  // 0x78
    hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator> m_sets;  // 0x80
};
