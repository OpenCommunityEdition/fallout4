#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141feeba0
// hkndPlanarSimplificationImpl::Simplifier::Simplifier   hkcdplanargeometrysimplifier.cpp:173
namespace f4m_141feebb0 {
struct hkContainerHeapAllocator {};
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdVertexGeometry;
struct EdgePolyPair { char pad[16]; };
struct hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; };
struct VPolygonIdDiscriminant;
template <typename T, T invalid, typename D> struct hkHandle { hkHandle() : m_value(invalid) {} T m_value; };

template <class T> struct hkRefPtr { T* m_pntr; };

template <class T, class A>
class hkArray
{
public:
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkcdPlanarEntity
{
public:
    virtual ~hkcdPlanarEntity();
    char pad08[0x8];
    hkcdPlanarEntityDebugger* m_debugger;                       // 0x10
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;      // 0x18
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int numPlanes, hkcdPlanarEntityDebugger* debugger) throw();
    char pad28[0x30 - 0x20];
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planes, int numPlanes, hkcdPlanarEntityDebugger* debugger) throw();
    char pad20[0x30 - 0x20];
};

class hkcdConvexCellsTree2D
{
public:
    hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, hkHandle<unsigned int, 0xfffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> plane) throw();
    char pad00[0x30];
};

struct hkPseudoRandomGenerator
{
    hkPseudoRandomGenerator() : m_current(13), m_seed(13) {}
    int m_current;
    int m_seed;
};

namespace hkndPlanarSimplificationImpl
{
    class Simplifier
    {
    public:
        Simplifier(hkcdPlanarGeometry* planarGeom, const hkcdVertexGeometry* vertexGeom);

        hkcdPlanarGeometry& m_planarGeom;
        const hkcdVertexGeometry& m_vertexGeom;
        hkArray<EdgePolyPair, hkContainerHeapAllocator> m_edgePolyPairs;
        hkArray<hkHandle<unsigned int, 0, VPolygonIdDiscriminant>, hkContainerHeapAllocator> m_polyGroupIds;
        hkArray<hkHandle<unsigned int, 0xfffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> m_boundaryPlanes;
        hkcdPlanarGeometry m_workingGeom;
        hkcdPlanarSolid m_workingSolid;
        hkcdConvexCellsTree2D m_workingRegions;
        hkPseudoRandomGenerator m_rng;
    };
}

// src: PC_PDB_2019 0x141feebb0
hkndPlanarSimplificationImpl::Simplifier::Simplifier(hkcdPlanarGeometry* planarGeom, const hkcdVertexGeometry* vertexGeom)
    : m_planarGeom(*planarGeom),
      m_vertexGeom(*vertexGeom),
      m_workingGeom(planarGeom->m_planes.m_pntr, 0, planarGeom->m_debugger),
      m_workingSolid(planarGeom->m_planes.m_pntr, 0, planarGeom->m_debugger),
      m_workingRegions(&m_workingGeom, hkHandle<unsigned int, 0xfffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>())
{
}
}   // namespace f4m_141feebb0

// @f4 0x141fefbc0
// hkndPlanarSimplificationImpl::Simplifier::collectBoundaryEdges   hkcdplanargeometrysimplifier.cpp:361
namespace f4m_141fefbd0 {
class hkcdPlanarGeometry;

class hkcdVertexGeometry
{
public:
	struct EdgeIdDiscriminant
	{
	};
	struct LineIdDiscriminant
	{
	};
	typedef hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant> EdgeId;
	typedef hkHandle<unsigned int, 4294967295, LineIdDiscriminant> LineId;

