#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x14182fb40
// hkGeometryUtils::createSphere   hkgeometryutils.cpp:60
namespace f4m_14182fb50 {
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct GeometryTempAllocator {
    hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
struct hkGeometry;
struct hkStridedVertices {
    const float *m_vertices;
    int m_numVertices, m_striding;
    hkStridedVertices(const hkVector4f *p, int n)
        : m_vertices(reinterpret_cast<const float *>(p)), m_numVertices(n), m_striding(sizeof(*p)) {}
};
class hkgpConvexHull : public hkReferencedObject {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs,
            m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
        BuildConfig();
    };
    enum Inputs { ORIGINAL };
    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(const hkStridedVertices &, const BuildConfig &);
    void generateGeometry(Inputs, hkGeometry &, int, bool) const;
    void *m_data, *m_userData, *m_userObject;
};
class hkGeometryProcessing {
public:
    static void octahedronToNormal(const hkVector4f &, hkVector4f &);
};
class hkGeometryUtils {
public:
    static void createSphere(const hkVector4f &, float, int, hkGeometry *, int);
};
// src: PC_PDB_2019 0x14182fb50
void hkGeometryUtils::createSphere(const hkVector4f &center, float radius, int numSteps, hkGeometry *geomOut, int material) {
    hkArray<hkVector4f, GeometryTempAllocator> vertices;
    vertices.reserve(numSteps * numSteps);
    const hkSimdFloat32 scaledRadius = hkSimdFloat32::fromFloat(radius);
    const float step = 1.0f / (numSteps - 1);
    for (int i = 0; i < numSteps; ++i) {
        for (int j = 0; j < numSteps; ++j) {
            hkVector4f uv;
            uv.set(i * step, j * step, 0.0f, 0.0f);
            hkVector4f &normal = vertices.expandOne();
            hkGeometryProcessing::octahedronToNormal(uv, normal);
            normal.mul(scaledRadius);
            normal.add(center);
        }
    }
    hkgpConvexHull hull;
    hull.build(hkStridedVertices(vertices.begin(), vertices.getSize()), hkgpConvexHull::BuildConfig());
    hull.generateGeometry(hkgpConvexHull::ORIGINAL, *geomOut, material, true);
}
}   // namespace f4m_14182fb50

// @f4 0x14182fe60
// hkGeometryUtils::weldVerticesVirtual   hkgeometryutils.cpp:273
namespace f4m_14182fe70 {
class hkGeometryUtils {
public:
  struct IVertices {
    virtual ~IVertices();
    virtual int getNumVertices() const = 0;
    virtual void getVertex(int index, hkVector4f &out) const = 0;
    virtual bool isWeldingAllowed(int a, int b) const = 0;
  };
};
namespace weldVerticesVirtualNs {
struct VertexRef {
  hkSimdFloat32 x;
  int index;
};
} // namespace weldVerticesVirtualNs
namespace hkAlgorithm {
template <class T> class less {};
template <class T, class C> void quickSortRecursive(T *, int, int, C);
template <class T, class C> inline void quickSort(T *items, int n, C cmp) {
  if (n > 1)
    quickSortRecursive(items, 0, n - 1, cmp);
}
} // namespace hkAlgorithm
int hkGeometryUtils_weldVerticesVirtual(const hkGeometryUtils::IVertices *vertices,
                  hkArray<int> &remap, float threshold) {
  using weldVerticesVirtualNs::VertexRef;
  hkSimdFloat32 tolerance;
  tolerance.setFromFloat(threshold);
  hkSimdFloat32 squared = tolerance * tolerance;
  int count = vertices->getNumVertices();
  hkArray<VertexRef> refs(count);
  int unique = 0;
  remap.setSize(count);
  VertexRef *entries = refs.begin();
  for (int i = 0; i < count; ++i) {
    hkVector4f point;
    vertices->getVertex(i, point);
    entries[i].x = point.getComponent<0>();
    entries[i].index = i;
  }
  hkAlgorithm::quickSort(refs.begin(), count, hkAlgorithm::less<VertexRef>());

  for (int i = 0; i < count; ++i) {
    VertexRef &base = refs[i];
    if (base.index < 0)
      continue;
    remap[base.index] = base.index;
    hkVector4f point;
    vertices->getVertex(base.index, point);
    for (int j = i + 1; j < count; ++j) {
      VertexRef &other = refs[j];
      if (other.index < 0)
        continue;
      if ((other.x - base.x).isGreater(tolerance))
        break;
      hkVector4f q;
      vertices->getVertex(other.index, q);
      if (point.distanceToSquared(q).isLessEqual(squared) &&
          vertices->isWeldingAllowed(other.index, base.index)) {
        remap[other.index] = base.index;
        other.index = -1;
      }
    }
    base.index = -1;
    ++unique;
  }
  return unique;
}
}   // namespace f4m_14182fe70

