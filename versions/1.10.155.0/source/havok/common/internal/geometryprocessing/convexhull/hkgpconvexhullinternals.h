#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"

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
        int m_c[3];
        __int64 m_d;
        int m_index;
    };
    struct SplitPlane {
        bool operator<(const SplitPlane &) const;
        hkVector4f m_plane;
        hkSimdFloat32 m_width;
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vertex);
        __forceinline Vertex() : m_scratch(0), m_index(-1) {}

        __forceinline int compare(const Vertex &v) const {
            for (int i = 0; i < 3; ++i) {
                if (m_x[i] < v.m_x[i]) {
                    return -1;
                }
                if (m_x[i] > v.m_x[i]) {
                    return 1;
                }
            }
            return 0;
        }

        hkVector4f coordinateAsVector4() const;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex *> {
        struct SortByPlaneId {
            bool operator()(const Triangle *, const Triangle *) const;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        __forceinline Triangle() : m_pid(-1), m_index(-1) {}
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> tBase;
        __forceinline Edge() {}
        __forceinline Edge(Triangle *triangle, int index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(triangle, index) {}
        __forceinline Edge(unsigned __int64 uid) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(uid) {}
        const Plane &plane() const;
        bool samePlane() const;
    };
    template <class T>
    struct FanVolume {
        FanVolume(hkgpConvexHullImpl *);
        bool operator()(Edge);
        hkgpConvexHullImpl *m_hull;
        float m_volume;
    };
    struct FanIncrementAndCheck {
        FanIncrementAndCheck();
        bool operator()(Edge);
        bool m_visited;
    };
    template <class T, class U, int N>
    struct SortedValue {
        bool operator<(const SortedValue<T, float, N> &) const;
        T m_data;
        float m_value;
    };
    struct SortedTriangle : public SortedValue<Triangle *, float, 1> {
    };
    struct SortedVertex : public SortedValue<Vertex *, float, -1> {
    };
    struct SortedEdge : public SortedValue<Edge, float, -1> {
    };
    struct RadialSort {
        RadialSort(const hkVector4f &);
        bool operator()(const hkVector4f &, const hkVector4f &) const;
        const hkVector4f *m_origin;
    };
    struct Pair {
        Pair(const hkgpConvexHull *, const hkgpConvexHull *);
        Pair();
        unsigned __int64 getHash() const;
        unsigned int operator==(const Pair &) const;
        const hkgpConvexHull *m_a;
        const hkgpConvexHull *m_b;
        unsigned __int64 m_aUid;
        unsigned __int64 m_bUid;
    };
    struct PositionAsSource {
        static const hkVector4f &get(const hkgpConvexHullImpl *, const Vertex *);
    };
    struct PositionAsTransform {
        static hkVector4f get(const hkgpConvexHullImpl *, const Vertex *);
    };
    typedef __int64 tDist;
    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> Mesh;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkgpConvexHullImpl);
    hkgpConvexHullImpl();
    ~hkgpConvexHullImpl();
    void reset(bool);
    hkgpConvexHullImpl *clone() const;
    static hkVector4f negate(const hkVector4f &);
    void mustHaveIndex() const;
    void mustHaveMassProperties() const;
    void mushHaveDimension(int) const;
    static __int64 distanceToPlane(const Vertex &, const Plane &);
    static int orientation(const Vertex &, const Vertex &, const Vertex &);
    static void makeVertex(const Vertex &, Vertex *);
    static bool makePlane(const Vertex &, const Vertex &, const Vertex &, Plane &);
    static bool makeTriangle(Vertex *, Vertex *, Vertex *, Triangle *);
    void removeTriangle(Triangle *);
    static hkVector4f planeFromTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, bool);
    hkSimdFloat32 edgeLengthSquared(const Triangle *, int) const;
    Vertex transform(const hkVector4f &) const;
    hkVector4f transform(const Vertex &) const;
    Vertex transformChecked(const hkVector4f &, bool &) const;
    void projectOnMajorAxis(const hkVector4f &);
    void rebuildDomainParameters(const hkVector4f *, const int);
    void computeProjectionPlane(const hkVector4f *, int, hkVector4f &);
    int build(const hkVector4f *, const int, bool, const hkgpConvexHullImpl *);
    bool flushPending();
    Triangle *locateBoundaryExhaustive(const Vertex &) const;
    bool insert(const Vertex &);
    Triangle *makeFan(const Edge &, Vertex *);
    static Edge nextHorizon(const Edge &);
    void clearHorizon(const Vertex &, const Edge &, Edge &);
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
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> m_mesh;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};
