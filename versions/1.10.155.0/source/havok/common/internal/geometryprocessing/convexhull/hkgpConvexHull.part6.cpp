#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141822720
// hkgpConvexHullImpl::splitByPlane<hkgpConvexHullImpl::PositionAsSource>   hkgpconvexhullinternals.h:2297
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141822730 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f

extern const char DAT_142dcb448[];
extern const char DAT_142dcb200[];

class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject {
public:
    enum Side { ON_PLANE, POSITIVE, NEGATIVE, CROSSING, INVALID };
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
    struct IUserObject;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
    hkgpConvexHull();
    virtual ~hkgpConvexHull();
};

class hkgpConvexHullImpl {
public:
    struct PositionAsSource {};
    struct Vertex {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUint64 m_links[3];
    };
    template<class T> struct List {
        void* m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;
    };
    struct Mesh : hkReferencedObject {
        List<Vertex> m_vertices;
        List<Triangle> m_triangles;
    };

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
    char padBeforeProjectionPlane[168];
    hkVector4f m_projectionPlane;
    char padBeforeDimensions[208];
    int m_dimensions;

    int build(const hkVector4f* points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl* domain);
    template<class Source>
    hkgpConvexHull::Side splitByPlane(const hkVector4f& plane, hkgpConvexHull** pos,
                                     hkgpConvexHull** neg, float thickness) const;
};