	struct Edge
	{
		__forceinline LineId getLineId() const { return LineId(m_data.getComponent<2>()); }
		hkIntVector m_data;
	};
	struct Line
	{
		hkIntVector m_data;
	};
	struct Vertex
	{
		hkIntVector m_planes;
		hkIntVector m_pos;
	};
	struct VPolygon
	{
		inline EdgeId getBoundaryEdgeId(int i) const { return EdgeId((&m_userData)[1 + i] & 0x1fffffff); }
		unsigned int m_materialId;
		unsigned int m_userData;
	};
	class VPolygonCollectionBase
	{
	public:
		struct VPolygonIdDiscriminant
		{
		};
		typedef hkHandle<unsigned int, 0, VPolygonIdDiscriminant> VPolygonId;
		char m_gap0x00[0x10];
		hkArray<int, hkContainerHeapAllocator> m_storage;
	};
	struct VPolygonCollection : public VPolygonCollectionBase
	{
		__forceinline const VPolygon& getPolygon(VPolygonId polyId) const { return *reinterpret_cast<const VPolygon*>(&m_storage[polyId.value()]); }
		__forceinline int getNumBoundaryEdges(VPolygonId polyId) const
		{
			const int* planes = &m_storage[polyId.value() + 1];
			int count = 0;
			while ( !(planes[count++] & 0x20000000) ) {}
			return count - 1;
		}
	};
	typedef VPolygonCollectionBase::VPolygonId VPolygonId;

	__forceinline const VPolygonCollection& getPolygons() const { return m_polys; }
	__forceinline const Edge& getEdge(EdgeId edgeId) const { return m_edges[edgeId.value() & (~0x10000000)]; }

	char m_gap0x00[0x18];
	void* m_planes;
	hkArray<Vertex, hkContainerHeapAllocator> m_vertices;
	hkArray<Line, hkContainerHeapAllocator> m_lines;
	hkArray<Edge, hkContainerHeapAllocator> m_edges;
	VPolygonCollection m_polys;
};

namespace hkAlgorithm
{
	template <typename T, typename L>
	void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	// src: Havok 2013.2.0 SDK, hkSort.inl
	template <typename T, typename L>
	__forceinline void __cdecl quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}
}

namespace hkndPlanarSimplificationImpl
{
	struct EdgePolyPair
	{
		static bool edgeEqual(const EdgePolyPair& pairA, const EdgePolyPair& pairB)
		{
			return (pairA.m_edgeId.valueUnchecked() & (~0x10000000)) == (pairB.m_edgeId.valueUnchecked() & (~0x10000000));
		}
		hkcdVertexGeometry::EdgeId m_edgeId;
		unsigned int m_vPolyIdx;
	};

	class Simplifier
	{
	public:
		void collectBoundaryEdges(const hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator>& vPolyIds, hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesOut);
		hkcdPlanarGeometry& m_planarGeom;
		const hkcdVertexGeometry& m_vertexGeom;
	};
}

bool __cdecl hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess(const hkndPlanarSimplificationImpl::EdgePolyPair& pairA, const hkndPlanarSimplificationImpl::EdgePolyPair& pairB); // hkndPlanarSimplificationImpl::EdgePolyPair::edgeLess

using namespace hkndPlanarSimplificationImpl;