// @f4 0x141830130
// hkGeometryUtils::weldVertices   hkgeometryutils.cpp:323
namespace f4m_141830140 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hk1AxisSweep
{
public:
    struct __declspec(align(16)) AabbInt
    {
        hkUint32 m_min[4];
        hkUint32 m_max[4];
    };
};

class hkRadixSort
{
public:
    struct SortData32
    {
        hkUint32 m_key;
        hkUint32 m_data;
    };
};

class hkGeometryUtils
{
public:
    static void weldVertices(hkGeometry& geometry, float threshold);

    static void _weldVertices(hkGeometry& geometry, float threshold, hkBool keepVertexOrder,
                              hkArray<int>& vertexRemap, hkArray<int>& triangleRemap,
                              hkArray<hkVector4f>& weldedVertices, hkArrayBase<hk1AxisSweep::AabbInt>& aabbs,
                              hkArrayBase<hkRadixSort::SortData32>& sortData,
                              hkArrayBase<hk1AxisSweep::AabbInt>& scratchAabbs);
};

namespace
{
class WeldAabbScratch : public hkArrayBase<hk1AxisSweep::AabbInt>
{
public:
    typedef hk1AxisSweep::AabbInt Aabb;

    explicit WeldAabbScratch(int count)
        : hkArrayBase<Aabb>(hkFinishLoadedObjectFlag())
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator().get(this);
        const int size = count;
        Aabb* const buffer = count ? allocator._bufAlloc<Aabb>(count) : nullptr;
        _setDataUnchecked(buffer, size, count ? count : DONT_DEALLOCATE_FLAG);
    }

    ~WeldAabbScratch()
    {
        if (!(getCapacityAndFlags() & DONT_DEALLOCATE_FLAG))
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator._bufFree<Aabb>(begin(), getCapacity());
        }
    }
};
}

// src: PC_PDB_2019 0x141830140
void hkGeometryUtils::weldVertices(hkGeometry& geometry, float threshold)
{
    hkArray<int> vertexRemap;
    hkArray<int> triangleRemap;
    hkArray<hkVector4f> weldedVertices;

    // The sweep buffers include room for four sentinel entries.
    const int sentinelCount = 4;
    WeldAabbScratch aabbs(geometry.m_vertices.getSize() + sentinelCount);
    hkArray<hkRadixSort::SortData32> sortData(geometry.m_vertices.getSize() + sentinelCount);
    hkArray<hk1AxisSweep::AabbInt> scratchAabbs(geometry.m_vertices.getSize() + sentinelCount);

    _weldVertices(geometry, threshold, false, vertexRemap, triangleRemap, weldedVertices, aabbs, sortData,
                  scratchAabbs);
}
}   // namespace f4m_141830140

// @f4 0x141830420
// hkGeometryUtils::weldVertices   hkgeometryutils.cpp:334
namespace f4m_141830430 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    virtual ~hkGeometry();

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hk1AxisSweep
{
public:
    struct __declspec(align(16)) AabbInt
    {
        hkUint32 m_min[3];
        int m_key;
        hkUint32 m_max[3];
        hkUint32 m_padding;
    };
};

class hkRadixSort
{
public:
    struct SortData32
    {
        hkUint32 m_key;
        hkUint32 m_userData;
    };
};

class hkGeometryUtils
{
public:
    static void weldVertices(hkGeometry& geometry, float tolerance, hkBool keepVertexOrder,
        hkArray<int>& vertexRemap, hkArray<int>& triangleRemap);