// src: PC_PDB_2019 0x141822730
template<>
hkgpConvexHull::Side hkgpConvexHullImpl::splitByPlane<hkgpConvexHullImpl::PositionAsSource>(
    const hkVector4f& plane, hkgpConvexHull** pos, hkgpConvexHull** neg, float thickness) const
{
    if (pos) *pos = 0;
    if (neg) *neg = 0;

    switch (m_dimensions) {
    case 2: {
        int numNeg = 0, numPos = 0;
        for (Vertex* v = m_mesh.m_vertices.m_used; v; v = v->m_next) {
            const hkSimdFloat32 distance = plane.dot4xyz1(v->m_source);
            distance.store<1>(&v->m_scratch);
            hkSimdFloat32 magnitude;
            magnitude.setAbs(distance);
            if (magnitude.isLessEqual(hkSimdFloat32::fromFloat(thickness)))
                v->m_scratch = 0;
            else if (v->m_scratch < 0)
                ++numNeg;
            else
                ++numPos;
        }
        if (!numNeg) {
            if (!numPos) return hkgpConvexHull::ON_PLANE;
            return hkgpConvexHull::POSITIVE;
        }
        if (!numPos)
            return hkgpConvexHull::NEGATIVE;

        hkArray<hkVector4f> sides[2];
        // Start with the closing edge of the polygon.
        Vertex* prev = m_mesh.m_vertices.m_used;
        if (prev) {
            while (prev->m_next)
                prev = prev->m_next;
            for (Vertex* v = m_mesh.m_vertices.m_used; v; prev = v, v = v->m_next) {
                const hkVector4f point = v->m_source;
                if (prev->m_scratch * v->m_scratch < 0) {
                    hkSimdFloat32 alpha;
                    alpha.setFromFloat(prev->m_scratch / (prev->m_scratch - v->m_scratch));
                    hkVector4f split;
                    split.setInterpolate(prev->m_source, point, alpha);
                    sides[0].pushBack(split);
                    sides[1].pushBack(split);
                }
                if (v->m_scratch <= 0) sides[0].pushBack(point);
                if (v->m_scratch >= 0) sides[1].pushBack(point);
            }
        }
        if (neg) {
            *neg = new hkgpConvexHull;
            (*neg)->m_data->m_config = m_config;
            (*neg)->m_data->m_projectionPlane = m_projectionPlane;
            if ((*neg)->m_data->build(sides[0].begin(), sides[0].getSize(), true, this) != m_dimensions) {
                delete *neg;
                *neg = 0;
            }
        }
        if (pos) {
            *pos = new hkgpConvexHull;
            (*pos)->m_data->m_config = m_config;
            (*pos)->m_data->m_projectionPlane = m_projectionPlane;
            if ((*pos)->m_data->build(sides[1].begin(), sides[1].getSize(), true, this) != m_dimensions) {
                delete *pos;
                *pos = 0;
            }
        }
        return hkgpConvexHull::CROSSING;
    }
    case 3: {
        hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(thickness);
        hkSimdFloat32 low;
        low.setZero();
        hkSimdFloat32 high = hkSimdFloat32::convert(_mm_setzero_ps());
        int numNeg = 0, numPos = 0;
        for (Vertex* v = m_mesh.m_vertices.m_used; v; v = v->m_next) {
            const hkSimdFloat32 distance = plane.dot4xyz1(v->m_source);
            if (!v->m_prev) {
                low = distance;
                high = distance;
            } else {
                low.setMin(distance, low);
                high.setMax(distance, high);
            }
            hkSimdFloat32 magnitude;
            magnitude.setAbs(distance);
            if (magnitude.isLess(tolerance)) {
                v->m_scratch = 0;
            } else {
                v->m_scratch = distance.getReal();
                if (distance.isGreaterZero())
                    ++numPos;
                else
                    ++numNeg;
            }
        }
        if (numPos && numNeg) {
            hkArray<hkVector4f> posv, negv;
            hkSimdFloat32 loAbs, hiAbs, nearest;
            loAbs.setAbs(low);
            hiAbs.setAbs(high);
            nearest.setMin(loAbs, hiAbs);
            if (nearest.isLessEqual(tolerance) | (high - low).isLessEqual(tolerance)) {
                const hkSimdFloat32 mid = (low + high) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
                return mid.isLessZero() ? hkgpConvexHull::NEGATIVE : hkgpConvexHull::POSITIVE;
            }
            posv.reserve(numPos + m_mesh.m_vertices.m_numUsed / 4);
            negv.reserve(numNeg + m_mesh.m_vertices.m_numUsed / 4);
            for (Vertex* v = m_mesh.m_vertices.m_used; v; v = v->m_next) {
                if (v->m_scratch == 0) {
                    posv.pushBack(v->m_source);
                    negv.pushBack(v->m_source);
                } else if (v->m_scratch > 0) {
                    posv.pushBack(v->m_source);
                } else {
                    negv.pushBack(v->m_source);
                }
            }
            // Traverse each crossing edge from its positive endpoint.
            for (Triangle* t = m_mesh.m_triangles.m_used; t; t = t->m_next) {
                for (int i = 0; i < 3; ++i) {
                    Vertex* a = t->m_vertices[i];
                    if (a->m_scratch > 0) {
                        // Two bits per corner select the next vertex in cyclic order.
                        Vertex* b = t->m_vertices[(9LL >> (i << 1)) & 3];
                        if (b->m_scratch * a->m_scratch < 0) {
                            const hkVector4f start = a->m_source;
                            const hkVector4f end = b->m_source;
                            hkSimdFloat32 alpha;
                            alpha.setFromFloat(a->m_scratch / (a->m_scratch - b->m_scratch));
                            hkVector4f split;
                            split.setInterpolate(start, end, alpha);
                            posv.pushBack(split);
                            negv.pushBack(split);
                        }
                    }
                }
            }
            if (pos) {
                *pos = new hkgpConvexHull;
                (*pos)->m_data->m_config = m_config;
            }
            if (neg) {
                *neg = new hkgpConvexHull;
                (*neg)->m_data->m_config = m_config;
            }
            const bool posOK = pos &&
                (*pos)->m_data->build(posv.begin(), posv.getSize(), false, this) == m_dimensions;
            const bool negOK = neg &&
                (*neg)->m_data->build(negv.begin(), negv.getSize(), false, this) == m_dimensions;
            if (!posOK && pos) {
                delete *pos;
                *pos = 0;
            }
            if (!negOK && neg) {
                delete *neg;
                *neg = 0;
            }
            return hkgpConvexHull::CROSSING;
        }
        if (numNeg > numPos)
            return hkgpConvexHull::NEGATIVE;
        if (numPos) return hkgpConvexHull::POSITIVE;
        return hkgpConvexHull::ON_PLANE;
    }
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << DAT_142dcb448;
        if (hkError::messageError(0x3a86e3ef, assertBuf, DAT_142dcb200, 2426))
            __debugbreak();
        return hkgpConvexHull::INVALID;
    }
    }
}
}   // namespace f4m_141822730
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141828540
// hkgpConvexHullImpl::decimateVertices   hkgpconvexhullinternals.h:1572
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141828550 {
// F4Decomp nm_cc60df91a5b24dd39f02, rechecked on 2026-12-12.2.
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char DAT_142dcb368[], DAT_142dcb390[], DAT_142dcb3a8[];
extern const char DAT_142dcb200[]; // source file name used by the warnings
int __cdecl hkError_messageWarning(int id, const char *description, const char *file, int line);

namespace hkAlgorithm
{
template <typename T> class less
{
  public:
    __forceinline hkBool32 operator()(const T &a, const T &b) const { return a < b; }
};
template <typename T, typename L> void quickSortRecursive(T *pArr, int d, int h, L cmpLess);
template <typename T, typename L> inline void quickSort(T *pArr, int numElements, L cmpLess)
{
    if (numElements > 1)
    {
        quickSortRecursive(pArr, 0, numElements - 1, cmpLess);
    }
}
template <typename T> inline void quickSort(T *pArr, int numElements) { quickSort(pArr, numElements, less<T>()); }
} // namespace hkAlgorithm

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };
    __forceinline hkGeometry() {}
    virtual ~hkGeometry();
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkStridedVertices
{
    __forceinline hkStridedVertices(const hkArray<hkVector4f, hkContainerHeapAllocator> &v)
    {
        m_vertices = reinterpret_cast<const float *>(v.begin());
        m_numVertices = v.getSize();
        m_striding = sizeof(hkVector4f);
    }
    const float *m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull
{
  public:
    enum Inputs
    {
        INTERNAL_VERTICES = 0
    };
    struct BuildConfig
    {
        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };
    int getDimensions() const;
    int getNumVertices() const;
    BuildConfig &getConfiguration();
    const hkVector4f &getProjectionPlane() const;
    void generateGeometry(Inputs inputs, hkGeometry &geometry, int materialBase, bool b) const;
    int build(const hkStridedVertices &vertices, const BuildConfig &config);
    int buildPlanar(const hkStridedVertices &vertices, const hkVector4f &plane, const BuildConfig &config);
};

extern const __m128 DAT_142dcb490;
extern const float DAT_142c68f04, DAT_142d34dc8, DAT_142c89518, DAT_142cbf224, DAT_142c48d60;
struct hkgpCgo
{
    struct Tracker;
    struct IProgress;
    struct ClusterData;
    struct Config
    {
        __forceinline Config()
        {
            m_semantic = 0;
            m_combinator = 0;
            _mm_store_ps(&m_maxAngle, DAT_142dcb490);
            m_updateThreshold = 0;
            m_degenerateTolerance = DAT_142c68f04;
            m_inverseOrientation = false;
            m_proportionalShrinking = false;
            m_multiPass = false;
            m_multiThreaded = true;
            m_protectNakedBoundaries = false;
            m_protectMaterialBoundaries = false;
            m_decimateComponents = false;
            m_tracker = nullptr;
            m_minDistance = DAT_142d34dc8;
            m_minConvergence = DAT_142c89518;
            m_maxDistance = DAT_142cbf224;
            m_project = true;
            m_buildClusters = true;
            m_useAccumulatedError = false;
            m_useLegacySolver = false;
        }
        int m_semantic;
        int m_combinator;
        float m_maxDistance;
        float m_maxShrink;
        __declspec(align(16)) float m_maxAngle;
        float m_minEdgeRatio, m_maxAngleDrift, m_weldDistance;
        float m_updateThreshold;
        float m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
        hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
        Tracker *m_tracker;
        int m_solverAccuracy;
        float m_minDistance;
        float m_minConvergence;
        hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
    };
    static_assert(sizeof(Config) == 80, "optimizer config");
    static void optimize(const Config &config, hkGeometry &geometry, IProgress *progress,
                         hkArray<ClusterData, hkContainerHeapAllocator> *clusters);
};

class hkgpConvexHullImpl
{
  public:
    struct PositionAsTransform
    {
    };
    struct WorldPosition;

    struct Vertex;
    struct VertexBlock;

    struct Vertex
    {
        Vertex *m_next;
        Vertex *m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    static_assert(sizeof(Vertex) == 64, "hull vertex");
    struct PooledVertex : Vertex
    {
        VertexBlock *m_block;
    };

    struct VertexBlock
    {
        char m_items[0xa08];
        VertexBlock *m_prev;
        VertexBlock *m_next;
        int m_used;
    };

    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;
    };
    struct Triangle
    {
        Triangle *m_next;
        Triangle *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    static_assert(sizeof(Triangle) == 104, "hull face");

    struct Edge
    {
        __forceinline Edge() {}
        __forceinline Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
        __forceinline Vertex *start() const { return m_triangle->m_vertices[m_index]; }
        __forceinline Vertex *end() const { return m_triangle->m_vertices[(9 >> (unsigned(m_index) * 2)) & 3]; }
        __forceinline Vertex *apex() const { return m_triangle->m_vertices[(0x12 >> (unsigned(m_index) * 2)) & 3]; }
        __forceinline Edge next() const { return Edge(m_triangle, (9 >> (unsigned(m_index) * 2)) & 3); }
        __forceinline Edge prev() const { return Edge(m_triangle, (0x12 >> (unsigned(m_index) * 2)) & 3); }
        __forceinline Edge link() const
        {
            const hkUlong l = m_triangle->m_links[m_index];
            Edge r;
            r.m_index = int(l) & 3;
            r.m_triangle = reinterpret_cast<Triangle *>(l & ~hkUlong(3));
            return r;
        }
        __forceinline bool isValid() const { return m_triangle != nullptr; }
        __forceinline bool operator!=(const Edge &o) const
        {
            return (hkUlong(m_triangle) + unsigned(m_index)) != (hkUlong(o.m_triangle) + unsigned(o.m_index));
        }
        Triangle *m_triangle;
        int m_index;
    };

    struct SortedEdge
    {
        __forceinline bool operator<(const SortedEdge &o) const { return m_volume < o.m_volume; }
        Edge m_edge;
        float m_volume;
    };

    struct VertexIterator
    {
        __forceinline VertexIterator(Vertex *v) : m_item(v) {}
        __forceinline operator const void *() const { return m_item ? this : nullptr; }
        __forceinline void next()
        {
            if (m_item)
                m_item = m_item->m_next;
        }
        Vertex *m_item;
    };

    struct VertexPool
    {
        void hkgpAbstractMeshDefinitions_List_release(Vertex *v);
        __forceinline void release(Vertex *v)
        {
            Vertex *next = v->m_next;
            Vertex *prev = v->m_prev;
            if (next)
                next->m_prev = prev;
            if (prev)
                prev->m_next = next;
            else
                m_used = next;
            --m_size;
            VertexBlock *block = static_cast<PooledVertex *>(v)->m_block;
            if (--block->m_used == 0)
            {
                if (block->m_prev)
                    block->m_prev->m_next = block->m_next;
                else
                    m_blocks = block->m_next;
                if (block->m_next)
                    block->m_next->m_prev = block->m_prev;
                hkContainerHeapAllocator().get(this).blockFree(block, sizeof(VertexBlock));
            }
        }
        VertexBlock *m_blocks;
        Vertex *m_used;
        int m_size;
    };

    struct TrianglePool
    {
        void *m_blocks;
        Triangle *m_used;
        int m_size;
    };

    struct Mesh
    {
        void *m_a;
        void *m_b;
        VertexPool m_vertices;
        TrianglePool m_triangles;
    };

    bool decimateVertices(int numVerticesToKeep, bool containment, bool useCgo);
    int build(const hkVector4f *points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl *domain);
    hkBool ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator> &sources);
    template <typename T> void buildIndices();
    template <typename T> hkResult buildMassProperties();
    void refitDomainFromSources();

    __forceinline void getVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &out) const
    {
        hkVector4f *p = out.expandBy(m_mesh.m_vertices.m_size);
        for (const Vertex *v = m_mesh.m_vertices.m_used; v; v = v->m_next)
        {
            *p++ = v->m_source;
        }
    }

    __forceinline float computeVolume(const Edge &e) const;
    __forceinline void decimate3D(int &numVerticesToKeep, bool containment, bool &result,
                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources);
    __forceinline void decimate2D(int &numVerticesToKeep, bool containment, bool &result,
                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources);

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    Mesh m_mesh;
    __declspec(align(16)) char m_pad0[0x110 - 0x60];
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    char m_pad1[0x1e0 - 0x140];
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

struct hkgpConvexHullImpl::WorldPosition
{
    __forceinline WorldPosition(const hkVector4f &s, const hkVector4f &o) : m_scale(s), m_origin(o) {}
    static __forceinline void getInts(const Vertex *v, hkIntVector &q) { q.set(v->m_x[0], v->m_x[1], v->m_x[2], 0); }
    static __forceinline void getInts(const int *x, hkIntVector &q) { q.set(x[0], x[1], x[2], 0); }
    static __forceinline hkIntVector ints(const Vertex *v)
    {
        hkIntVector iv;
        iv.set(v->m_x[0], v->m_x[1], v->m_x[2], 0);
        return iv;
    }
    __forceinline void convert(hkIntVector iv, hkVector4f &out) const
    {
        hkVector4f f;
        iv.convertS32ToF32(f);
        f.zeroComponent<3>();
        out.setAddMul(m_origin, f, m_scale);
    }
    __forceinline void get(const Vertex *v, hkVector4f &out) const
    {
        const hkIntVector iv = ints(v);
        convert(iv, out);
    }
    __forceinline hkVector4f at(const hkIntVector &iv) const
    {
        hkVector4f r;
        convert(iv, r);
        return r;
    }
    const hkVector4f &m_scale;
    const hkVector4f &m_origin;
};

__forceinline float hkgpConvexHullImpl::computeVolume(const Edge &e) const
{
    const Vertex *v0 = e.end();
    const Vertex *v1 = e.start();
    const WorldPosition transform(m_scaleInv, m_origin);
    hkVector4f o0;
    transform.get(v0, o0);
    hkIntVector q1;
    transform.getInts(v1, q1);
    hkIntVector q2;
    transform.getInts(e.apex()->m_x, q2);
    hkIntVector q3;
    transform.getInts(e.link().apex(), q3);
    hkVector4f d1;
    d1.setSub(transform.at(q1), o0);
    hkVector4f d2;
    d2.setSub(transform.at(q2), o0);
    hkVector4f d3;
    d3.setSub(transform.at(q3), o0);
    hkMatrix3f m;
    m.setCols(d1, d2, d3);
    const hkSimdFloat32 det = m.getDeterminant();
    return det.getReal();
}

__forceinline void hkgpConvexHullImpl::decimate3D(int &numVerticesToKeep, bool containment, bool &result,
                                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources)
{
    if (numVerticesToKeep < 4)
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << DAT_142dcb368 << numVerticesToKeep << DAT_142dcb390;
            hkError_messageWarning(0xc25bdde6, assertBuf, DAT_142dcb200, 0x659);
        }
        numVerticesToKeep = 4;
    }
    if (m_mesh.m_vertices.m_size > numVerticesToKeep)
    {
        const bool hasIndexing = m_hasIndexing;
        hkArray<hkVector4f, hkContainerHeapAllocator> backupVertices;
        const bool hasMassProperties = m_hasMassProperties;
        const hkResult r0 = backupVertices.reserve(m_mesh.m_vertices.m_size);
        hkArray<SortedEdge, hkContainerHeapAllocator> edges;
        const hkResult r1 = edges.reserveExactly(m_mesh.m_vertices.m_size);
        while (m_mesh.m_vertices.m_size > numVerticesToKeep)
        {
            backupVertices.clear();
            getVertexPositions(backupVertices);
            edges.clear();
            for (Vertex *v = m_mesh.m_vertices.m_used; v; v = v->m_next)
            {
                v->m_scratch = 0.0f;
            }
            for (Triangle *t = m_mesh.m_triangles.m_used; t; t = t->m_next)
            {
                for (int i = 0; i < 3; ++i)
                {
                    Edge e(t, i);
                    if (e.start()->m_scratch == 0.0f)
                    {
                        float volume = 0.0f;
                        Edge it;
                        it = Edge(e.m_triangle, e.m_index);
                        do
                        {
                            volume += computeVolume(it);
                            it = it.prev().link();
                        } while (it.isValid() && it != e);
                        if (!it.isValid())
                        {
                            it = e.link().next();
                            while (it.isValid())
                            {
                                volume += computeVolume(it);
                                it = it.link().next();
                            }
                        }
                        SortedEdge &sorted = edges.expandOne();
                        sorted.m_edge = e;
                        sorted.m_volume = volume;
                        e.start()->m_scratch = 1.0f;
                    }
                }
            }
            for (Vertex *v = m_mesh.m_vertices.m_used; v; v = v->m_next)
            {
                v->m_scratch = 0.0f;
            }
            hkAlgorithm::quickSort(edges.begin(), edges.getSize());
            const int numToRemove = m_mesh.m_vertices.m_size - numVerticesToKeep;
            int numRemoved;
            for (numRemoved = 0; numRemoved < numToRemove; ++numRemoved)
            {
                edges[numRemoved].m_edge.start()->m_scratch += 1.0f;
                const Edge e(edges[numRemoved].m_edge.m_triangle, edges[numRemoved].m_edge.m_index);
                Edge it;
                it = Edge(e.m_triangle, e.m_index);
                bool shared = false;
                do
                {
                    Vertex *v = it.end();
                    v->m_scratch += 1.0f;
                    if (v->m_scratch > 1.0f)
                        shared = true;
                    it = it.prev().link();
                } while (it.isValid() && it != e);
                if (!it.isValid())
                {
                    it = e.link().next();
                    while (it.isValid())
                    {
                        Vertex *v = it.end();
                        v->m_scratch += 1.0f;
                        if (v->m_scratch > 1.0f)
                            shared = true;
                        it = it.link().next();
                    }
                }
                if (shared)
                {
                    break;
                }
            }
            for (int j = 0; j < numRemoved; ++j)
            {
                m_mesh.m_vertices.release((edges.begin()[j]).m_edge.start());
            }
            hkArray<hkVector4f, hkContainerHeapAllocator> vertices;
            getVertexPositions(vertices);
            if (build(vertices.begin(), vertices.getSize(), false, nullptr) == -1)
            {
                build(backupVertices.begin(), backupVertices.getSize(), false, nullptr);
                result = false;
                break;
            }
        }
        if (result && containment)
        {
            buildIndices<PositionAsTransform>();
            ensureContainment(sources);
        }
        if (hasIndexing)
        {
            buildIndices<PositionAsTransform>();
        }
        if (hasMassProperties)
        {
            buildMassProperties<PositionAsTransform>();
        }
    }
}

