#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x141812370
// hkgpConvexHull::buildFromDiscs   hkgpconvexhull.cpp:310
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141812380 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS

static __forceinline bool chord(const hkVector4f &sphere, const hkVector4f &origin,
                                const hkVector4f &direction, hkSimdFloat32 &low, hkSimdFloat32 &high) {
    hkVector4f offset;
    offset.setSub(origin, sphere);
    const hkSimdFloat32 t = -offset.dot<3>(direction);
    hkVector4f radial;
    radial.setAddMul(offset, direction, t);
    const hkSimdFloat32 radius = sphere.getComponent<3>();
    hkSimdFloat32 disc;
    disc.setSub(radius * radius, radial.lengthSquared<3>());
    if (disc.isLess(hkSimdFloat32::convert(_mm_setzero_ps())))
        return false;
    const hkSimdFloat32 half = disc.sqrt();
    low = t - half;
    high = t + half;
    return true;
}

class hkSphere {
  public:
    hkVector4f m_pos;
};

// @f4-second-body 0x14181b900
static bool intersectDiscDisc(const hkSphere &sphereA, const hkVector4f &normalA, const hkSphere &sphereB,
                          const hkVector4f &normalB) {
    const hkSimdFloat32 zero = hkSimdFloat32::convert(_mm_setzero_ps());
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 cosAngle = zero - normalA.dot<3>(normalB);
    const hkSimdFloat32 det = one - cosAngle * cosAngle;
    if (!det.isGreater(zero))
        return false;

    hkSimdFloat32 invDet;
    invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
    const hkSimdFloat32 planeA = sphereA.m_pos.dot<3>(normalA);
    const hkSimdFloat32 planeB = sphereB.m_pos.dot<3>(normalB);
    hkVector4f origin;
    origin.setMul(normalA, planeA + cosAngle * planeB);
    origin.addMul(normalB, planeB + cosAngle * planeA);

    hkVector4f direction;
    direction.setCross(normalA, normalB);
    direction.mul(invDet.sqrt());
    origin.mul(invDet);

    hkSimdFloat32 loA, hiA, loB, hiB;
    if (chord(sphereA.m_pos, origin, direction, loA, hiA) &&
        chord(sphereB.m_pos, origin, direction, loB, hiB))
        return !(loA > hiB || loB > hiA);
    return false;
}

class hkgpConvexHull : public hkReferencedObject {
  public:
    struct BuildConfig;
    int build(const hkVector4f *points, int numPoints, const BuildConfig &config);
    int buildFromDiscs(const hkVector4f *planes, hkSphere *boundingSpheres, int numPlanes,
                       const BuildConfig &config);
};