    static void _weldVertices(hkGeometry& geometry, float tolerance, hkBool keepVertexOrder,
        hkArray<int>& vertexRemap, hkArray<int>& triangleRemap, hkArray<hkVector4f>& weldedVertices,
        hkArrayBase<hk1AxisSweep::AabbInt>& aabbs, hkArrayBase<hkRadixSort::SortData32>& sortData,
        hkArrayBase<hk1AxisSweep::AabbInt>& sortScratch);
};

namespace
{
class WeldAabbScratch : public hkArrayBase<hk1AxisSweep::AabbInt>
{
public:
    typedef hk1AxisSweep::AabbInt AabbInt;

    WeldAabbScratch(AabbInt* data, int size, int capacity)
    {
        _setDataUnchecked(data, size, capacity ? capacity : DONT_DEALLOCATE_FLAG);
    }

    // Only the backing buffer needs to be released when this array goes out of scope.
    ~WeldAabbScratch()
    {
        if (!(getCapacityAndFlags() & DONT_DEALLOCATE_FLAG)) {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator._bufFree<AabbInt>(begin(), getCapacity());
        }
    }
};
}

// src: decorated symbol in the shared registry
void hkGeometryUtils::weldVertices(hkGeometry& geometry, float tolerance, hkBool keepVertexOrder,
    hkArray<int>& vertexRemap, hkArray<int>& triangleRemap)
{
    typedef hk1AxisSweep::AabbInt AabbInt;
    hkArray<hkVector4f> weldedVertices;
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
        int capacity = geometry.m_vertices.getSize() + 4;
        const int size = capacity;
        AabbInt* data = capacity ? allocator._bufAlloc<AabbInt>(capacity) : nullptr;
        WeldAabbScratch aabbs(data, size, capacity);

        hkArray<hkRadixSort::SortData32> sortData(geometry.m_vertices.getSize() + 4);
        hkArray<AabbInt> sortScratch(geometry.m_vertices.getSize() + 4);
        _weldVertices(geometry, tolerance, keepVertexOrder, vertexRemap, triangleRemap, weldedVertices,
            aabbs, sortData, sortScratch);
    }
}
}   // namespace f4m_141830430

// @f4 0x141830b90
// hkGeometryUtils::removeDuplicateTriangles   hkgeometryutils.cpp:667
namespace f4m_141830ba0 {
// Havok 2014.1 hkGeometry.h
struct hkGeometry : public hkReferencedObject
{
	public:
		struct Triangle
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			int m_a;
			int m_b;
			int m_c;
			int m_material;
		};

		hkArray<hkVector4> m_vertices;
		hkArray<struct Triangle> m_triangles;
};

// Havok 2014.1 hkGeometryUtils.h
class hkGeometryUtils
{
	public:
		static void __cdecl removeDuplicateTriangles (struct hkGeometry& meshGeometry, hkArray<int>& triangleMapOut, bool ignoreWinding=true);

		struct Node
		{
			Node( hkUint32 vertexIndex );
			Node(const Node& other);
			Node& operator= (const Node& other);

			struct Triangle
			{
				Triangle(hkUint32 a, hkUint32 b, hkUint32 c);

				hkUint32 m_indices[3];
				hkUint32 m_sortedIndices[3];
			};

			struct Edge
			{
				Edge(hkUint32 endpointIndex, const Node::Triangle& triangle, hkUint32 triangleIndex);
				Edge& operator= (const Edge& other);
				Edge(const Edge& other);

				bool hasTriangleSameWinding(const Node::Triangle& triangle, int& triIndex);
				bool hasTriangleIgnoreWinding(const Node::Triangle& triangle, int& triIndex);

				hkUint32 m_endpointIndex;
				hkArray<Node::Triangle> m_triangles;
				hkArray<hkUint32> m_triangleIndices;
				int m_numIncoming;
				int m_numOutgoing;
				bool m_nonManifold;
				bool m_inconsistentWinding;
				bool m_processed;
			};

			hkUint32 m_vertexIndex;
			hkArray<Edge> m_edges;

			void addEdge(hkUint32 endpointIndex, const Node::Triangle& triangle, hkUint32 triangleIndex, bool incoming=false);
			Edge* findEdge(hkUint32 endpointIndex);
		};
};