__forceinline void hkgpConvexHullImpl::decimate2D(int &numVerticesToKeep, bool containment, bool &result,
                                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources)
{
    if (numVerticesToKeep < 3)
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << DAT_142dcb368 << numVerticesToKeep << DAT_142dcb3a8;
            hkError_messageWarning(0xc25bdde7, assertBuf, DAT_142dcb200, 0x6ab);
        }
        numVerticesToKeep = 3;
    }
    if (m_mesh.m_vertices.m_size > numVerticesToKeep)
    {
        const bool hasMassProperties = m_hasMassProperties;
        const bool hasIndexing = m_hasIndexing;
        hkArray<Vertex *, hkContainerHeapAllocator> vertices;
        do
        {
            hkSimdFloat32 minArea = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            int best = -1;
            for (VertexIterator it(m_mesh.m_vertices.m_used); it; it.next())
            {
                vertices.pushBack(it.m_item);
            }
            const int n = vertices.getSize();
            for (int i = 0, j = n - 1, k = n - 2; i < vertices.getSize(); k = j, j = i, ++i)
            {
                const hkVector4f &a = vertices.begin()[k]->m_source;
                hkVector4f e0;
                e0.setSub(vertices[j]->m_source, a);
                hkVector4f e1;
                e1.setSub(vertices[i]->m_source, a);
                hkVector4f normal;
                normal.setCross(e0, e1);
                const hkSimdFloat32 area = normal.length<3>();
                if (area.isLess(minArea))
                {
                    minArea = area;
                    best = j;
                }
            }
            m_mesh.m_vertices.hkgpAbstractMeshDefinitions_List_release(vertices[best]);
            vertices.clear();
        } while (m_mesh.m_vertices.m_size > numVerticesToKeep);
        refitDomainFromSources();
        if (result && containment)
        {
            ensureContainment(sources);
        }
        if (hasIndexing)
        {
            buildIndices<PositionAsTransform>();
        }
        if (hasMassProperties)
        {
            buildMassProperties<PositionAsTransform>();
        }
    }
}