// src: Havok 2013.2.0 SDK, hkcdPlanarGeometrySimplifier.cpp
void Simplifier::collectBoundaryEdges(const hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator>& vPolyIds, hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesOut)
{
	const hkcdVertexGeometry::VPolygonCollection& vPolys = m_vertexGeom.getPolygons();

	for (int k = vPolyIds.getSize() - 1; k >= 0; k--)
	{
		const hkcdVertexGeometry::VPolygonId vPolyId = vPolyIds[k];
		const hkcdVertexGeometry::VPolygon& vPoly = vPolys.getPolygon(vPolyId);
		const int numBounds = vPolys.getNumBoundaryEdges(vPolyId);

		hkcdVertexGeometry::LineId prevLineId = hkcdVertexGeometry::LineId::invalid();
		bool isDegenerate = true;
		for (int bi = numBounds - 1; bi >= 0; bi--)
		{
			const hkcdVertexGeometry::EdgeId edgeId = vPoly.getBoundaryEdgeId(bi);
			const hkcdVertexGeometry::Edge& edge = m_vertexGeom.getEdge(edgeId);
			EdgePolyPair& epPair = boundaryEdgesOut.expandOne();

			if ( !prevLineId.isValid() ) { prevLineId = edge.getLineId(); }
			else if ( prevLineId != edge.getLineId() ) { isDegenerate = false; }

			epPair.m_edgeId = edgeId;
			epPair.m_vPolyIdx = vPolyId.value();
		}

		if ( isDegenerate )
		{
			boundaryEdgesOut.popBack(numBounds);
		}
	}

	const int numEdgePairs = boundaryEdgesOut.getSize();
	hkAlgorithm::quickSort(boundaryEdgesOut.begin(), numEdgePairs, hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess);

	EdgePolyPair prevEdge;
	{
		prevEdge.m_edgeId = hkcdVertexGeometry::EdgeId::invalid();
		prevEdge.m_vPolyIdx = (hkUint32)-1;
		boundaryEdgesOut.pushBack(prevEdge);
	}

	{
		int prevGroupStartIdx = 0;
		int wi = 0;

		for (int k = 0; k <= numEdgePairs; k++)
		{
			const EdgePolyPair& crtPair = boundaryEdgesOut[k];
			if ( !EdgePolyPair::edgeEqual(prevEdge, crtPair) )
			{
				switch ( k - prevGroupStartIdx )
				{
				case 0:
				case 2:
					break;
				case 1:
					{
						boundaryEdgesOut[wi++] = boundaryEdgesOut[prevGroupStartIdx];
					}
					break;
				default:
					break;
				}

				prevGroupStartIdx = k;
				prevEdge.m_edgeId = crtPair.m_edgeId;
			}
		}

		boundaryEdgesOut.setSize(wi);
	}
}
}   // namespace f4m_141fefbd0

// @f4 0x141fefea0
// hkndPlanarSimplificationImpl::Simplifier::extractBoundaryPlanes   hkcdplanargeometrysimplifier.cpp:449
namespace f4m_141fefeb0 {
// src: PC_PDB_2019 0x141fefeb0
// hkndPlanarSimplificationImpl::Simplifier::extractBoundaryPlanes
// (Havok/Geometry/Collide/DataStructures/Planar/Utils/hkcdPlanarGeometrySimplifier.cpp): for every boundary
// edge, looks up the edge's polygon and outputs the polygon plane that is not the support plane (flip bit cleared).

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
};

// src: Havok (hkArray<T>, reduced)
template <class T, class Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void reserve(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(T));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkIntVector, reduced)
class hkIntVector
{
public:
    template <int I>
    int getComponent() const
    {
        if (I == 0)
            return _mm_cvtsi128_si32(m_quad);
        return _mm_cvtsi128_si32(_mm_shuffle_epi32(m_quad, (I << 6) | (I << 4) | (I << 2) | I));
    }

    __m128i m_quad;
};

struct PlaneIdDiscriminant;

// src: Havok (hkHandle: an id with an invalid value; plane ids keep a flip flag in bit 28)
template <class T, T INVALID, class Discriminant>
struct hkHandle
{
    T value() const { return m_value; }

    T m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
    enum
    {
        FLIPPED_PLANE_FLAG = 0x10000000,
    };
}

typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: PC_PDB_2019 (hkcdVertexGeometry, reduced): edges and polygons as 4-int vectors
class hkcdVertexGeometry
{
public:
    char unk00[0x30];
    hkArray<hkIntVector, hkContainerHeapAllocator> m_polys;   // 30: plane ids of the polygon's two sides in x, y
    hkArray<hkIntVector, hkContainerHeapAllocator> m_edges;   // 40: polygon id in z
};

class hkcdPlanarGeometry;

namespace hkndPlanarSimplificationImpl
{
    // src: PC_PDB_2019 (EdgePolyPair, reduced)
    struct EdgePolyPair
    {
        int m_edgeId;   // 00
        int m_polyId;   // 04
    };

