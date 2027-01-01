#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14194dbb0
// hkgpMesh::assignVertexNormals   hkgpmesh.cpp:1572
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14194dbc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkgpMeshBase
{
struct Vertex
{
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source, m_position, m_normal;
};
struct Triangle
{
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
};
}
class hkgpMesh : public hkReferencedObject
{
    typedef hkgpMeshBase::Vertex Vertex;
    typedef hkgpMeshBase::Triangle Triangle;
    template <class T> struct List
    {
        void *m_allocator;
        T *m_first;
        int m_size;
    };
    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
    const void *m_iconvexoverlap;
    void *m_trianglesTree;
    hkArray<hkVector4f> m_randSamples, m_planes;
    hkArray<Triangle *> m_planeRoots;
    class hkgpConvexHull *m_convexHull;
    bool m_hasErrors, m_hasPerVertexNormals;

  public:
    void assignVertexNormals();
};

extern const __m128 linearLimit_f;
extern const __m128 coeff4_f;
extern const __m128 coeff3_f;
extern const __m128 coeff2_f;
extern const __m128 coeff1_f;
extern const __m128 coeff0_f;

static __forceinline hkSimdFloat32 cornerAngle(hkSimdFloat32Parameter cosine)
{
    const __m128 input = cosine.m_real;
    __m128 magnitude = _mm_andnot_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_signMask), input);
    magnitude = _mm_min_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatOne), magnitude);
    __m128 sign = _mm_and_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_signMask), input);
    __m128 smallAngle = _mm_cmplt_ps(magnitude, linearLimit_f);
    __m128 reducedSquared =
        _mm_mul_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf),
                   _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatOne), magnitude));
    __m128 reduced = _mm_sqrt_ps(reducedSquared);
    __m128 direct = magnitude;
    __m128 directSquared = _mm_mul_ps(direct, direct);
    __m128 reduceRange = _mm_cmpgt_ps(magnitude, *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf));
    __m128 x = _mm_or_ps(_mm_andnot_ps(reduceRange, direct), _mm_and_ps(reduceRange, reduced));
    __m128 z = _mm_or_ps(_mm_andnot_ps(reduceRange, directSquared), _mm_and_ps(reduceRange, reducedSquared));
    __m128 asinValue = _mm_mul_ps(coeff4_f, z);
    asinValue = _mm_add_ps(coeff3_f, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(coeff2_f, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(coeff1_f, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(coeff0_f, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_mul_ps(asinValue, x);
    asinValue = _mm_add_ps(asinValue, x);
    __m128 reducedAsin = _mm_add_ps(asinValue, asinValue);
    reducedAsin = _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_piOver2), reducedAsin);
    asinValue = _mm_or_ps(_mm_andnot_ps(reduceRange, asinValue), _mm_and_ps(reduceRange, reducedAsin));
    asinValue = _mm_or_ps(_mm_andnot_ps(smallAngle, asinValue), _mm_and_ps(smallAngle, magnitude));
    asinValue = _mm_xor_ps(asinValue, sign);
    hkSimdFloat32 angle;
    angle.m_real = _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_piOver2), asinValue);
    return angle;
}