// src: PC_PDB_2019 0x141830ba0
void __cdecl hkGeometryUtils::removeDuplicateTriangles(struct hkGeometry& meshGeometry, hkArray<int>& triangleMapOut, bool ignoreWinding)
{
	hkArray<hkGeometry::Triangle> newTriangles;
	hkArray<Node>::Temp nodes;

	for (hkUint32 i = 0; i < (hkUint32)meshGeometry.m_vertices.getSize(); i++)
	{
		Node node(i);
		nodes.pushBack(node);
	}

	int numDuplicates = 0;

	if (ignoreWinding)
	{
		for (hkUint32 t = 0; t < (hkUint32)meshGeometry.m_triangles.getSize(); t++)
		{
			const hkGeometry::Triangle& tri = meshGeometry.m_triangles[t];
			int a, b, c;
			{
				Node::Triangle triangle(tri.m_a, tri.m_b, tri.m_c);

				b = tri.m_b;
				a = tri.m_a;
				Node* nodeArray = nodes.begin();
				Node::Edge* e0 = nodeArray[a].findEdge(b);
				c = tri.m_c;
				Node::Edge* e1 = nodeArray[b].findEdge(c);
				Node::Edge* e2 = nodeArray[c].findEdge(a);

				int triIndex;
				if ((e0 && e0->hasTriangleIgnoreWinding(triangle, triIndex)) ||
					(e1 && e1->hasTriangleIgnoreWinding(triangle, triIndex)) ||
					(e2 && e2->hasTriangleIgnoreWinding(triangle, triIndex)))
				{
					triangleMapOut.pushBack(triIndex);
					numDuplicates++;
					continue;
				}
			}
			{
				int indices[3] = { a, b, c };
				int newIndex = newTriangles.getSize();
				Node::Triangle newTriangle(indices[0], indices[1], indices[2]);
				for (int i = 0; i < 3; i++)
				{
					nodes[indices[i]].addEdge(indices[(i + 1) % 3], newTriangle, newIndex, false);
					nodes[indices[(i + 1) % 3]].addEdge(indices[i], newTriangle, newIndex, true);
				}
				triangleMapOut.pushBack(newIndex);
				newTriangles.pushBack(meshGeometry.m_triangles[t]);
			}
		}
	}
	else
	{
		for (hkUint32 t = 0; t < (hkUint32)meshGeometry.m_triangles.getSize(); t++)
		{
			const hkGeometry::Triangle& tri = meshGeometry.m_triangles[t];
			int a, b, c;
			{
				Node::Triangle triangle(tri.m_a, tri.m_b, tri.m_c);

				b = tri.m_b;
				a = tri.m_a;
				Node* nodeArray = nodes.begin();
				Node::Edge* e0 = nodeArray[a].findEdge(b);
				c = tri.m_c;
				Node::Edge* e1 = nodeArray[b].findEdge(c);
				Node::Edge* e2 = nodeArray[c].findEdge(a);

				int triIndex;
				if ((e0 && e0->hasTriangleSameWinding(triangle, triIndex)) ||
					(e1 && e1->hasTriangleSameWinding(triangle, triIndex)) ||
					(e2 && e2->hasTriangleSameWinding(triangle, triIndex)))
				{
					triangleMapOut.pushBack(triIndex);
					numDuplicates++;
					continue;
				}
			}
			{
				int indices[3] = { a, b, c };
				int newIndex = newTriangles.getSize();
				Node::Triangle newTriangle(indices[0], indices[1], indices[2]);
				for (int i = 0; i < 3; i++)
				{
					nodes[indices[i]].addEdge(indices[(i + 1) % 3], newTriangle, newIndex, false);
					nodes[indices[(i + 1) % 3]].addEdge(indices[i], newTriangle, newIndex, true);
				}
				triangleMapOut.pushBack(newIndex);
				newTriangles.pushBack(meshGeometry.m_triangles[t]);
			}
		}
	}

	if (numDuplicates > 0)
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "Removed " << numDuplicates << " duplicate triangles out of a total of " << meshGeometry.m_triangles.getSize() << " triangles.";
		hkError::messageReport(-1, reportBuf, "Misc\\hkGeometryUtils.cpp", 767);
	}

	meshGeometry.m_triangles = newTriangles;
}
}   // namespace f4m_141830ba0

