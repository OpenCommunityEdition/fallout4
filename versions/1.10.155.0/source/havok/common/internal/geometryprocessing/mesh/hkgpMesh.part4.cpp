#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14194a550
// hkgpMesh::locate   hkgpmesh.cpp:966
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14194a560 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase
{
	struct Triangle;

	struct Vertex
	{
		Vertex*		m_next;
		Vertex*		m_prev;
		void*		m_reserved[2];
		hkVector4f	m_position;
		hkVector4f	m_normal;
	};

	struct Edge
	{
		Edge() {}
		Edge(Triangle* t, int index) : m_triangle(t), m_index(index) {}

		Triangle*	m_triangle;
		int			m_index;
	};

	struct Triangle
	{
		Triangle*	next() const { return m_next; }
		Vertex*		vertex(int i) const { return m_vertices[i]; }
		Triangle*	link(int i) const { return (Triangle*)(m_links[i] & ~(hkUlong)3); }

		Triangle*	m_next;
		Triangle*	m_prev;
		Vertex*		m_vertices[3];
		hkUlong		m_links[3];
		hkVector4f	m_plane;
	};
};

// Function-local static Edge shared by the mesh queries (an invalid edge) and its init guard.
extern hkgpMeshBase::Edge DAT_145b07e60;
extern unsigned int DAT_145b07e70;

struct NearestFeaturePolicy
{
	NearestFeaturePolicy() : m_triangle(0) { m_normal.setZero(); }

	hkVector4f					m_normal;
	hkVector4f					m_barycentric;
	hkgpMeshBase::Triangle*		m_triangle;
};

struct hkGeometryProcessing
{
	static hkSimdFloat32 __cdecl squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& normal, hkVector4f* barycentric);
};

// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::closest<hkcdDynamicTree::Tree<DynamicStoragePtr>,NearestFeaturePolicy>
hkSimdFloat32 hkcdTreeQueries_closest(const void* tree, const hkVector4f& x, NearestFeaturePolicy& policy, const hkSimdFloat32& maxDistance);

class hkgpMesh
{
public:
	struct Location
	{
		struct Region
		{
			enum Type { NONE, TRIANGLE, EDGE, VERTEX };
			Region() {}
			Region(Type type, const hkgpMeshBase::Edge& feature) : m_type(type), m_feature(feature) {}
			Type				m_type;
			hkgpMeshBase::Edge	m_feature;
		};

		hkVector4f		m_normal;
		hkVector4f		m_pseudoNormal;
		hkVector4f		m_coordinates;
		hkVector4f		m_projection;
		hkSimdFloat32	m_squaredDistance;
		hkSimdFloat32	m_inside;
		Region			m_region;
	};

	void locate(const hkVector4f& x, Location& location, hkBool useTree) const;

	void*						m_reserved0[6];
	hkgpMeshBase::Triangle*		m_triangles;
	void*						m_reserved1;
	const void*					m_iconvexoverlap;
	void*						m_trianglesTree;
	hkArray<hkVector4f>			m_randSamples;
	hkArray<hkVector4f>			m_planes;
	hkArray<hkgpMeshBase::Triangle*>	m_planeRoots;
	void*						m_convexHull;
	bool						m_hasErrors;
	bool						m_hasPerVertexNormals;
	hkReal						m_epsMinEdgeSqLength;
	hkReal						m_epsMinTwiceTriangleArea;
};

static inline hkBool tryTree(const hkgpMesh* mesh, hkBool useTree, const hkVector4f& x, NearestFeaturePolicy& nfp, hkSimdFloat32& minDistance, const hkSimdFloat32& maxDist)
{
	if (useTree) { minDistance = hkcdTreeQueries_closest(mesh->m_trianglesTree, x, nfp, maxDist); return true; }
	return false;
}