// src: PC_PDB_2019 0x14194dbc0
void hkgpMesh::assignVertexNormals()
{
    for (Vertex *v = m_vertices.m_first; v; v = v->m_next)
        v->m_normal.setZero();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    for (Triangle *t = m_triangles.m_first; t; t = t->m_next)
    {
        const Vertex *vertex1 = t->m_vertices[1];
        const hkVector4f p1 = vertex1->m_position;
        const Vertex *vertex0 = t->m_vertices[0];
        const hkVector4f p0 = vertex0->m_position;
        const Vertex *vertex2 = t->m_vertices[2];
        const hkVector4f &p2 = vertex2->m_position;
        const hkSimdFloat32 a = p0.distanceTo3(p1);
        const hkSimdFloat32 b = p1.distanceTo3(p2);
        const hkSimdFloat32 c = p2.distanceTo3(p0);
        const hkSimdFloat32 aSq = a * a;
        const hkSimdFloat32 bSq = b * b;
        const hkSimdFloat32 cSq = c * c;
        const hkSimdFloat32 numerator0 = aSq + cSq - bSq;
        const hkSimdFloat32 numerator1 = aSq + bSq - cSq;
        const hkSimdFloat32 numerator2 = bSq + cSq - aSq;
        const hkSimdFloat32 denominator0 = two * a * c;
        const hkSimdFloat32 denominator1 = two * a * b;
        const hkSimdFloat32 denominator2 = two * b * c;
        hkSimdFloat32 ca[3];
        ca[0] = numerator0 / denominator0;
        ca[1] = numerator1 / denominator1;
        ca[2] = numerator2 / denominator2;
        hkVector4f normal = t->m_plane;
        for (int i = 0; i < 3; ++i)
        {
            if (ca[i].isGreater(-one) && ca[i].isLess(one))
                t->m_vertices[i]->m_normal.addMul(cornerAngle(ca[i]), normal);
        }
    }
    for (Vertex *v = m_vertices.m_first; v; v = v->m_next)
    {
        if (!v->m_normal.normalizeIfNotZero<3>())
            v->m_normal.setZero();
        v->m_normal.zeroComponent<3>();
    }
    m_hasPerVertexNormals = true;
}
}   // namespace f4m_14194dbc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194fb80
// hkgpMesh::computeOffsetPoint   hkgpmesh.cpp:1955
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14194fb90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase {
    struct Triangle;
    struct Edge {
        Triangle *m_triangle;
        int m_index;
        Edge() : m_triangle(0), m_index(0) {}
        static const Edge &invalid();
    };
};
extern unsigned DAT_145b07e70;
extern hkgpMeshBase::Edge DAT_145b07e60;

inline const hkgpMeshBase::Edge &hkgpMeshBase::Edge::invalid() {
    if (!(DAT_145b07e70 & 1)) {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.m_triangle = 0;
        DAT_145b07e60.m_index = 0;
    }
    return DAT_145b07e60;
}
class hkgpMesh : public hkgpMeshBase {
  public:
    struct Location {
        struct Region {
            int m_type;
            Edge m_feature;
            Region() : m_type(0), m_feature(Edge::invalid()) {}
        };
        hkVector4f m_normal, m_pseudoNormal, m_coordinates, m_projection;
        hkSimdFloat32 m_squaredDistance, m_inside;
        Region m_region;
        __forceinline hkSimdFloat32 stepLength(const hkSimdFloat32 &offset,
                                               const hkSimdFloat32 &projection) const {
            return (offset - m_inside * m_squaredDistance.sqrt()) / projection;
        }
        Location() {
            m_normal.setZero();
            m_pseudoNormal.setZero();
            m_coordinates.setZero();
            m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
        }
    };
    void locate(const hkVector4f &, Location &, hkBool useTree) const;
    bool computeOffsetPoint(const hkSimdFloat32 &, const hkVector4f &, hkVector4f &, int, bool) const;
};

// src: PC_PDB_2019 0x14194fb90
bool hkgpMesh::computeOffsetPoint(const hkSimdFloat32 &offset, const hkVector4f &normal, hkVector4f &point,
                                  int maxIterations, bool checkInside) const {
    const hkSimdFloat32 minimum = offset * hkSimdFloat32::fromFloat(0.99f);
    const hkSimdFloat32 minimumSquared = minimum * minimum;
    const hkSimdFloat32 maximum = offset * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
    Location location;
    hkSimdFloat32 zero;
    zero.setZero();
    bool inside = false;
    for (int i = 0; i < maxIterations; ++i) {
        locate(point, location, true);
        inside = checkInside ? (location.m_inside < zero) : false;
        const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
        if (location.m_squaredDistance + epsilon >= minimumSquared)
            break;
        if (i && inside)
            return false;
        hkVector4f direction = location.m_normal;
        if (direction.lengthSquared<3>().isLessEqual(epsilon) | location.m_squaredDistance.isLessEqual(epsilon))
            direction = normal;
        if (!direction.normalizeIfNotZero<3>())
            return false;
        const hkSimdFloat32 projection = direction.dot<3>(normal);
        const hkSimdFloat32 step = location.stepLength(offset, projection);
        if (projection < epsilon || step > maximum)
            break;
        point.addMul(step, normal);
    }
    const hkSimdFloat32 distance = location.m_squaredDistance.sqrt();
    point.setW(distance);
    return !inside && distance >= minimum && distance < maximum;
}
}   // namespace f4m_14194fb90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141954170
// hkgpMesh::flipPartOrientation   hkgpmesh.cpp:2945
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141954180 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" void hkgpMesh_bindEdgeList(void* mesh, void* edges);