// @f4 0x141834570
// hkGeometryUtils::Node::Node   hkgeometryutils.cpp:121
namespace f4m_141834580 {
// A node of the geometry graph: its vertex and its outgoing edges. The copy constructor starts with an empty edge
// array and copies the vertex index and the edges (each edge with its own copy constructor and assignment).

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };

        Node(const Node& other);
        Node& operator=(const Node& other);

        hkUint32 m_vertexIndex;
        hkArray<Edge, ContainerHeap> m_edges;
    };
};

// src: PC_PDB_2019 0x141834580
hkGeometryUtils::Node::Node(const Node& other)
{
    m_vertexIndex = other.m_vertexIndex;
    m_edges = other.m_edges;
}
}   // namespace f4m_141834580

// @f4 0x141834730
// hkGeometryUtils::Node::operator=   hkgeometryutils.cpp:127
namespace f4m_141834740 {
// A node of the geometry graph: its vertex and its outgoing edges. Assignment copies the vertex index and the edge
// array (edges are copied with their own copy constructor and assignment).

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };

        Node& operator=(const Node& other);

        hkUint32 m_vertexIndex;
        hkArray<Edge, ContainerHeap> m_edges;
    };
};

// src: PC_PDB_2019 0x141834740
hkGeometryUtils::Node& hkGeometryUtils::Node::operator=(const Node& other)
{
    m_vertexIndex = other.m_vertexIndex;
    m_edges = other.m_edges;
    return *this;
}
}   // namespace f4m_141834740

// @f4 0x141834f40
// hkGeometryUtils::Node::addEdge   hkgeometryutils.cpp:214
namespace f4m_141834f50 {
// Recording a triangle edge at a geometry graph node: an existing edge to the same endpoint gets the triangle added
// and its winding/manifold flags updated; otherwise a new edge is created for it.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge(hkUint32 endpointIndex, const Triangle& triangle, hkUint32 triangleIndex);
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };

        Edge* findEdge(hkUint32 endpointIndex);
        void addEdge(hkUint32 endpointIndex, const Triangle& triangle, hkUint32 triangleIndex, bool incoming);

        hkUint32 m_vertexIndex;
        hkArray<Edge, ContainerHeap> m_edges;
    };
};

// src: PC_PDB_2019 0x141834f50
void hkGeometryUtils::Node::addEdge(hkUint32 endpointIndex, const Triangle& triangle, hkUint32 triangleIndex, bool incoming)
{
    Edge* edge = findEdge(endpointIndex);
    if (edge)
    {
        if (incoming)
            edge->m_numIncoming++;
        else
            edge->m_numOutgoing++;
        if (edge->m_numIncoming > 1 || edge->m_numOutgoing > 1)
            edge->m_inconsistentWinding = true;
        edge->m_triangleIndices.pushBack(triangleIndex);
        edge->m_triangles.pushBack(triangle);
        if (edge->m_triangleIndices.getSize() > 2)
            edge->m_nonManifold = true;
    }
    else
    {
        Edge e(endpointIndex, triangle, triangleIndex);
        if (incoming)
            e.m_numIncoming++;
        else
            e.m_numOutgoing++;
        m_edges.pushBack(e);
    }
}
}   // namespace f4m_141834f50

