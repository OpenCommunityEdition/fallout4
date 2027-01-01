#pragma once
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkintvector.h"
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
        __forceinline Plane() : m_index(-1) {}
        int m_c[3];
        __int64 m_d;
        int m_index;
    };
    struct SplitPlane {
        bool operator<(const SplitPlane &other) const { return m_width < other.m_width; }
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

        __forceinline hkVector4f coordinateAsVector4() const {
            hkIntVector x;
            x.set(m_x[0], m_x[1], m_x[2], 0);
            hkVector4f v;
            x.convertS32ToF32(v);
            return v;
        }

        // Only the two axes of the projection
        friend bool operator==(const Vertex &a, const Vertex &b) { return a.m_x[0] == b.m_x[0] && a.m_x[1] == b.m_x[1]; }
        friend bool operator!=(const Vertex &a, const Vertex &b) { return !(a == b); }
        friend bool operator<(const Vertex &a, const Vertex &b) { return a.compare(b) < 0; }

        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex *> {
        struct SortByPlaneId {
            bool operator()(const Triangle *a, const Triangle *b) const { return a->m_plane.m_index < b->m_plane.m_index; }
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        __forceinline Triangle() : m_index(-1) {}
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> tBase;
        __forceinline Edge() {}
        __forceinline Edge(Triangle *triangle, int index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(triangle, index) {}
        __forceinline Edge(unsigned __int64 uid) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(uid) {}
        __forceinline const Plane &plane() const { return this->triangle()->m_plane; }
        __forceinline bool samePlane() const { return plane().m_index == this->link().plane().m_index; }
    };
    template <class T>
    struct FanVolume {
        __forceinline FanVolume(hkgpConvexHullImpl *hull) : m_hull(hull), m_volume(0) {}
        bool operator()(Edge e) {
            const hkgpConvexHullImpl *hull = m_hull;
            const hkVector4f x = T::get(hull, e.end());
            const hkVector4f a = T::get(hull, e.start());
            const hkVector4f b = T::get(hull, e.apex());
            const hkVector4f c = T::get(hull, e.link().apex());
            hkMatrix3f m;
            m.getColumn(0).setSub(a, x);
            m.getColumn(1).setSub(b, x);
            m.getColumn(2).setSub(c, x);
            m_volume += m.getDeterminant().getReal();
            return true;
        }

        hkgpConvexHullImpl *m_hull;
        float m_volume;
    };
    struct FanIncrementAndCheck {
        __forceinline FanIncrementAndCheck() : m_visited(false) {}
        bool operator()(Edge e) {
            if ((e.end()->m_scratch += 1) > 1) {
                m_visited = true;
            }
            return true;
        }

        bool m_visited;
    };
    template <class T, class U, int N>
    struct SortedValue {
        bool operator<(const SortedValue<T, float, N> &other) const { return (m_value - other.m_value) * N > 0; }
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
        static const hkVector4f &get(const hkgpConvexHullImpl *hull, const Vertex *v) { return v->m_source; }
    };
    struct PositionAsTransform {
        static hkVector4f get(const hkgpConvexHullImpl *hull, const Vertex *v) { return hull->transform(*v); }
    };
    typedef __int64 tDist;
    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> Mesh;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkgpConvexHullImpl);
    hkgpConvexHullImpl();
    ~hkgpConvexHullImpl();
    void reset(bool);
    hkgpConvexHullImpl *clone() const;
    static __forceinline hkVector4f negate(const hkVector4f &v) {
        hkVector4f n;
        n.setNeg<4>(v);
        return n;
    }

    void mustHaveIndex() const;
    void mustHaveMassProperties() const;
    void mushHaveDimension(int) const;
    template <class T> static __forceinline T mul_32x32(int a, int b) { return static_cast<T>(a) * static_cast<T>(b); }
    static __forceinline __int64 distanceToPlane(const Vertex &v, const Plane &p) {
        return mul_32x32<__int64>(v.m_x[0], p.m_c[0]) + mul_32x32<__int64>(v.m_x[1], p.m_c[1]) + mul_32x32<__int64>(v.m_x[2], p.m_c[2]) + p.m_d;
    }

    static __forceinline int orientation(const Vertex &a, const Vertex &b, const Vertex &c) {
        return (b.m_x[0] - a.m_x[0]) * (c.m_x[1] - a.m_x[1]) - (b.m_x[1] - a.m_x[1]) * (c.m_x[0] - a.m_x[0]);
    }

    static void makeVertex(const Vertex &source, Vertex *v) {
        *v = source;
        v->m_refs = 0;
    }

    static bool makePlane(const Vertex &a, const Vertex &b, const Vertex &c, Plane &plane) {
        const int ab[] = {b.m_x[0] - a.m_x[0], b.m_x[1] - a.m_x[1], b.m_x[2] - a.m_x[2]};
        const int ac[] = {c.m_x[0] - a.m_x[0], c.m_x[1] - a.m_x[1], c.m_x[2] - a.m_x[2]};
        plane.m_c[0] = ab[1] * ac[2] - ab[2] * ac[1];
        plane.m_c[1] = ab[2] * ac[0] - ab[0] * ac[2];
        plane.m_c[2] = ab[0] * ac[1] - ab[1] * ac[0];
        plane.m_d = 0;
        if (plane.m_c[0] | plane.m_c[1] | plane.m_c[2]) {
            plane.m_d = -distanceToPlane(a, plane);
            return true;
        }
        return false;
    }

    static bool makeTriangle(Vertex *a, Vertex *b, Vertex *c, Triangle *t) {
        t->vertex(0) = a;
        t->vertex(1) = b;
        t->vertex(2) = c;
        t->m_pid = 0;
        t->m_index = -1;
        a->m_refs++;
        b->m_refs++;
        c->m_refs++;
        return makePlane(*a, *b, *c, t->m_plane);
    }

    void removeTriangle(Triangle *t) {
        for (int i = 0; i < 3; ++i) {
            if (--t->vertex(i)->m_refs == 0) {
                m_mesh.m_vertices.release(t->vertex(i));
            }
        }
        m_mesh.m_triangles.release(t);
    }

    static hkVector4f planeFromTriangle(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, bool normalize) {
        hkVector4f ab;
        hkVector4f ac;
        ab.setSub(b, a);
        ac.setSub(c, a);
        hkVector4f plane;
        plane.setCross(ab, ac);
        if (normalize) {
            plane.normalizeIfNotZero<3>();
        }
        plane.setW(-plane.dot<3>(a));
        return plane;
    }

    template <class T>
    hkVector4f planeFromTriangle(const Triangle *t, bool normalize) const {
        return planeFromTriangle(T::get(this, t->vertex(0)), T::get(this, t->vertex(1)), T::get(this, t->vertex(2)), normalize);
    }

    hkSimdFloat32 edgeLengthSquared(const Triangle *t, int i) const {
        hkVector4f edge;
        edge.setSub(t->vertex(i)->m_source, t->vertex((i + 1) % 3)->m_source);
        return edge.lengthSquared<3>();
    }

    Vertex transform(const hkVector4f &) const;
    __forceinline hkVector4f transform(const Vertex &v) const {
        hkVector4f x = v.coordinateAsVector4();
        x.setXYZ_0(x);
        x.mul(m_scaleInv);
        x.add(m_origin);
        return x;
    }

    Vertex transformChecked(const hkVector4f &, bool &) const;
    template <int I, int J>
    void swapCoordinates() {
        for (int i = 0; i < m_pendings.getSize(); ++i) {
            hkAlgorithm::swap(m_pendings[i].m_x[I], m_pendings[i].m_x[J]);
        }
    }

    // The largest axis of the projection becomes the third one.
    void projectOnMajorAxis(const hkVector4f &axis) {
        switch (axis.getIndexOfMaxAbsComponent<3>()) {
            case 0:
                swapCoordinates<0, 2>();
                break;
            case 1:
                swapCoordinates<1, 2>();
                break;
        }
    }

    void rebuildDomainParameters(const hkVector4f *, const int);
    void computeProjectionPlane(const hkVector4f *, int, hkVector4f &);
    int build(const hkVector4f *, const int, bool, const hkgpConvexHullImpl *);
    bool flushPending();
    Triangle *locateBoundaryExhaustive(const Vertex &v) const {
        for (Triangle *t = m_mesh.m_triangles.getFirst(); t; t = t->next()) {
            if (distanceToPlane(v, t->m_plane) > 0) {
                return t;
            }
        }
        return 0;
    }

    bool insert(const Vertex &);
    Triangle *makeFan(const Edge &, Vertex *);
    static Edge nextHorizon(const Edge &e) {
        Edge next = e.next();
        while (next.link().isValid()) {
            next = next.link().next();
        }
        return next;
    }

    void clearHorizon(const Vertex &, const Edge &, Edge &);
    void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
    void getSupportingVertexUncached(const hkVector4f &direction, hkVector4f &vertex) const {
        const Vertex *best = m_mesh.m_vertices.getFirst();
        hkSimdFloat32 bestDot = best->m_source.dot<3>(direction);
        for (const Vertex *v = best->next(); v; v = v->next()) {
            const hkSimdFloat32 dot = v->m_source.dot<3>(direction);
            if (dot > bestDot) {
                best = v;
                bestDot = dot;
            }
        }
        vertex = best->m_source;
    }

    template <class T>
    void getNearestVertex(const hkVector4f &point, hkVector4f &vertex) const {
        hkSimdFloat32 best = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        vertex = point;
        for (const Vertex *v = m_mesh.m_vertices.getFirst(); v; v = v->next()) {
            const hkVector4f x = T::get(this, v);
            const hkSimdFloat32 distance = point.distanceToSquared(x);
            if (distance < best) {
                best = distance;
                vertex = x;
            }
        }
    }

    template <class T>
    void getFarthestVertex(const hkVector4f &point, hkVector4f &vertex) const {
        hkSimdFloat32 best = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        vertex = point;
        for (const Vertex *v = m_mesh.m_vertices.getFirst(); v; v = v->next()) {
            const hkVector4f x = T::get(this, v);
            const hkSimdFloat32 distance = point.distanceToSquared(x);
            if (distance > best) {
                best = distance;
                vertex = x;
            }
        }
    }

    void getSupportingFace(const hkVector4f &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkVector4f &) const;
    bool isPointInside(const hkVector4f &, bool, float) const;
    bool clipLine(const hkVector4f &, const hkVector4f &, float &, float &, float) const;
    template <class T>
    void fetchWorldPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &positions) const {
        hkVector4f *p = positions.expandBy(m_mesh.m_vertices.getSize());
        for (const Vertex *v = m_mesh.m_vertices.getFirst(); v; v = v->next()) {
            *p++ = T::get(this, v);
        }
    }

    void buildIndices() { buildIndices<PositionAsTransform>(); }
    template <class T> void buildIndices();
    void rebuildFromSources();
    hkResult simplify(const hkgpConvexHull::SimplifyConfig &);
    static void scaleAboutPlane(const hkVector4f &plane, const hkSimdFloat32 &scale, const hkVector4f &x, hkVector4f &out) {
        const hkSimdFloat32 distance = plane.dot4xyz1(x);
        out.setSubMul(x, plane, distance);
        out.addMul(distance * scale, plane);
    }

    static void scaleAboutPlane(const hkVector4f &, const hkSimdFloat32 &, hkMatrix4f &);
    hkSimdFloat32 maxDistance(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkVector4f &) const;
    void refitDomainFromSources();
    hkBool ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    bool decimateVertices(int, bool, bool);
    hkSimdFloat32 getEdgeLengths() const;
    static void translateInertia(const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, hkMatrix3f &);
    hkResult buildMassProperties() { return buildMassProperties<PositionAsTransform>(); }
    template <class T> hkResult buildMassProperties();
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