static __forceinline bool insideHull(const hkVector4f *planes, int numPlanes, int i, int j, int k,
                                     const hkVector4f &point, hkSimdFloat32 tolerance) {
    int p = 0;
    for (; p < i; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < j; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < k; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < numPlanes; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    return true;
}

static __forceinline bool intersect(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                    const hkVector4f &bc, const hkVector4f &ca, const hkVector4f &ab,
                                    hkVector4f &point) {
    const hkSimdFloat32 det = ab.dot<3>(c);
    hkSimdFloat32 magnitude;
    magnitude.setAbs(det);
    if (magnitude.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        const hkSimdFloat32 inv = -det.reciprocal();
        point.setMul(a.getComponent<3>(), bc);
        point.addMul(b.getComponent<3>(), ca);
        point.addMul(c.getComponent<3>(), ab);
        point.mul(inv);

        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141812380
int hkgpConvexHull::buildFromDiscs(const hkVector4f *planes, hkSphere *boundingSpheres, int numPlanes,
                                   const BuildConfig &config) {
    const int numPairs = numPlanes * (numPlanes - 1) / 2;
    hkArray<int, hkContainerTempAllocator> indices(numPairs);
    hkArray<hkVector4f, hkContainerTempAllocator> crossProducts;
    crossProducts.reserve(numPairs);
    int pair = 0;
    for (int i = 0; i < numPlanes; ++i) {
        for (int j = i + 1; j < numPlanes; ++pair, ++j) {
            if (intersectDiscDisc(boundingSpheres[i], planes[i], boundingSpheres[j], planes[j])) {
                indices[pair] = crossProducts.getSize();
                crossProducts.expandOne().setCross(planes[i], planes[j]);
            } else {
                indices[pair] = -1;
            }
        }
    }

    hkArray<hkVector4f, hkContainerTempAllocator> points;
    points.reserve(3 * crossProducts.getSize());
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(1e-5f);
    // Store one entry per unordered pair in the upper triangle.
    const int width = 2 * numPlanes - 3;
    for (int i = 0; i < numPlanes; ++i) {
        const int rowI = i * (width - i) / 2 - 1;
        for (int j = i + 1; j < numPlanes; ++j) {
            const int ij = indices[rowI + j];
            if (ij < 0)
                continue;
            const int rowJ = j * (width - j) / 2 - 1;
            for (int k = j + 1; k < numPlanes; ++k) {
                const int jk = indices[rowJ + k];
                const int ik = indices[rowI + k];
                if (jk < 0 || ik < 0)
                    continue;

                hkVector4f ki;
                ki.setNeg<3>(crossProducts[ik]);
                hkVector4f point;
                if (intersect(planes[i], planes[j], planes[k], crossProducts[jk], ki, crossProducts[ij],
                              point)) {
                    if (insideHull(planes, numPlanes, i, j, k, point, tolerance))
                        points.pushBack(point);
                }
            }
        }
    }
    return points.getSize() > 3 ? build(points.begin(), points.getSize(), config) : -1;
}
}   // namespace f4m_141812380
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14181dbc0
// hkgpConvexHullImpl::buildBevelPlanes<hkgpConvexHullImpl::PositionAsTransform>   hkgpconvexhullinternals.h:1160
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14181dbd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
    struct Vertex {
        Vertex *m_next;
        Vertex *m_prev;
        hkVector4f m_source;
        int m_x[3];
    };
    struct Triangle {
        Triangle *m_next;
        Triangle *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        struct {
            int m_c[3];
            hkInt64 m_d;
            int m_index;
        } m_plane;
        // Each pair of bits encodes the next vertex around the triangle.
        const Vertex *end(unsigned i) const { return m_vertices[(hkLong(9) >> (i << 1)) & 3]; }
        const Triangle *neighbor(int edge) const {
            return reinterpret_cast<const Triangle *>(m_links[edge] & ~hkUlong(3));
        }
    };
    struct PositionAsTransform {};
    template <class Transform> void buildBevelPlanes(float maxCosAngle, hkArray<hkVector4f> &bevelPlanes) const;
    struct {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs, m_internalInputs,
            m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    } m_config;
    void *m_hull;
    struct Mesh {
        void *vtable;
        int referenceInfo[2];
        struct VertexList {
            void *allocator;
            Vertex *first;
            int count;
        } vertices;
        struct TriangleList {
            void *allocator;
            Triangle *first;
            int count;
        } triangles;
    } m_mesh;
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
    hkVector4f worldPosition(const Vertex &v) const {
        hkIntVector i;
        i.load<3>(reinterpret_cast<const unsigned *>(v.m_x));
        hkVector4f point;
        i.convertS32ToF32(point);
        point.zeroComponent<3>();
        hkVector4f pos;
        pos.setAddMul(m_origin, point, m_scaleInv);
        return pos;
    }
};

extern const char DAT_142dcb200[];
// src: PC_PDB_2019 0x14181dbd0
template <>
void hkgpConvexHullImpl::buildBevelPlanes<hkgpConvexHullImpl::PositionAsTransform>(
    float maxCosAngle, hkArray<hkVector4f> &bevelPlanes) const {
    if (!m_hasIndexing) {
        char text[512];
        hkErrStream message(text, sizeof(text));
        message << "No index available (" << m_uid
                << ") hkgpConvexHull::buildIndices need to be called before this "
                   "operation.";
        if (hkError::messageError(0x79f9d886, text, DAT_142dcb200, 358))
            __debugbreak();
    }
    if (m_dimensions != 3)
        return;
    hkSimdFloat32 limit;
    limit.setFromFloat(maxCosAngle);
    for (const Triangle *tri = m_mesh.triangles.first; tri; tri = tri->m_next) {
        for (int i = 0; i < 3; ++i) {
            const Vertex *start = tri->m_vertices[i], *end = tri->end(i);
            const Triangle *other = tri->neighbor(i);
            bool reverse = false;
            for (int axis = 0; axis < 3; ++axis) {
                const int x = start->m_x[axis];
                if (x < end->m_x[axis])
                    break;
                if (x > end->m_x[axis]) {
                    reverse = true;
                    break;
                }
            }
            // A closed three-dimensional hull has a neighbor across every edge.
            if (reverse && other)
                continue;
            const int index = tri->m_plane.m_index;

            if (index == other->m_plane.m_index)
                continue;
            const hkVector4f &a = m_planes[index];
            const hkVector4f &b = m_planes[tri->neighbor(i)->m_plane.m_index];
            if (a.dot<3>(b).isLess(limit)) {
                hkVector4f plane;
                plane.setAdd(a, b);
                if (plane.normalizeIfNotZero<3>()) {
                    plane.setW(plane.dot<3>(worldPosition(*start)));
                    if (m_config.m_ensurePlaneEnclosing) {
                        for (Vertex *v = m_mesh.vertices.first; v; v = v->m_next) {
                            hkSimdFloat32 d;
                            d.setMax(plane.getW(), plane.dot<3>(worldPosition(*v)));
                            plane.setW(d);
                        }
                    }
                    plane.setW(-plane.getW());
                    bevelPlanes.pushBack(plane);
                }
            }
        }
    }
}
}   // namespace f4m_14181dbd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141827e50
// hkgpConvexHullImpl::clone   hkgpconvexhullinternals.h:280
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141827e60 {
// src: PC_PDB_2019 0x141827e60 (hkgpConvexHullImpl::clone, hkgpConvexHullInternals.h:280-344 per the PDB line map)
// callees bind by their real decorated names (List<Triangle,Vertex::tBase,...>::allocate(const Triangle&), PoolAllocator<Vertex,32>::allocateNewPool).
// ref: Havok 2014.1 SDK Common/Internal/GeometryProcessing/hkGeometryProcessing.h:157-187 (PoolAllocator; allocate(const T&) HKGP_FORCE_INLINE at :175),
//      Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h/.inl (List, Triangle vertex()/link()),
//      Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:21-23 (uid2ulong/ulong2uid HKGP_FORCE_INLINE), :66-104 (Edge ctor/link/uid/isValid),
//      Topology/hkgpTopology.inl:27-47 (Edge::bind). HKGP_FORCE_INLINE == HK_FORCE_INLINE (hkGeometryProcessing.h:25-31).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkgpConvexHullImpl;
class hkgpConvexHull
{
public:
    struct Vertex {};
    struct Triangle {};
};

struct hkGeometryProcessing
{
    template<class T, int N, class A = hkContainerHeapAllocator> struct PoolAllocator
    {
        struct Item
        {
            hkUint8 m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };
        struct Pool
        {
            Item m_items[N];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };
        PoolAllocator() : m_firstPool(0) {}
        inline Item* allocateItem()   // hkGeometryProcessing.inl:107 (plain inline)
        {
            Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                ++pool->m_used;
                return item;
            }
            return 0;
        }
        __forceinline T* allocate(const T& value) { return new(allocateItem()) T(value); }
    private:
        Pool* allocateNewPool();
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUint64 Uid;
    template<typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return m_next; }
            __forceinline T*& next() { return m_next; }
            __forceinline T* prev() const { return m_prev; }
            __forceinline T*& prev() { return m_prev; }
            Item() : BASE() {}
            Item& operator=(const Item&) { return *this; }
        protected:
            Item(const Item& other) : BASE(other) {}
        private:
            T* m_next;
            T* m_prev;
        };
        List() : m_used(0), m_numUsed(0) {}
        inline T* allocate(const T& value)
        {
            T* item = m_allocator.allocate(value);
            if (item)
            {
                item->prev() = 0;
                item->next() = m_used;
                if (m_used) m_used->prev() = item;
                m_used = item;
                m_numUsed++;
            }
            return item;
        }
        __forceinline T* getFirst() const { return m_used; }
        __forceinline T* getLast() const { T* t = getFirst(); if (t) { while (t->next()) t = t->next(); } return t; }
        __forceinline int getSize() const { return m_numUsed; }
    private:
        ALLOCATOR m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };
    template<typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };
    template<typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE, hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, hkContainerHeapAllocator> >::Item
    {
        __forceinline VERTEX vertex(int i) const { return m_vertices[i]; }
        __forceinline VERTEX& vertex(int i) { return m_vertices[i]; }
        __forceinline Uid link(int i) const { return m_links[i]; }
        __forceinline Uid& link(int i) { return m_links[i]; }
    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpConvexHullImpl
{
public:
    struct Plane { int m_c[3]; __int64 m_d; int m_index; };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        Vertex() : m_scratch(0.0f), m_index(-1) {}
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    // hkgpAbstractMesh.h:270-271: both lists take VERTEX::tBase as BASE
    typedef hkgpAbstractMeshDefinitions::List<Vertex, Vertex::tBase, hkGeometryProcessing::PoolAllocator<Vertex, 32> > VertexList;
    typedef hkgpAbstractMeshDefinitions::List<Triangle, Vertex::tBase, hkGeometryProcessing::PoolAllocator<Triangle, 32> > TriangleList;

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

    __forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkgpConvexHullImpl)); return obj; }
    __forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkgpConvexHullImpl)); } }
    __forceinline void __cdecl operator delete(void*, void*) { }
    hkgpConvexHullImpl();
    hkgpConvexHullImpl* clone() const;

    BuildConfig m_config;
    void* m_hull;
    char m_meshHeader[0x10];
    VertexList m_vertices;
    TriangleList m_triangles;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    char m_supportCache[0x10];
    hkVector4f m_centroids[2];
    char m_boundingBoxes[0x40];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    char m_inertiaMatrix[0x30];
    hkVector4f m_volume;
    hkVector4f m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};