// src: PC_PDB_2019 0x14194a560
void hkgpMesh::locate(const hkVector4f& x, Location& location, hkBool useTree) const
{
	if (!m_hasPerVertexNormals)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "assignVertexNormals not called";
		if (hkError::messageError(0x672b48d7, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 969))
		{
			__debugbreak();
		}
	}

	// Q14: zero vector made first, compared against the coordinates below
	hkVector4f zero; zero.setZero();
	NearestFeaturePolicy nfp;
	hkSimdFloat32 minDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	if (tryTree(this, useTree, x, nfp, minDistance, hkSimdFloat32::getConstant<HK_QUADREAL_MAX>()))
	{
	}
	else
	{
		for (hkgpMeshBase::Triangle* t = m_triangles; t; t = t->next())
		{
			hkVector4f normal, barycentric;
			const hkVector4f vertices[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
			const hkSimdFloat32 distanceSquared = hkGeometryProcessing::squaredDistanceFromPointToTriangle(x, vertices[0], vertices[1], vertices[2], normal, &barycentric);
			if (distanceSquared.isLess(minDistance))
			{
				nfp.m_triangle = t;
				nfp.m_normal = normal;
				nfp.m_barycentric = barycentric;
				minDistance = distanceSquared;
			}
		}
	}

	hkSimdFloat32 absDistance; absDistance.setAbs(minDistance);
	const hkVector4fComparison isZero = absDistance.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 squaredDistance = minDistance;
	squaredDistance.zeroIfTrue(isZero);

	location.m_pseudoNormal.setZero();
	if (nfp.m_triangle)
	{
		hkgpMeshBase::Triangle* t = nfp.m_triangle;
		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
		location.m_normal = nfp.m_normal;
		location.m_coordinates = nfp.m_barycentric;
		location.m_squaredDistance = squaredDistance;
		location.m_normal.normalizeIfNotZero<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();

		const hkgpMeshBase::Vertex* v0 = t->vertex(0);
		const hkgpMeshBase::Vertex* v1 = t->vertex(1);
		const hkgpMeshBase::Vertex* v2 = t->vertex(2);
		location.m_projection.setMul(t->vertex(0)->m_position, location.m_coordinates.getComponent<0>());
		location.m_projection.addMul(t->vertex(1)->m_position, location.m_coordinates.getComponent<1>());
		location.m_projection.addMul(t->vertex(2)->m_position, location.m_coordinates.getComponent<2>());
		// Q14: region mask taken after the projection
		const int mask = location.m_coordinates.notEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>();

		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		location.m_pseudoNormal = t->m_plane;
		location.m_region = Location::Region(Location::Region::TRIANGLE, hkgpMeshBase::Edge(t, 0));

		switch (mask)
		{
		case hkVector4ComparisonMask::MASK_Z:
			location.m_pseudoNormal = v2->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 2));
			break;
		case hkVector4ComparisonMask::MASK_Y:
			location.m_pseudoNormal = v1->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 1));
			break;
		case hkVector4ComparisonMask::MASK_YZ:
			if (hkgpMeshBase::Triangle* n = t->link(1)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 1));
			break;
		case hkVector4ComparisonMask::MASK_X:
			location.m_pseudoNormal = v0->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 0));
			break;
		case hkVector4ComparisonMask::MASK_XZ:
			if (hkgpMeshBase::Triangle* n = t->link(2)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 2));
			break;
		case hkVector4ComparisonMask::MASK_XY:
			if (hkgpMeshBase::Triangle* n = t->link(0)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 0));
			break;
		case hkVector4ComparisonMask::MASK_XYZ:
			if (location.m_squaredDistance.isEqualZero()) location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
			break;
		default:
			break;
		}

		if (!location.m_normal.dot<3>(location.m_pseudoNormal).isGreaterZero())
		{
			location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
		}
	}
	else
	{
		location.m_normal.setZero();
		location.m_coordinates.setZero();
		location.m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		location.m_region.m_type = Location::Region::NONE;
		if (!(DAT_145b07e70 & 1))
		{
			DAT_145b07e70 |= 1;
			DAT_145b07e60.m_triangle = 0;
			DAT_145b07e60.m_index = 0;
		}
		location.m_region.m_feature = DAT_145b07e60;
	}
}
}   // namespace f4m_14194a560
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194ae30
// hkgpMesh::append   hkgpmesh.cpp:1138
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14194ae40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

        struct Item
        {
            T m_data;
            Pool* m_pool;
        };

        struct Pool
        {
            Item m_items[PoolSize];
            Item* m_free;
            Pool* m_prev;
            Pool* m_next;
            int m_used;
        };

        T* allocate(const T& x)
        {
            Pool* pool = m_firstPool;
            if (!pool || !pool->m_free) pool = allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                pool->m_used++;
                new (&item->m_data) T(x);
                return &item->m_data;
            }
            return 0;
        }

    private:
        Pool* allocateNewPool();
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            T* next() const { return (m_next); }
            T* prev() const { return (m_prev); }

            Item() {}
            Item(const Item&) {}
            T* m_next;
            T* m_prev;
        };

        T* getFirst() const { return (m_used); }

        T* allocate(const T& x)
        {
            T* item = m_allocator.allocate(x);
            if (item)
            {
                item->m_prev = 0;
                item->m_next = m_used;
                if (m_used) m_used->m_prev = item;
                m_numUsed++;
                m_used = item;
            }
            return (item);
        }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        VERTEX& vertex(int i) { return (m_vertices[i]); }
        Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpMeshBase
{
    struct BaseVertex
    {
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, BaseVertex>
    {
        hkVector4 m_source;
        hkVector4 m_position;
        hkVector4 m_normal;
        hkVector4 m_data;
        int m_refs;
        int m_tag;
    };

    struct BaseTriangle
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkVector4 m_plane;
        int m_partId;
        int m_tag;      // src: reasoned (copied with the triangle; meaning not seen here)
        int m_marker;   // src: reasoned
        void* m_userData[2];  // src: reasoned (two pointer-sized fields at 0x60)
    };

    struct Edge
    {
        typedef Triangle tTriangle;
        typedef hkUlong Uid;
        Edge() {}
        Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        // Q14: the uid by value, index decoded first, as in the verified hkgpMesh Edge (0x141949820)
        Edge(Uid id) { m_index = (int)(id & 3); m_triangle = (Triangle*)(id & ~(hkUlong)3); }
        Edge link() const { return (Edge(m_triangle->link(m_index))); }
        Uid uid() const { return (hkUlong)m_triangle + (unsigned int)m_index; }
        Triangle* triangle() const { return (m_triangle); }
        bool isValid() const { return (triangle() != 0); }
        void bind(const Edge& edge) const
        {
            m_triangle->link(m_index) = edge.uid();
            if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
        }
    private:
        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle>
{
public:
    void append(hkgpMesh* other);
    void invalidateConvexHull();
};

// Q14: the game calls this instance's kept copy (0x1419657d0) while it inlines the vertex list's allocate;
// declared here, not defined, so it stays a call.
template <>
hkgpMeshBase::Triangle* hkgpMesh::TriangleList::allocate(const hkgpMeshBase::Triangle& x);

// src: PC_PDB_2019 0x14194ae40
void hkgpMesh::append(hkgpMesh* other)
{
    hkMap<hkUlong, hkUlong> vmap;
    hkMap<hkUlong, hkUlong> emap;
    for (Vertex* v = other->m_vertices.getFirst(); v; v = v->next())
    {
        vmap.insert((hkUlong)v, (hkUlong)m_vertices.allocate(*v));
    }
    for (Triangle* t = other->m_triangles.getFirst(); t; t = t->next())
    {
        Triangle* nt = m_triangles.allocate(*t);
        for (int i = 0; i < 3; ++i)
        {
            nt->vertex(i) = (Vertex*)vmap.getWithDefault((hkUlong)nt->vertex(i), 0);
        }
        for (int i = 0; i < 3; ++i)
        {
            Edge te(t, i);
            Edge ne(nt, i);
            // Q14: the link read through ne.link() at the test and again for the key (the game tests the raw link with
            // test reg,-4 and decodes it after); a named link Edge decodes it before the test.
            if (ne.link().isValid())
            {
                Edge le(emap.getWithDefault(ne.link().uid(), 0));
                if (le.isValid())
                {
                    emap.remove(te.uid());
                    ne.bind(le);
                }
                else
                {
                    emap.insert(te.uid(), ne.uid());
                }
            }
        }
    }
    invalidateConvexHull();
}
}   // namespace f4m_14194ae40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194c840
// hkgpMesh::appendFromGeometryRaw   hkgpmesh.cpp:1400
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14194c850 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f

extern void* hkGeometryProcessing_PoolAllocator_allocateNewPool(void* self);
extern void* hkGeometryProcessing_PoolAllocator_allocateNewPool_2(void* self);

namespace hkgpMeshBase
{
template <class T> struct Pool
{
    T m_storage[32];
    T* m_free;
    Pool *m_next, *m_previous;
    int m_count;
};

struct Vertex;
struct VertexData
{
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position, m_normal, m_data;
    int m_refs, m_tag;
    void init() { m_refs = m_tag = -1; }
};

struct Vertex : VertexData
{
    Pool<Vertex>* m_pool;
    static Pool<Vertex>* allocateNewPool(void* allocator)
    {
        return static_cast<Pool<Vertex>*>(hkGeometryProcessing_PoolAllocator_allocateNewPool(allocator));
    }
};

struct Triangle
{
    Triangle *m_next, *m_prev;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
    int m_winding, m_flags, m_material;
    hkUlong m_userData;
    hkUlong m_tag;
    Pool<Triangle>* m_pool;
    void init() {}

    static Pool<Triangle>* allocateNewPool(void* allocator)
    {
        return static_cast<Pool<Triangle>*>(hkGeometryProcessing_PoolAllocator_allocateNewPool_2(allocator));
    }
};

template <class T> struct List
{
    Pool<T>* m_pool;
    T* m_first;
    int m_size;

    __forceinline T* allocate()
    {
        Pool<T>* pool = m_pool;
        if (!pool || !pool->m_free)
            pool = T::allocateNewPool(this);
        if (pool)
        {
            T* item = pool->m_free;
            pool->m_free = item->m_next;
            item->m_pool = pool;
            ++pool->m_count;
            item->init();
            item->m_prev = 0;
            item->m_next = m_first;
            if (m_first)
                m_first->m_prev = item;
            ++m_size;
            m_first = item;
            return item;
        }
        return 0;
    }
};

struct Edge
{
    Triangle* m_triangle;
    unsigned m_index;

    Edge(Triangle* t = 0, int i = 0) : m_triangle(t), m_index(i) {}
    hkUlong encoded() const { return hkUlong(m_triangle) + m_index; }
    void bind(const Edge& other) const
    {
        m_triangle->m_links[int(m_index)] = other.encoded();
        if (other.m_triangle)
            other.m_triangle->m_links[int(other.m_index)] = encoded();
    }
    static const Edge& null();
};
}

using namespace hkgpMeshBase;
extern unsigned DAT_145b07e70;
extern Edge DAT_145b07e60;

__forceinline const Edge& Edge::null()
{
    if (!(DAT_145b07e70 & 1))
    {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.m_triangle = 0;
        DAT_145b07e60.m_index = 0;
    }
    return DAT_145b07e60;
}

struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkgpMesh : public hkReferencedObject
{
    List<Vertex> m_vertices;
    List<Triangle> m_triangles;

  public:
    void invalidateConvexHull();
    void appendFromGeometryRaw(const hkGeometry& geometry, const hkMatrix4f& transform, bool flip);
};

extern void hkgpMesh_reportDuplicatedEdge(hkgpMesh* self, const hkVector4f& a, const hkVector4f& b);
extern void hkgpMesh_reportInvalidEdgeWinding(hkgpMesh* self, const hkVector4f& a, const hkVector4f& b);

struct EdgeRecord
{
    Vertex *m_a, *m_b;
    Edge m_edge;
    int m_count;

    EdgeRecord(Vertex* a = 0, Vertex* b = 0) : m_a(a), m_b(b), m_count(0) {}

    bool operator==(const EdgeRecord& other) const
    {
        return (other.m_a == m_a && other.m_b == m_b) || (other.m_a == m_b && other.m_b == m_a);
    }

    unsigned hash() const
    {
        int a = int(hkUlong(m_a)), b = int(hkUlong(m_b));
        if (a > b)
        {
            int temp = a;
            a = b;
            b = temp;
        }
        return int((a * 0x2b743e5u) ^ (b * 0x5b23451u)) % 0x54e9d7;
    }
};

struct EdgeTable
{
    typedef hkArray<EdgeRecord> Bucket;
    hkArray<Bucket> m_buckets;
    int m_size;
    EdgeTable() : m_size(0) {}
    __forceinline void reset(int capacity)
    {
        m_buckets.clear();
        m_size = 0;
        m_buckets.setSize(capacity);
        for (int i = 0; i < capacity; ++i)
            m_buckets[i].clear();
    }
    EdgeRecord* find(const EdgeRecord& key)
    {
        Bucket& bucket = m_buckets[key.hash() % m_buckets.getSize()];
        int i = bucket.indexOf(key);
        return i == -1 ? 0 : &bucket[i];
    }
    EdgeRecord* insert(const EdgeRecord& key)
    {
        Bucket& bucket = m_buckets[key.hash() % m_buckets.getSize()];
        ++m_size;
        bucket.expandOne() = key;
        return &bucket.back();
    }
};

// src: PC_PDB_2019 0x14194c850
void hkgpMesh::appendFromGeometryRaw(const hkGeometry& geometry, const hkMatrix4f& transform, bool flip)
{
    const bool identity = transform.isApproximatelyEqual(hkMatrix4f::getIdentity(),
                                                         hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    hkArray<Vertex*> vertices;
    EdgeTable edges;
    vertices.setSize(geometry.m_vertices.getSize(), 0);
    edges.reset(8209);
    for (int i = 0; i < geometry.m_triangles.getSize(); ++i)
    {
        const hkGeometry::Triangle& src = geometry.m_triangles[i];
        int indices[3];
        indices[0] = src.m_a;
        if (flip)
        {
            indices[1] = src.m_c;
            indices[2] = src.m_b;
        }
        else
        {
            indices[1] = src.m_b;
            indices[2] = src.m_c;
        }
        Vertex* v[3] = {0, 0, 0};
        for (int j = 0; j < 3; ++j)
        {
            Vertex*& vertex = vertices[indices[j]];
            if (!vertex)
            {
                vertex = m_vertices.allocate();
                vertex->m_source = geometry.m_vertices[indices[j]];
                vertex->m_data.setZero();
                if (identity)
                    vertex->m_position = vertex->m_source;
                else
                    transform.transformPosition(vertex->m_source, vertex->m_position);
                vertex->m_position.setW(vertex->m_source.getComponent<3>());
            }
            v[j] = vertex;
        }

        Vertex* first = v[0];
        hkVector4f ab, ac, plane;
        ab.setSub(v[1]->m_position, first->m_position);
        ac.setSub(v[2]->m_position, first->m_position);
        plane.setCross(ab, ac);
        if (!plane.normalizeIfNotZero<3>())
            continue;
        plane.setW(-first->m_position.dot<3>(plane));

        Triangle* triangle = m_triangles.allocate();
        triangle->m_winding = src.m_a < src.m_b;
        triangle->m_links[2] = triangle->m_links[1] = triangle->m_links[0] = 0;
        triangle->m_material = geometry.m_triangles[i].m_material;
        triangle->m_userData = 0;
        triangle->m_plane = plane;
        triangle->m_vertices[0] = v[0];
        triangle->m_vertices[1] = v[1];
        triangle->m_vertices[2] = v[2];
        for (int j = 0, prev = 2; j < 3; prev = j++)
        {

            EdgeRecord key(triangle->m_vertices[prev], triangle->m_vertices[j]);
            EdgeRecord* record = edges.find(key);
            if (!record)
                record = edges.insert(key);
            Vertex *a = key.m_a, *b = key.m_b;
            switch (++record->m_count)
            {
            case 1:
                record->m_edge = Edge(triangle, prev);
                break;
            case 2:
                if (a == record->m_b && b == record->m_a)
                {
                    Edge(triangle, prev).bind(record->m_edge);
                    record->m_edge = Edge::null();
                }
                else
                    hkgpMesh_reportInvalidEdgeWinding(this, a->m_position, b->m_position);
                break;
            default:
                hkgpMesh_reportDuplicatedEdge(this, a->m_position, b->m_position);
            }
        }
    }
    invalidateConvexHull();
}
}   // namespace f4m_14194c850
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14195d450
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkc   hkcdtreequeriesinternals.inl:319
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195d460 {
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<..,0>::processLeaf<Tree<DynamicStoragePtr>, Dynamic<64,hkUint64>,
// AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>> (hkgpMesh.cpp): the unary tree walk hands a leaf to the
// early-exit wrapper, which runs the convex-shape/triangle overlap policy on it while the query has not asked to stop.
#define HK_DISABLE_MATH_CONSTRUCTORS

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
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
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

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
    {
        hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
        const hkVector4f plane = t->m_plane;
        hkVector4f negPlane; negPlane.setNeg<4>(t->m_plane);
        hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
        hkVector4f support;
        m_shape->getSupportingVertex(plane, support);
        if (t->m_plane.dot4xyz1(support) < margin) return 1;
        m_shape->getSupportingVertex(negPlane, support);
        if (t->m_plane.dot4xyz1(support) > -margin) return 1;
        hkgpMesh::TriangleShape triShape(t);
        const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &triShape, m_allowPenetration));
        if (d > m_minDist) return 1;
        m_overlapping = true;
        if (m_triangles)
        {
            m_triangles->pushBack(t);
            return 1;
        }
        return 0;
    }

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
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
    struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            m_continue = m_continue && this->m_query->processLeaf(leaf);
        }

        hkUint32 m_continue;
        hkAabb m_aabb;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename STACK, typename QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query, const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d460
