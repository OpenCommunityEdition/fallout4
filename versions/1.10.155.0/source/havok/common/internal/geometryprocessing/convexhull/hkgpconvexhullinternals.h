#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

class hkBool;
class hkFourTransposedPointsf;
class hkMatrix4f;
class hkgpConvexHullImpl;
struct hkContainerHeapAllocator;
struct hkResult;

class hkgpConvexHullImpl {
public:
    struct Plane {
        Plane();
        int m_c[3];  // 0x0
        __int64 m_d;  // 0x10
        int m_index;  // 0x18
    };
    struct SplitPlane {
        bool operator<(const hkgpConvexHullImpl::SplitPlane &) const;
        hkVector4f m_plane;  // 0x0
        hkSimdFloat32 m_width;  // 0x10
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Vertex();
        int compare(const hkgpConvexHullImpl::Vertex &) const;
        hkVector4f coordinateAsVector4() const;
        hkVector4f m_source;  // 0x10
        int m_x[3];  // 0x20
        float m_scratch;  // 0x2c
        int m_refs;  // 0x30
        int m_index;  // 0x34
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkgpConvexHullImpl::Vertex *> {
        struct SortByPlaneId {
            bool operator()(const hkgpConvexHullImpl::Triangle *, const hkgpConvexHullImpl::Triangle *) const;
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Triangle();
        hkgpConvexHullImpl::Plane m_plane;  // 0x40
        int m_pid;  // 0x60
        int m_index;  // 0x64
    };
    struct Edge : public hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *> {
        typedef hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *> tBase;
        Edge(unsigned __int64);
        Edge(hkgpConvexHullImpl::Triangle *, int);
        Edge();
        const hkgpConvexHullImpl::Plane & plane() const;
        bool samePlane() const;
    };
    template <class T>
    struct FanVolume {
        // TODO FanVolume: DEPENDENT FanVolume(hkgpConvexHullImpl *)
        // TODO operator(): DEPENDENT operator()(hkgpConvexHullImpl::Edge)
        // TODO m_volume: its type differs between instantiations, such as float
        hkgpConvexHullImpl * m_hull;
    };
    struct FanIncrementAndCheck {
        FanIncrementAndCheck();
        bool operator()(hkgpConvexHullImpl::Edge);
        bool m_visited;  // 0x0
    };
    template <class T, class U, int V>
    struct SortedValue {
        bool operator<(const hkgpConvexHullImpl::SortedValue<T, float, V> &) const;
        T m_data;
        float m_value;
    };
    struct SortedTriangle : public hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Triangle *, float, 1> {
    };
    struct SortedVertex : public hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Vertex *, float, -1> {
    };
    struct SortedEdge : public hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Edge, float, -1> {
    };
    struct RadialSort {
        RadialSort(const hkVector4f &);
        bool operator()(const hkVector4f &, const hkVector4f &) const;
        const hkVector4f * m_origin;  // 0x0
    };
    struct Pair {
        Pair(const hkgpConvexHull *, const hkgpConvexHull *);
        Pair();
        unsigned __int64 getHash() const;
        unsigned int operator==(const hkgpConvexHullImpl::Pair &) const;
        const hkgpConvexHull * m_a;  // 0x0
        const hkgpConvexHull * m_b;  // 0x8
        unsigned __int64 m_aUid;  // 0x10
        unsigned __int64 m_bUid;  // 0x18
    };
    struct PositionAsSource {
        static const hkVector4f & get(const hkgpConvexHullImpl *, const hkgpConvexHullImpl::Vertex *);
    };
    struct PositionAsTransform {
        static hkVector4f get(const hkgpConvexHullImpl *, const hkgpConvexHullImpl::Vertex *);
    };
    typedef __int64 tDist;
    typedef hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Triangle *, float, 1> ?$SortedValue@PEAUTriangle@hkgpConvexHullImpl@@M$00;
    typedef hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Vertex *, float, -1> ?$SortedValue@PEAUVertex@hkgpConvexHullImpl@@M$0?0;
    typedef hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Edge, float, -1> ?$SortedValue@UEdge@hkgpConvexHullImpl@@M$0?0;
    typedef hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator> Mesh;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkgpConvexHullImpl();
    ~hkgpConvexHullImpl();
    void reset(bool);
    hkgpConvexHullImpl * clone() const;
    static hkVector4f negate(const hkVector4f &);
    void mustHaveIndex() const;
    void mustHaveMassProperties() const;
    void mushHaveDimension(int) const;
    static __int64 distanceToPlane(const hkgpConvexHullImpl::Vertex &, const hkgpConvexHullImpl::Plane &);
    static int orientation(const hkgpConvexHullImpl::Vertex &, const hkgpConvexHullImpl::Vertex &, const hkgpConvexHullImpl::Vertex &);
    static void makeVertex(const hkgpConvexHullImpl::Vertex &, hkgpConvexHullImpl::Vertex *);
    static bool makePlane(const hkgpConvexHullImpl::Vertex &, const hkgpConvexHullImpl::Vertex &, const hkgpConvexHullImpl::Vertex &, hkgpConvexHullImpl::Plane &);
    static bool makeTriangle(hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Triangle *);
    void removeTriangle(hkgpConvexHullImpl::Triangle *);
    static hkVector4f planeFromTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, bool);
    hkSimdFloat32 edgeLengthSquared(const hkgpConvexHullImpl::Triangle *, int) const;
    hkgpConvexHullImpl::Vertex transform(const hkVector4f &) const;
    hkVector4f transform(const hkgpConvexHullImpl::Vertex &) const;
    hkgpConvexHullImpl::Vertex transformChecked(const hkVector4f &, bool &) const;
    void projectOnMajorAxis(const hkVector4f &);
    void rebuildDomainParameters(const hkVector4f *, const int);
    void computeProjectionPlane(const hkVector4f *, int, hkVector4f &);
    int build(const hkVector4f *, const int, bool, const hkgpConvexHullImpl *);
    bool flushPending();
    hkgpConvexHullImpl::Triangle * locateBoundaryExhaustive(const hkgpConvexHullImpl::Vertex &) const;
    bool insert(const hkgpConvexHullImpl::Vertex &);
    hkgpConvexHullImpl::Triangle * makeFan(const hkgpConvexHullImpl::Edge &, hkgpConvexHullImpl::Vertex *);
    static hkgpConvexHullImpl::Edge nextHorizon(const hkgpConvexHullImpl::Edge &);
    void clearHorizon(const hkgpConvexHullImpl::Vertex &, const hkgpConvexHullImpl::Edge &, hkgpConvexHullImpl::Edge &);
    void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
    void getSupportingVertexUncached(const hkVector4f &, hkVector4f &) const;
    void getSupportingFace(const hkVector4f &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkVector4f &) const;
    bool isPointInside(const hkVector4f &, bool, float) const;
    bool clipLine(const hkVector4f &, const hkVector4f &, float &, float &, float) const;
    void buildIndices();
    void rebuildFromSources();
    hkResult simplify(const hkgpConvexHull::SimplifyConfig &);
    static void scaleAboutPlane(const hkVector4f &, const hkSimdFloat32 &, const hkVector4f &, hkVector4f &);
    static void scaleAboutPlane(const hkVector4f &, const hkSimdFloat32 &, hkMatrix4f &);
    hkSimdFloat32 maxDistance(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkVector4f &) const;
    void refitDomainFromSources();
    hkBool ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    bool decimateVertices(int, bool, bool);
    hkSimdFloat32 getEdgeLengths() const;
    static void translateInertia(const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, hkMatrix3f &);
    hkResult buildMassProperties();
    void generateVertexAdjacencyGraph(hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &) const;
    void generatePlanesPerVertex(hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &) const;
    hkSimdFloat32 getSpan(const hkVector4f &, hkSimdFloat32 &, hkSimdFloat32 &) const;
    void getOrientedBoundingBox(hkVector4f &, hkTransformf &) const;
    hkSimdFloat32 getOrientedRectangle(const hkVector4f &, hkVector4f &, hkTransformf &) const;
    static unsigned int g_uidGenerator;
    hkgpConvexHull::BuildConfig m_config;  // 0x0
    hkgpConvexHull * m_hull;  // 0x10
    hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator> m_mesh;  // 0x18
    hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator> m_pendings;  // 0x58
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;  // 0x68
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;  // 0x78
    hkVector4f m_centroids[2];  // 0x90
    hkAabb m_boundingBoxes[2];  // 0xb0
    hkVector4f m_projectionAxis;  // 0xf0
    hkVector4f m_projectionPlane;  // 0x100
    hkVector4f m_origin;  // 0x110
    hkVector4f m_scale;  // 0x120
    hkVector4f m_scaleInv;  // 0x130
    hkTransformf m_localTransform;  // 0x140
    hkVector4f m_inertia;  // 0x180
    hkMatrix3f m_inertiaMatrix;  // 0x190
    hkSimdFloat32 m_volume;  // 0x1c0
    hkSimdFloat32 m_surface;  // 0x1d0
    int m_dimensions;  // 0x1e0
    int m_pid;  // 0x1e4
    unsigned int m_uid;  // 0x1e8
    bool m_hasMassProperties;  // 0x1ec
    bool m_degeneratedMassProperties;  // 0x1ed
    bool m_hasIndexing;  // 0x1ee
};
