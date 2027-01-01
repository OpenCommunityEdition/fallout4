#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.h"
#include "havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"

class hkAabb;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class hkPadSpu;
namespace hkcdDynamicTree { struct DynamicStoragePtr; }

struct TrianglePairCollector {
    TrianglePairCollector(hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator> &);
    unsigned int processLeaves(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
    hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator> & m_pairs;  // 0x0
};

struct CollideShapeTriangle {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CollideShapeTriangle();
    unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
    hkSimdFloat32 m_minDist;  // 0x0
    const hkgpMesh::IConvexOverlap * m_ioverlap;  // 0x10
    hkgpMesh::IConvexOverlap::IConvexShape * m_shape;  // 0x18
    hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> * m_triangles;  // 0x20
    bool m_overlapping;  // 0x28
    bool m_allowPenetration;  // 0x29
};

struct NearestFeaturePolicy {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    unsigned int processLeaf(hkgpMeshBase::Triangle *, const hkVector4f &, hkSimdFloat32 &);
    unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &, const hkVector4f &, hkSimdFloat32 &);
    hkVector4f m_normal;  // 0x0
    hkVector4f m_coordinates;  // 0x10
    hkgpMeshBase::Triangle * m_nearestTriangle;  // 0x20
};

struct hkgpMeshInternals : public hkgpMesh {
    struct VertexPointer {
        VertexPointer(const hkVector4f *, void *);
        VertexPointer();
        unsigned int getHash() const;
        unsigned int operator==(const hkgpMeshInternals::VertexPointer &);
        const hkVector4f * m_vertex;  // 0x0
        void * m_data;  // 0x8
    };
    struct Segment {
        Segment(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, int);
        Segment(const hkVector4f &, const hkVector4f &, int);
        Segment();
        hkVector4f m_vertices[2];  // 0x0
        hkVector4f m_normals[2];  // 0x20
        hkVector4f m_offsets[2];  // 0x40
        hkSimdFloat32 m_offsetsValues[2];  // 0x60
        bool m_valid[2];  // 0x80
        bool m_planar;  // 0x82
        int m_depth;  // 0x84
    };
    struct RawTriangle {
        RawTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &);
        RawTriangle();
        void getAabb(const hkSimdFloat32 &, hkAabb &) const;
        hkVector4f & operator[](int);
        const hkVector4f & operator[](int) const;
        hkVector4f m_vertices[3];  // 0x0
    };
    struct Ring {
        struct Segment {
            hkgpMeshBase::Edge m_edge;  // 0x0
            hkVector4f m_tranformed;  // 0x10
            hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex m_projection;  // 0x20
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkArray<hkgpMeshInternals::Ring::Segment, hkContainerHeapAllocator> m_segments;  // 0x0
    };
    struct SimpleCollector {
        unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
        hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> m_triangles;  // 0x0
    };
    struct TriangleOverlap {
        TriangleOverlap();
        unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
        unsigned int m_found;  // 0x0
        hkVector4f m_vertices[3];  // 0x10
    };
    struct CompareSetSize {
        unsigned int operator()(const hkgpMesh *, const hkgpMesh *) const;
    };
    struct ConcaveEdgeJob {
        struct Handle {
            Handle(hkgpMeshInternals::ConcaveEdgeJob *);
            void run() const;
            hkgpMeshInternals::ConcaveEdgeJob * m_job;  // 0x0
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ConcaveEdgeJob(const hkgpMesh *);
        void run();
        const hkgpMesh * m_mesh;  // 0x0
        hkArray<hkgpMeshInternals::Segment, hkContainerHeapAllocator> m_segments;  // 0x8
        hkArray<hkVector4f, hkContainerHeapAllocator> m_edges;  // 0x18
    };
    static hkgpMeshInternals::Ring * createRing(hkgpMeshBase::Edge);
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