template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 0>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdTreeQueriesStacks::Dynamic<64, hkUint64>,
    hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle> >(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree, hkcdTreeQueriesStacks::Dynamic<64, hkUint64>& stack,
    hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>& query,
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace f4m_14195d460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195d7d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>   hkcdtreequeriesinternals.inl:539
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195d7e0 {
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>::processLeaf<NodeContext> (hkgpMesh.cpp):
// runs the convex-shape/triangle overlap policy on a leaf while the query has not asked to stop.
#define HK_DISABLE_MATH_CONSTRUCTORS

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
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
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

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
    {
        hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
        const hkVector4f plane = t->m_plane;
        hkVector4f negPlane; negPlane.setNeg<4>(t->m_plane);
        hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
        hkVector4f support;
        m_shape->getSupportingVertex(plane, support);
        if (t->m_plane.dot4xyz1(support) < margin) return 1;
        m_shape->getSupportingVertex(negPlane, support);
        if (t->m_plane.dot4xyz1(support) > -margin) return 1;
        hkgpMesh::TriangleShape triShape(t);
        const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &triShape, m_allowPenetration));
        if (d > m_minDist) return 1;
        m_overlapping = true;
        if (m_triangles)
        {
            m_triangles->pushBack(t);
            return 1;
        }
        return 0;
    }

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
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
    struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkUint32 m_continue;
        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d7e0
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    m_continue = m_continue && this->m_query->processLeaf(leaf);
}
}   // namespace f4m_14195d7e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419743d0
// CollideShapeTriangle::processLeaf   hkgpmesh.cpp:65
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419743e0 {
// CollideShapeTriangle::processLeaf (hkgpMesh.cpp): tests one mesh triangle of the dynamic tree against a convex shape
// (support points on both sides of the triangle plane, then the full overlap distance) and collects the overlapping ones.
#define HK_DISABLE_MATH_CONSTRUCTORS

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
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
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

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf);

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
};

// src: PC_PDB_2019 0x1419743e0
hkUint32 CollideShapeTriangle::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
    const hkVector4f plane = t->m_plane;
    hkVector4f negPlane; negPlane.setNeg<4>(t->m_plane);
    hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
    hkVector4f support;
    m_shape->getSupportingVertex(plane, support);
    if (t->m_plane.dot4xyz1(support) < margin) return 1;
    m_shape->getSupportingVertex(negPlane, support);
    if (t->m_plane.dot4xyz1(support) > -margin) return 1;
    hkgpMesh::TriangleShape triShape(t);
    const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &triShape, m_allowPenetration));
    if (d > m_minDist) return 1;
    m_overlapping = true;
    if (m_triangles)
    {
        m_triangles->pushBack(t);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1419743e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