// src: PC_PDB_2019 0x141828550
bool hkgpConvexHullImpl::decimateVertices(int numVerticesToKeep, bool containment, bool useCgo)
{
    if (useCgo)
    {
        hkgpConvexHull *current = m_hull;
        const bool hasIndexing = m_hasIndexing;
        const bool hasMassProperties = m_hasMassProperties;
        const int dimensions = current->getDimensions();
        if (current->getNumVertices() > numVerticesToKeep)
        {
            if (dimensions >= 2)
            {
                hkGeometry geometry;
                current->generateGeometry(hkgpConvexHull::INTERNAL_VERTICES, geometry, 0, false);
                hkgpCgo::Config cgoConfig;
                cgoConfig.m_maxVertices = numVerticesToKeep;
                if (containment)
                {
                    cgoConfig.m_maxShrink = 0.0f;
                }
                else
                {
                    cgoConfig.m_maxShrink = DAT_142c48d60;
                }
                cgoConfig.m_solverAccuracy = 0x40;
                hkgpCgo::optimize(cgoConfig, geometry, nullptr, nullptr);
                hkgpConvexHull *hull = m_hull;
                const hkgpConvexHull::BuildConfig &original = hull->getConfiguration();
                hkgpConvexHull::BuildConfig hullConfig;
                memcpy(&hullConfig, &original, 4);
                memcpy(&hullConfig.m_minCosAngle, &original.m_minCosAngle, 4);
                hkUint32 flags;
                memcpy(&flags, &original.m_setSourceIndices, 4);
                memcpy(&hullConfig.m_internalInputs, &original.m_internalInputs, 4);
                memcpy(&hullConfig.m_setSourceIndices, &flags, 4);
                hullConfig.m_buildIndices = !!hasIndexing;
                hullConfig.m_buildMassProperties = !!hasMassProperties;
                if (dimensions < 3)
                {
                    const hkVector4f plane = hull->getProjectionPlane();
                    return hull->buildPlanar(geometry.m_vertices, plane, hullConfig) != -1;
                }
                else
                {
                    return hull->build(geometry.m_vertices, hullConfig) != -1;
                }
            }
            return false;
        }
        return true;
    }
    else
    {
        bool result = m_dimensions != -1;
        hkArray<hkVector4f, hkContainerHeapAllocator> sources;
        if (containment)
        {
            getVertexPositions(sources);
        }

        switch (m_dimensions)
        {
        case 3:
            decimate3D(numVerticesToKeep, containment, result, sources);
            break;
        case 2:
            decimate2D(numVerticesToKeep, containment, result, sources);
            break;
        }
        return result;
    }
}
}   // namespace f4m_141828550
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182e2d0
// hkgpConvexHullImpl::simplify   hkgpconvexhullinternals.h:1224
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182e2e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char DAT_142dcb198[], DAT_142dcb1b0[], DAT_142dcb200[];
class hkFourTransposedPointsf;