// hkgpTopology.h:21-23 (uid2ulong/ulong2uid), :66-104 (Edge), hkgpTopology.inl:27-47 (bind)
struct hkgpTopology
{
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }
};
struct Edge
{
    typedef hkgpConvexHullImpl::Triangle Triangle;
    __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
    __forceinline Edge(const hkUlong& id) { hkgpTopology::ulong2uid(id, m_triangle, m_index); }
    __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
    __forceinline hkUlong uid() const { return hkgpTopology::uid2ulong(m_triangle, m_index); }
    __forceinline bool isValid() const { return m_triangle != 0; }
    __forceinline void bind(const Edge& edge) const
    {
        m_triangle->link(m_index) = edge.uid();
        if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
    }
    Triangle* m_triangle;
    hkUint32 m_index;
};

hkgpConvexHullImpl* hkgpConvexHullImpl::clone() const
{
    hkgpConvexHullImpl* c = new hkgpConvexHullImpl();
    c->m_config = m_config;
    c->m_projectionAxis = m_projectionAxis;
    c->m_projectionPlane = m_projectionPlane;
    c->m_origin = m_origin;
    c->m_scale = m_scale;
    c->m_scaleInv = m_scaleInv;
    c->m_localTransform = m_localTransform;
    c->m_inertia = m_inertia;
    c->m_volume = m_volume;
    c->m_surface = m_surface;
    c->m_dimensions = m_dimensions;
    c->m_pid = m_pid;
    c->m_hasMassProperties = m_hasMassProperties;
    c->m_hasIndexing = m_hasIndexing;
    c->m_hull = 0;

    c->m_pendings.setSize(m_pendings.getSize());
    for (int i = 0; i < m_pendings.getSize(); ++i)
        c->m_pendings[i] = m_pendings[i];

    c->m_planes.setSize(m_planes.getSize());
    for (int i = 0; i < m_planes.getSize(); ++i)
        c->m_planes[i] = m_planes[i];

    hkPointerMap<Vertex*, Vertex*> vmap;
    if (m_vertices.getSize())
    {
        vmap.reserve(m_vertices.getSize());
        for (Vertex* v = m_vertices.getLast(); v; v = v->prev())
        {
            vmap.insert(v, c->m_vertices.allocate(*v));
        }
    }

    if (m_triangles.getSize())
    {
        hkPointerMap<hkUlong, hkUlong> emap;
        emap.reserve(m_triangles.getSize());
        for (Triangle* t = m_triangles.getLast(); t; t = t->prev())
        {
            Triangle* nt = c->m_triangles.allocate(*t);
            for (int j = 0; j < 3; ++j)
                nt->vertex(j) = vmap.getWithDefault(nt->vertex(j), 0);
            for (int i = 0; i < 3; ++i)
            {
                Edge e(nt, i);
                Edge o(emap.getWithDefault(e.link().uid(), 0));
                if (o.isValid())
                {
                    emap.remove(e.link().uid());
                    e.bind(o);
                }
                else
                {
                    emap.insert(Edge(t, i).uid(), e.uid());
                }
            }
        }
    }
    return c;
}
}   // namespace f4m_141827e60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182a160
// hkgpConvexHullImpl::generateVertexAdjacencyGraph   hkgpconvexhullinternals.h:2184
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182a170 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182a170, hkgpConvexHullImpl::generateVertexAdjacencyGraph, hkgpConvexHullInternals.h:2184-2210);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:454 (hkArray<int>& edgesOut, hkArray<int>& vertexOffsetsOut, const).
// Error text/ids/line from the game's own strings (the hkErrStream expansion is the one the prelude uses for HK_ERROR).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;
        Item* m_prev;
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct Triangle : public Item
    {
        Vertex* m_vertices[3];            // 0x10
        unsigned __int64 m_links[3];      // 0x28
        __int64 m_planeBytes[4];          // 0x40
        int m_pid;                        // 0x60
        int m_index;                      // 0x64
    };
    struct List
    {
        void* m_allocator;   // 0x0
        Item* m_used;        // 0x8
        int m_numUsed;       // 0x10
        unsigned m_uid;      // 0x14
    };

    char m_pad0[0x28];       // config, hull, mesh header
    List m_vertices;         // 0x28
    List m_triangles;        // 0x40
    char m_pad1[0x1e8 - 0x58];
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    void generateVertexAdjacencyGraph(hkArray<int>& edgesOut, hkArray<int>& vertexOffsetsOut) const;
};

