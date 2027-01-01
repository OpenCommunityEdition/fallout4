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

// @f4 0x141ff0e00
// hkndPlanarSimplificationImpl::EdgePolyPair::edgeLess   hkcdplanargeometrysimplifier.cpp:81
namespace f4m_141ff0e10 {
bool hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess(const unsigned* left, const unsigned* right)
{
    return (*left & ~(1u << 28)) < (*right & ~(1u << 28));
}
}   // namespace f4m_141ff0e10