// src: RTTI and bindEdgeList signature
struct hkgpMeshBase
{
    struct Vertex;

    // src: reasoned from triangle traversal and edge adjacency
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
    };

    // src: reasoned from the stored triangle and edge index
    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        Triangle* m_triangle;
        int m_index;

        // src: reasoned from the triangle pointer and index packed together
        hkUlong getLinkBits() const
        {
            return m_triangle->m_links[m_index];
        }

        // src: reasoned from clearing the triangle's link for this side
        void clearLink() const
        {
            m_triangle->m_links[m_index] = 0;
        }

        // src: twin hkgpConvexHullImpl edge unbind
        void unbind() const
        {
            if (getLinkBits() & ~hkUlong(3))
            {
                const hkUlong link = getLinkBits();
                Edge adjacent;
                adjacent.m_index = static_cast<int>(link) & 3;
                adjacent.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
                adjacent.clearLink();
            }
            clearLink();
        }
    };
};

// src: RTTI and the mesh base layout
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
public:
    virtual ~hkgpAbstractMesh();

protected:
    // src: reasoned from the mesh's storage and intrusive lists
    hkArray<Vertex*, Allocator> m_vertexStorage;
    hkArray<Triangle*, Allocator> m_triangleStorage;
    Vertex* m_firstVertex;
    Triangle* m_firstTriangle;
    Triangle* m_lastTriangle;
};

class hkgpConvexHull;

// src: PC_PDB_2019 0x141954180
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                          hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    void flipPartOrientation(int id);
    // src: PC_PDB_2019 0x141951650
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges);

private:
    struct IConvexOverlap;
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x141954180
void hkgpMesh::flipPartOrientation(int id)
{
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;

    Triangle* triangle = m_firstTriangle;
    hkArrayBase<Edge> toBind;
    for (; triangle; triangle = triangle->m_next)
    {
        if (triangle->m_partId == id)
        {
            const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
            const __m128 signs = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));
            triangle->m_plane.m_quad = _mm_xor_ps(signs, triangle->m_plane.m_quad);
            for (int index = 0; index < 3; ++index)
            {
                toBind._pushBack(hkContainerHeapAllocator::s_alloc, Edge(triangle, index));
            }
            hkMath::swap(triangle->m_vertices[0], triangle->m_vertices[1]);
        }
    }

    int index = 0;
    if (toBind.getSize() > 0)
    {
        do
        {
            const Edge& edge = toBind[index];
            edge.unbind();
            ++index;
        } while (index < toBind.getSize());
    }

    hkgpMesh_bindEdgeList(this, &toBind);
    m_hasPerVertexNormals = false;
    toBind._clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
}
}   // namespace f4m_141954180
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195d390
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<NearestFeaturePolicy> >   hkcddynamictree.inl:1682
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195d3a0 {
// hkcdDynamicTree::Tree<DynamicStoragePtr>::processLeaf<ClosestFromPointWrapper<NearestFeaturePolicy>> (hkgpMesh.cpp):
// the tree hands a leaf to the closest-from-point wrapper, which runs the nearest-triangle policy on it.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b,
                                                            const hkVector4f& c, hkVector4f& projection,
                                                            hkVector4f* barycentric);
};

struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };

        template <typename QUERY>
        void processLeaf(QUERY& q, const NodeContext& leaf) const;
    };
};

struct NearestFeaturePolicy
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                       const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
    }

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
        }

        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d3a0
template <>
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::processLeaf<
    hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy> >(
    hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy>& q, const NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace f4m_14195d3a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195da90
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<NearestFeaturePolicy>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>   hkcdtreequeriesinternals.inl:1193
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195daa0 {
// hkcdTreeQueries<Dynamic,64,0>::ClosestFromPointWrapper<NearestFeaturePolicy>::processLeaf<NodeContext> (hkgpMesh.cpp):
// forwards a leaf to the nearest-triangle policy with the wrapper's point and running squared distance.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b,
                                                            const hkVector4f& c, hkVector4f& projection,
                                                            hkVector4f* barycentric);
};

struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };
    };
};