void hkgpConvexHullImpl::generateVertexAdjacencyGraph(hkArray<int>& edgesOut, hkArray<int>& vertexOffsetsOut) const
{
    if (!m_hasIndexing)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
        if (hkError::messageError(0x79f9d886, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 358))
        {
            __debugbreak();
        }
    }

    hkArray<hkArray<int> > links;
    links.setSize(m_vertices.m_numUsed);
    for (const Triangle* t = static_cast<const Triangle*>(m_triangles.m_used); t; t = static_cast<const Triangle*>(t->m_next))
    {
        for (int i = 0; i < 3; ++i)
        {
            hkArray<int>& l = links[t->m_vertices[i]->m_index];
            const int next = (9 >> (i << 1)) & 3;
            l.pushBack(t->m_vertices[next]->m_index);
        }
    }

    edgesOut.clear();
    edgesOut.reserve(m_triangles.m_numUsed * 3 + m_vertices.m_numUsed);
    const int n = m_vertices.m_numUsed;
    vertexOffsetsOut.reserve(n);
    vertexOffsetsOut.setSizeUnchecked(n);

    for (int i = 0, offset = 0; i < links.getSize(); ++i)
    {
        edgesOut.pushBack(links[i].getSize());
        for (int j = 0; j < links[i].getSize(); ++j)
        {
            edgesOut.pushBack(links[i][j]);
        }
        vertexOffsetsOut[i] = offset;
        offset = offset + 1 + links[i].getSize();
    }
}
}   // namespace f4m_14182a170
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182c9d0
// hkgpConvexHullImpl::rebuildDomainParameters   hkgpconvexhullinternals.h:553
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14182c9e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f


