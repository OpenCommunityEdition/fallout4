#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"

class hkBool;
class hkgpIndexedMesh;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

struct hkgpIndexedMeshDefinitions {
    struct VertexBase {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vertex);
        __forceinline int compare(const Vertex &v) const { return m_index < v.m_index ? -1 : (m_index > v.m_index ? 1 : 0); }
        unsigned __int64 m_index;
        int m_lidx;
        int m_numRefs;
    };
    struct BaseTriangle {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        __forceinline int getNumRefs() const { return vertex(0)->m_numRefs + vertex(1)->m_numRefs + vertex(2)->m_numRefs; }
        unsigned __int64 m_index;
        int m_set;
        int m_material;
        int m_flags;
        int m_lidx;
    };
    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
        __forceinline Edge() {}
        __forceinline Edge(Triangle *triangle, unsigned int index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(triangle, index) {}
        __forceinline Edge(unsigned __int64 uid) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(uid) {}
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkgpIndexedMeshDefinitions);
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(EdgeMatch);
        __forceinline EdgeMatch() {}
        __forceinline EdgeMatch(const hkgpIndexedMeshDefinitions::Edge &edge) : m_edge(edge) {}
        __forceinline unsigned __int64 getHash() const { return hkGeometryProcessing::makeSymmetricHash(m_edge.start()->m_index, m_edge.end()->m_index); }
        __forceinline bool operator==(const EdgeMatch &other) const { return m_edge.canBind(other.m_edge); }
        hkgpIndexedMeshDefinitions::Edge m_edge;
    };
    struct SortByAscendingReferences {
        __forceinline bool operator()(const hkgpIndexedMeshDefinitions::Triangle *a, const hkgpIndexedMeshDefinitions::Triangle *b) const {
            return a->getNumRefs() < b->getNumRefs();
        }
    };
    struct StripConfig {
        StripConfig();
        int m_minLength;
        int m_maxLength;
        int m_searchPasses;
    };
    struct SetInfos {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SetInfos);
        hkArray<int, hkContainerHeapAllocator> m_links;
    };
    struct EdgeBarrier {
        virtual ~EdgeBarrier() {}
        virtual bool isBlocked(hkgpIndexedMeshDefinitions::Edge aEdge) const { return false; }
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(EdgeBarrier);
    };
    struct IVertexRemoval {
        virtual ~IVertexRemoval() {}
        virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex *) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IVertexRemoval);
    };
    struct ITriangleRemoval : public IVertexRemoval {
        virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle *) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ITriangleRemoval);
        virtual ~ITriangleRemoval() {}
    };
    struct IEdgeCollapse : public ITriangleRemoval {
        virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *> &, const hkgpIndexedMeshDefinitions::Vertex *, const hkgpIndexedMeshDefinitions::Vertex *) = 0;
        virtual void bind(hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Edge) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IEdgeCollapse);
        virtual ~IEdgeCollapse() {}
    };
    typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> Parent;
    HK_DECLARE_CLASS_ALLOCATOR(hkgpIndexedMesh);
    hkgpIndexedMesh();
    virtual void reset();
    void appendFromMesh(const hkgpIndexedMesh &);
    void appendFromGeometry(const hkGeometry &);
    hkgpIndexedMeshDefinitions::Triangle *appendTriangle(const unsigned __int64 *, unsigned __int64, int, int);
    hkgpIndexedMeshDefinitions::Triangle *appendTriangle(const hkGeometry::Triangle &, unsigned __int64);
    void collapseEdge(const hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &, hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Edge *, IEdgeCollapse *);
    void collapseEdge(hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Edge *, IEdgeCollapse *);
    hkBool canFlipEdge(hkgpIndexedMeshDefinitions::Edge) const;
    hkgpIndexedMeshDefinitions::Edge flipEdge(hkgpIndexedMeshDefinitions::Edge);
    hkBool canSplitEdge(hkgpIndexedMeshDefinitions::Edge) const;
    hkgpIndexedMeshDefinitions::Edge splitEdge(hkgpIndexedMeshDefinitions::Edge);
    void getBothRings(hkgpIndexedMeshDefinitions::Edge, hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &) const;
    int getReachableRing(hkgpIndexedMeshDefinitions::Edge, hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &) const;
    void removeTriangle(hkgpIndexedMeshDefinitions::Triangle *, ITriangleRemoval *);
    void growStrip(hkgpIndexedMeshDefinitions::Edge, hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator> &, const StripConfig &) const;
    void generateStrips(hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, const StripConfig &) const;
    void computeSets(const EdgeBarrier &);
    void getSetVertices(int, hkArray<hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator> &) const;
    void getSetTriangles(int, hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &) const;
    void deleteSetTriangles(int);
    hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator> m_vMap;
    hkGeometryProcessing::HashTable<EdgeMatch, hkContainerHeapAllocator> m_eMap;
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_invalidTriangles;
    int m_nakedEdges;
    hkArray<SetInfos, hkContainerHeapAllocator> m_sets;
};
