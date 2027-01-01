#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.h"
#include "havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"

class hkAabb;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;
template <class T> class hkPadSpu;
namespace hkcdDynamicTree { struct DynamicStoragePtr; }

struct TrianglePairCollector {
    TrianglePairCollector(hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator> &);
    unsigned int processLeaves(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
    hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator> &m_pairs;
};

struct CollideShapeTriangle {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CollideShapeTriangle);
    CollideShapeTriangle();
    unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap *m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape *m_shape;
    hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> *m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
};

struct NearestFeaturePolicy {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(NearestFeaturePolicy);
    unsigned int processLeaf(hkgpMeshBase::Triangle *, const hkVector4f &, hkSimdFloat32 &);
    unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &, const hkVector4f &, hkSimdFloat32 &);
    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle *m_nearestTriangle;
};

struct hkgpMeshInternals : public hkgpMesh {
    struct VertexPointer {
        VertexPointer(const hkVector4f *, void *);
        VertexPointer();
        unsigned int getHash() const;
        unsigned int operator==(const VertexPointer &);
        const hkVector4f *m_vertex;
        void *m_data;
    };
    struct Segment {
        Segment(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, int);
        Segment(const hkVector4f &, const hkVector4f &, int);
        Segment();
        hkVector4f m_vertices[2];
        hkVector4f m_normals[2];
        hkVector4f m_offsets[2];
        hkSimdFloat32 m_offsetsValues[2];
        bool m_valid[2];
        bool m_planar;
        int m_depth;
    };
    struct RawTriangle {
        RawTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &);
        RawTriangle();
        void getAabb(const hkSimdFloat32 &, hkAabb &) const;
        hkVector4f &operator[](int);
        const hkVector4f &operator[](int) const;
        hkVector4f m_vertices[3];
    };
    struct Ring {
        struct Segment {
            hkgpMeshBase::Edge m_edge;
            hkVector4f m_tranformed;
            hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex m_projection;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Ring);
        hkArray<Ring::Segment, hkContainerHeapAllocator> m_segments;
    };
    struct SimpleCollector {
        unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
        hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> m_triangles;
    };
    struct TriangleOverlap {
        TriangleOverlap();
        unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
        unsigned int m_found;
        hkVector4f m_vertices[3];
    };
    struct CompareSetSize {
        unsigned int operator()(const hkgpMesh *, const hkgpMesh *) const;
    };
    struct ConcaveEdgeJob {
        struct Handle {
            Handle(ConcaveEdgeJob *);
            void run() const;
            ConcaveEdgeJob *m_job;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConcaveEdgeJob);
        ConcaveEdgeJob(const hkgpMesh *);
        void run();
        const hkgpMesh *m_mesh;
        hkArray<Segment, hkContainerHeapAllocator> m_segments;
        hkArray<hkVector4f, hkContainerHeapAllocator> m_edges;
    };
    static Ring *createRing(hkgpMeshBase::Edge);
    static hkSimdFloat32 squaredLength(const hkgpMeshBase::Edge &);
    static hkgpMeshBase::Edge longestEdge(hkgpMeshBase::Triangle *);
};

struct IConvexOverlapImpl : public hkgpMesh::IConvexOverlap {
    struct ShapeInterface : public hkcdGskBase::ShapeInterface, public hkcdGsk::Cache {
        typedef hkgpMesh::IConvexOverlap::IConvexShape CvShape;
        static unsigned int isImplicit();
        virtual void getSupportingVertices(const void *, const hkVector4f &, const void *, const hkTransformf &, hkcdVertex *, hkcdVertex *, hkVector4f *) const;
        void _unpackCache(const hkcdGsk::Cache *, const void *, const void *, hkPadSpu<int> &, hkcdVertex *, hkPadSpu<int> &, hkcdVertex *) const;
    };
    IConvexOverlapImpl();
    virtual float distance(const hkgpMesh::IConvexOverlap::IConvexShape *, const hkgpMesh::IConvexOverlap::IConvexShape *, bool) const;
    virtual bool checkOverlap(const hkgpMesh::IConvexOverlap::IConvexShape *, const hkgpMesh::IConvexOverlap::IConvexShape *, float) const;
};