class hkFourTransposedPointsf;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_points[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  mutable hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  void rebuildDomainParameters(const hkVector4f *points, int numPoints);
};

extern const char DAT_142dcb200[], DAT_142dcb2e0[];
extern const hkVector4f DAT_142dcb4a0;

// src: PC_PDB_2019 0x14182c9e0
void hkgpConvexHullImpl::rebuildDomainParameters(const hkVector4f *points, int numPoints) {
    if (!numPoints)
        return;
    hkVector4f minimum = points[0], maximum = minimum;
    for (int i = 1; i < numPoints; ++i) {
        minimum.setMin(minimum, points[i]);
        maximum.setMax(maximum, points[i]);
    }
    const hkVector4f &limit = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f negativeLimit;
    negativeLimit.setNeg<4>(limit);
    if ((minimum.less(negativeLimit).getMask() | maximum.greater(limit).getMask()) & 7) {
        char text[512];
        hkErrStream stream(text, sizeof(text));
        stream << DAT_142dcb2e0;
        if (hkError::messageError(0x405a2174, text, DAT_142dcb200, 572))
            __debugbreak();
    }
    hkVector4f halfExtent;
    halfExtent.setSub(maximum, minimum);
    halfExtent.setMax(halfExtent, DAT_142dcb4a0);
    halfExtent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f origin, scale;
    origin.setAdd(minimum, halfExtent);
    scale.setReciprocal3(halfExtent);
    m_origin = origin;
    m_scale = scale;
    m_origin.zeroComponent<3>();
    m_scale.zeroComponent<3>();
    m_scale.mul(hkSimdFloat32::fromFloat(8191.0f));
    m_scaleInv.setReciprocal3(m_scale);
}
}   // namespace f4m_14182c9e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14182cbb0
// hkgpConvexHullImpl::refitDomainFromSources   hkgpconvexhullinternals.h:1468
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182cbc0 {
// permuter: matched under flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182cbc0, hkgpConvexHullImpl::refitDomainFromSources;
// locals points, v, tv; unit hkgpConvexHull.obj). VertexIterator: Havok 2013.2
// Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:156-168.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;        // 0x0
        Vertex* m_prev;        // 0x8
        hkVector4f m_source;   // 0x10
        uint32_t m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
        Vertex* next() const { return m_next; }
    };
    // src: Havok 2013.2 hkgpAbstractMesh.h:156-168
    struct VertexIterator
    {
        VertexIterator(Vertex* first) : m_vertex(first) {}
        VertexIterator& operator++() { if (m_vertex) m_vertex = m_vertex->next(); return *this; }
        Vertex* operator()() const { return m_vertex; }
        operator const VertexIterator*() const { return m_vertex ? this : 0; }
        Vertex* m_vertex;
    };

    char m_pad0[0x30];
    Vertex* m_firstVertex;   // 0x30 m_mesh.m_vertices.m_used
    int m_numVertices;       // 0x38 m_mesh.m_vertices.m_numUsed
    uint8_t m_pad1[0x110 - 0x3c];
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    int8_t m_pad2[0x1f0 - 0x130];

    VertexIterator getVertexIterator() const { return VertexIterator(m_firstVertex); }
    Vertex transform(const hkVector4f& x) const;
    void rebuildDomainParameters(const hkVector4f* points, const int numPoints);
    void refitDomainFromSources();
};