struct NearestFeaturePolicy
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                       const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
    }

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195daa0
template <>
template <>
template <>
void hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
}
}   // namespace f4m_14195daa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195efb0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQuerie   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195efc0 {
// src: PC_PDB_2019 0x14195efc0 (names/layouts); control flow written from the game's listing
#define HK_DISABLE_MATH_CONSTRUCTORS


template<class T0> class hkLocalArray : public hkArray<T0,hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;
    };
};
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw
    {
        hkAabb m_aabb;
        T0 m_parent;
        T0 m_children[2];
    };
    struct CodecRawUlong : public CodecRaw<unsigned __int64> {};
    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong,hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };
    template<class T0> struct Tree : public T0
    {
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}
struct hkgpMeshBase { struct Triangle; };
struct hkgpMeshInternals
{
    struct SimpleCollector
    {
        hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator> m_triangles;
        hkBool32 processLeaf(const unsigned __int64& key)
        {
            m_triangles.pushBack(*(hkgpMeshBase::Triangle* const*)&key);
            return 1;
        }
    };
};

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    template<class T0> struct BaseWrapper
    {
        T0& m_query;
    };
    template<class T0> struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<T0>
    {
        unsigned int m_continue;
        hkAabb m_aabb;

        hkBool32 aabbOverlaps(const hkAabb& box) const
        {
            return m_continue && box.overlaps(m_aabb);
        }
        __forceinline void leaf(const unsigned __int64& key)
        {
            m_continue = m_continue ? this->m_query.processLeaf(key) : 0;
        }
    };

    template<class T0, class T1, class T2> static void unary(T0 const & tree, T1 & stackInstance, T2 & query)
    {
        if (tree.m_root == 0)
        {
            return;
        }
        const hkcdDynamicTree::CodecRawUlong* node = tree.m_nodes.begin() + tree.m_root;
        const int base = stackInstance.m_stack.getSize();
        const hkAabb rootBox = node->m_aabb;
        if (!query.aabbOverlaps(rootBox))
        {
            return;
        }
        for (;;)
        {
            if ((unsigned int)node->m_children[0] != 0)
            {
                const unsigned __int64 i0 = node->m_children[0];
                const unsigned __int64 i1 = node->m_children[1];
                const hkcdDynamicTree::CodecRawUlong* left = tree.m_nodes.begin() + i0;
                node = tree.m_nodes.begin() + i1;
                const hkAabb b0 = left->m_aabb;
                const hkAabb b1 = node->m_aabb;
                const int hit = (query.aabbOverlaps(b0) ? 1 : 0) | (query.aabbOverlaps(b1) ? 2 : 0);
                if (hit != 0)
                {
                    switch (hit)
                    {
                    case 1:
                        node = left;
                        continue;
                    case 2:
                        continue;
                    case 3:
                        stackInstance.m_stack.expandOne() = i1;
                        node = left;
                        continue;
                    }
                }
            }
            else
            {
                query.leaf(node->m_children[1]);
            }
            if (stackInstance.m_stack.getSize() <= base)
            {
                break;
            }
            const unsigned __int64& top = stackInstance.m_stack.back();
            stackInstance.m_stack.popBack();
            node = tree.m_nodes.begin() + top;
        }
    }
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&, hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector>&);

}   // namespace f4m_14195efc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141974630
// NearestFeaturePolicy::processLeaf   hkgpmesh.cpp:108
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141974640 {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle
    {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];
    };
};
struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& point,
        const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
        hkVector4f& normal, hkVector4f* coordinates);
};
struct NearestFeaturePolicy
{
    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
    unsigned int processLeaf(hkgpMeshBase::Triangle* triangle,
        const hkVector4f& point, hkSimdFloat32& distanceSquared);
};

// src: PC_PDB_2019 0x141974640
unsigned int NearestFeaturePolicy::processLeaf(hkgpMeshBase::Triangle* triangle,
    const hkVector4f& point, hkSimdFloat32& distanceSquared)
{
    hkVector4f v[3] = {
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[0]) + 32),
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[1]) + 32),
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[2]) + 32)
    };
    hkVector4f c, n;
    hkSimdFloat32 sqd = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], n, &c);
    if (sqd.isLess(distanceSquared))
    {
        distanceSquared = sqd;
        m_nearestTriangle = triangle;
        m_normal = n;
        m_coordinates = c;
    }
    return 1;
}



}   // namespace f4m_141974640
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