class hkgpConvexHull {
public:
    struct SimplifyConfig {
        int m_maxVertices;
        hkBool m_ensureContainment;
        float m_minArea, m_minEdgeLength;
        hkBool m_removeUnreferencedVertices, m_forceRebuild;
    };
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
};

class hkgpConvexHullImpl {
public:
    struct PositionAsTransform;
    struct Vertex {
        Vertex *m_next, *m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle {
        Triangle *m_next, *m_prev;
        Vertex *m_vertices[3];
        unsigned __int64 m_links[3];
    };
    template<class T> struct MeshList {
        void *m_allocator;
        T *m_first;
        int m_count;
    };
    struct Mesh : hkReferencedObject {
        MeshList<Vertex> m_vertices;
        MeshList<Triangle> m_triangles;
    };
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    Mesh m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume, m_surface;
    int m_dimensions, m_pid;
    unsigned m_uid;
    bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;

    bool decimateVertices(int numVerticesToKeep, bool containment, bool useCgo);
    int build(const hkVector4f *points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl *domain);
    template<class Transform> void buildIndices();
    template<class Transform> hkResult buildMassProperties();
    template<class Count, class Index> int generateIndexedFaces(hkArray<Count>& vpf, hkArray<Index>& vi,
                                                                bool useSourceIndex, bool maximizeArea);
    hkResult simplify(const hkgpConvexHull::SimplifyConfig& config);