inline hkgpConvexHullImpl::Vertex hkgpConvexHullImpl::transform(const hkVector4f& x) const
{
    Vertex v;
    hkVector4f minV; minV.setAll(-8192.0f);
    hkVector4f d;
    d.setSub(x, m_origin);
    hkVector4f maxV; maxV.setAll(8191.0f);
    d.mul(m_scale);
    hkVector4f p;
    p.setClamped(d, minV, maxV);
    hkVector4f lo; lo.setSub(p, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f hi; hi.setAdd(p, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f r; r.setSelect(p.lessZero(), lo, hi);
    hkIntVector i;
    i.setConvertF32toS32(r);
    i.store<3>((hkUint32*)v.m_x);
    return v;
}

void hkgpConvexHullImpl::refitDomainFromSources()
{
    hkArray<hkVector4f> points;
    hkVector4f* p = points.expandBy(m_numVertices);
    for (Vertex* v = m_firstVertex; v; v = v->next())
    {
        *p++ = v->m_source;
    }
    rebuildDomainParameters(points.begin(), points.getSize());
    for (VertexIterator v = getVertexIterator(); v; ++v)
    {
        const Vertex tv = transform(v()->m_source);
        v()->m_x[0] = tv.m_x[0];
        v()->m_x[1u] = tv.m_x[1];
        v()->m_x[2u] = tv.m_x[2];
    }
}
}   // namespace f4m_14182cbc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