// @f4 0x1418357c0
// hkArrayUtil::constructWithArray<hkGeometryUtils::Node::Edge>   hkarrayutil.inl:52
namespace f4m_1418357d0 {
template <typename T, typename A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

struct hkGeometryUtils {
    struct Node {
        struct Triangle;
        struct Edge {
            Edge(Edge const& other);
            uint32_t m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
            hkArray<uint32_t, hkContainerHeapAllocator> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

namespace hkTrait {
template <int V>
struct TraitBool {};
}

struct hkArrayUtil {
    template <typename T>
    static void constructWithArray(T* t, int n, T const* tcopy, hkTrait::TraitBool<0> formal);
};

// src: PC_PDB_2019 0x1418357d0
template <>
void hkArrayUtil::constructWithArray<hkGeometryUtils::Node::Edge>(hkGeometryUtils::Node::Edge* t, int n,
                                                                  hkGeometryUtils::Node::Edge const* tcopy,
                                                                  hkTrait::TraitBool<0> formal)
{
    for (int i = 0; i < n; ++i) {
        ::new (static_cast<void*>(&t[i])) hkGeometryUtils::Node::Edge(tcopy[i]);
    }
}
}   // namespace f4m_1418357d0

// @f4 0x1418367a0
// hkArray<hkGeometryUtils::Node::Edge,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_1418367b0 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

protected:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x1418367b0
    hkArray& operator=(const hkArray& a)
    {
        const int oldSize = this->m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        this->_reserve(Allocator::get(this), newSize);
        hkArrayBase<T>::destruct(this->m_data + newSize, oldSize - newSize);
        hkArrayBase<T>::copy(this->m_data, a.m_data, copiedSize);
        hkArrayBase<T>::constructWithArray(this->m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        this->m_size = newSize;
        return *this;
    }
};

struct hkGeometryUtils
{
    struct Node
    {
        // Stand-in layout (not in the pack): two index words, two arrays, 16 bytes of plain data.
        struct Unk24
        {
            int unk00;
            int unk04;
            int unk08;
            int unk0c;
            int unk10;
            int unk14;
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            int unk00;
            int unk04;
            hkArray<Unk24, hkContainerHeapAllocator> unk08;
            hkArray<int, hkContainerHeapAllocator> unk18;
            void* unk28;
            void* unk30;
        };
    };
};

template hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>& hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::operator=(const hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>& a);
}   // namespace f4m_1418367b0

// @f4 0x141836c30
// hkArrayBase<hkGeometryUtils::Node::Edge>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141836c40 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkGeometryUtils {
struct Node {
    struct Triangle { uint64_t a, b, c; };
    struct Edge {
        uint64_t m_key;                                            // 00
        hkArray<Triangle, hkContainerHeapAllocator> m_triangles;   // 08
        hkArray<int, hkContainerHeapAllocator> m_triangleIndices;  // 18
        uint64_t m_unk28, m_unk30;
    };
};
}
typedef hkGeometryUtils::Node::Edge GEdge;

// src: PC_PDB_2019 0x141836c40
template <>
void hkArrayBase<GEdge>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(GEdge));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141836c40

// @f4 0x1418372a0
// hkArrayBase<hkGeometryUtils::Node::Edge>::clear   hkarray.inl:90
namespace f4m_1418372b0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1418372b0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1418372b0
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        // A 24-byte record (its type does not appear in this function's name).
        struct EdgeEntry
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
        };

        struct Edge
        {
            unsigned int                                m_a;
            unsigned int                                m_b;
            hkArray<EdgeEntry, hkContainerHeapAllocator> m_entries;
            hkArray<int, hkContainerHeapAllocator>       m_indices;
            uint64_t                                    unk28;
            uint64_t                                    unk30;
        };
    };
};

template void hkArrayBase<hkGeometryUtils::Node::Edge>::clear();
}   // namespace f4m_1418372b0

// @f4 0x1418377a0
// hkArrayBase<hkGeometryUtils::Node::Edge>::copyFromArray   hkarray.inl:137
namespace f4m_1418377b0 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

protected:
    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x1418377b0
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

struct hkGeometryUtils
{
    struct Node
    {
        // Stand-in layout (not in the pack): two index words, two arrays, 16 bytes of plain data.
        struct Unk24
        {
            int unk00;
            int unk04;
            int unk08;
            int unk0c;
            int unk10;
            int unk14;
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            int unk00;
            int unk04;
            hkArray<Unk24, hkContainerHeapAllocator> unk08;
            hkArray<int, hkContainerHeapAllocator> unk18;
            void* unk28;
            void* unk30;
        };
    };
};

template hkArrayBase<hkGeometryUtils::Node::Edge>& hkArrayBase<hkGeometryUtils::Node::Edge>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkGeometryUtils::Node::Edge>& a, hkTrait::TraitBool<false>);
}   // namespace f4m_1418377b0