    __forceinline void getPositions(hkArray<hkVector4f>& points) const {
        hkVector4f *out = points.expandBy(m_mesh.m_vertices.m_count);
        for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
            *out++ = v->m_source;
    }
};

// src: PC_PDB_2019 0x14182e2e0
hkResult hkgpConvexHullImpl::simplify(const hkgpConvexHull::SimplifyConfig& config) {
    const bool hadMassProperties = m_hasMassProperties;
    const bool hadIndexing = m_hasIndexing;
    bool rebuild = config.m_forceRebuild;
    switch (m_dimensions) {
    case 0:
    case 1:
    case 2:
        break;
    case 3: {
        if (config.m_maxVertices >= 4) {
            int count = m_mesh.m_vertices.m_count;
            decimateVertices(config.m_maxVertices, config.m_ensureContainment, false);
            rebuild = m_mesh.m_vertices.m_count != count;
        }

        if (config.m_minArea > 0) {
            const hkSimdFloat32 area = hkSimdFloat32::fromFloat(config.m_minArea);
            const hkSimdFloat32 threshold = area + area;
            Triangle *face;
            do {
                hkSimdFloat32 smallest = threshold;
                face = 0;
                for (Triangle *t = m_mesh.m_triangles.m_first; t; t = t->m_next) {
                    hkVector4f ab, ac, normal;
                    ab.setSub(t->m_vertices[1]->m_source, t->m_vertices[0]->m_source);
                    ac.setSub(t->m_vertices[2]->m_source, t->m_vertices[0]->m_source);
                    normal.setCross(ab, ac);
                    hkSimdFloat32 magnitude = normal.length<3>();
                    if (magnitude.isLess(smallest)) {
                        smallest = magnitude;
                        face = t;
                    }
                }
                if (face) {
                    Vertex **verts = face->m_vertices;
                    int longest = 0;
                    hkSimdFloat32 length = verts[0]->m_source.distanceToSquared(verts[1]->m_source);
                    for (int i = 1; i < 3; ++i) {
                        hkSimdFloat32 d = verts[i]->m_source.distanceToSquared(verts[(i + 1) % 3]->m_source);
                        if (d.isGreater(length)) {
                            length = d;
                            longest = i;
                        }
                    }
                    if (longest == 0)
                        verts[2]->m_index = -1;
                    else if (longest == 1)
                        verts[0]->m_index = -1;
                    else
                        verts[1]->m_index = -1;
                    hkArray<hkVector4f> points;
                    points.reserve(m_mesh.m_vertices.m_count);
                    for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
                        if (v->m_index != -1)
                            points.pushBack(v->m_source);
                    if (build(points.begin(), points.getSize(), false, 0) == 3)
                        buildIndices<PositionAsTransform>();
                    rebuild = true;
                }
            } while (face && m_dimensions == 3);
        }

        if (config.m_removeUnreferencedVertices && m_dimensions == 3) {
            if (!m_hasIndexing) {
                char buffer[512];
                hkErrStream stream(buffer, sizeof(buffer));
                stream << DAT_142dcb198 << m_uid << DAT_142dcb1b0;
                if (hkError::messageError(0x79f9d886, buffer, DAT_142dcb200, 358))
                    __debugbreak();
            }
            hkArray<int> verticesPerFace, vertexIndices, usedIndices;
            do {
                verticesPerFace.clear();
                vertexIndices.clear();
                usedIndices.clear();
                generateIndexedFaces(verticesPerFace, vertexIndices, false, false);
                for (int i = 0; i < vertexIndices.getSize(); ++i)
                    if (usedIndices.indexOf(vertexIndices[i]) == -1)
                        usedIndices.pushBack(vertexIndices[i]);
                if (usedIndices.getSize() >= m_mesh.m_vertices.m_count)
                    break;
                rebuild = true;
                hkArray<hkVector4f> old_points, new_points;
                getPositions(old_points);
                new_points.setSize(usedIndices.getSize());
                for (int i = 0; i < usedIndices.getSize(); ++i)
                    new_points[i] = old_points[usedIndices[i]];
                if (build(new_points.begin(), new_points.getSize(), false, 0) == 3)
                    buildIndices<PositionAsTransform>();
            } while (m_dimensions == 3);
        }
        if (rebuild && m_dimensions == 3) {
            hkArray<hkVector4f> points;
            getPositions(points);
            build(points.begin(), points.getSize(), false, 0);
            if (hadIndexing)
                buildIndices<PositionAsTransform>();
            if (hadMassProperties) {
                // Q14: A named result shares the slot vacated by the indexing flag.
                const hkResult massResult = buildMassProperties<PositionAsTransform>();
            }
        }
        break;
    }
    default:
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_14182e2e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