    // src: PC_PDB_2019 (Simplifier, reduced)
    class Simplifier
    {
    public:
        void extractBoundaryPlanes(PlaneId supportPlaneId, const hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesIn, hkArray<PlaneId, hkContainerHeapAllocator>& planeIdsOut);

        hkcdPlanarGeometry& m_planarGeom;          // 00
        const hkcdVertexGeometry& m_vertexGeom;    // 08
    };
}

void hkndPlanarSimplificationImpl::Simplifier::extractBoundaryPlanes(PlaneId supportPlaneId, const hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesIn, hkArray<PlaneId, hkContainerHeapAllocator>& planeIdsOut)
{
    const int numEdges = boundaryEdgesIn.getSize();
    planeIdsOut.setSize(numEdges);

    for (int k = numEdges - 1; k >= 0; k--) {
        const int edgeId = boundaryEdgesIn[k].m_edgeId & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG;
        const hkIntVector& edge = m_vertexGeom.m_edges[edgeId];
        const hkIntVector& poly = m_vertexGeom.m_polys[edge.getComponent<2>()];

        PlaneId planeId;
        planeId.m_value = poly.getComponent<0>();
        if (((planeId.m_value ^ supportPlaneId.value()) & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) == 0)
            planeId.m_value = poly.getComponent<1>();
        planeIdsOut[k].m_value = planeId.m_value & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG;
    }
}
}   // namespace f4m_141fefeb0

// @f4 0x141ff0860
// hkndPlanarSimplificationImpl::Simplifier::~Simplifier
namespace f4m_141ff0870 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
    uint8_t pad41[0x2f];
    unsigned char m70; // +0x70
    uint8_t pad71[0x2f];
    unsigned char ma0; // +0xa0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkcdPlanarGeometry_dtor(void*);
void* hkcdPlanarSolid_dtor(void*);
void* hkcdConvexCellsTree_dtor(void*);

void hkndPlanarSimplificationImpl_Simplifier_dtor(Object* apArg1)
{
    hkcdConvexCellsTree_dtor(&apArg1->ma0);
    hkcdPlanarSolid_dtor(&apArg1->m70);
    hkcdPlanarGeometry_dtor(&apArg1->m40);
    int value4 = apArg1->m3c;
    apArg1->m38 = 0;
    if (value4 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m30, (value4 & 0x3fffffff) * 4);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    int value6 = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value6 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value6 & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    int value8 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value8 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value8 & 0x3fffffff) * 8);
    }
    apArg1->m1c = 0x80000000;
    (&apArg1->m10)[0] = 0;
}
}   // namespace f4m_141ff0870

// @f4 0x141ff0e00
// hkndPlanarSimplificationImpl::EdgePolyPair::edgeLess   hkcdplanargeometrysimplifier.cpp:81
namespace f4m_141ff0e10 {
bool hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess(const unsigned* left, const unsigned* right)
{
    return (*left & ~(1u << 28)) < (*right & ~(1u << 28));
}
}   // namespace f4m_141ff0e10

// @f4 0x141ff0f40
// hkndPlanarSimplificationImpl::PolyMtlPair::less   hkcdplanargeometrysimplifier.cpp:57
namespace f4m_141ff0f50 {
struct Entry_141ff0f50 { unsigned key, index; };

bool hkndPlanarSimplificationImpl_PolyMtlPair_less(const Entry_141ff0f50* left, const Entry_141ff0f50* right)
{
    return left->key < right->key || (left->key == right->key && left->index < right->index);
}
}   // namespace f4m_141ff0f50

// @f4 0x141ff0f60
// hkndPlanarSimplificationImpl::EdgePolyPair::polyLess   hkcdplanargeometrysimplifier.cpp:75
namespace f4m_141ff0f70 {
struct Entry_141ff0f70 { unsigned char unknown[4]; unsigned key; };

bool hkndPlanarSimplificationImpl_EdgePolyPair_polyLess(const Entry_141ff0f70* left, const Entry_141ff0f70* right)
{
    return left->key < right->key;
}
}   // namespace f4m_141ff0f70
