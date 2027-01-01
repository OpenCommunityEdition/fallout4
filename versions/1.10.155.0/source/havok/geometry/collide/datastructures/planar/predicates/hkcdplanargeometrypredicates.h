#pragma once
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/geometry/collide/datastructures/planar/utils/hkcdmatherrorboundscalculator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkVector4d;
class hkVector4dComparison;
struct hkContainerHeapAllocator;
template <int T> class hkSimdInt;
namespace hkcdPlanarGeometryPrimitives { struct Plane; }

class hkcdPlanarGeometryPredicates {
public:
    enum Orientation {
        ON_PLANE,
        IN_FRONT_OF,
        BEHIND,
        INTERSECT,
        CACHEABLE = 16,
        ORIENTATION_MASK = 15,
    };
    enum Coplanarity {
        NOT_COPLANAR,
        COINCIDENT,
        OPPOSITE,
    };
    enum Winding {
        WINDING_CW = -1,
        WINDING_COLLINEAR,
        WINDING_CCW,
        WINDING_UNKNOWN = 3,
    };
    template <int T>
    struct OrientationCacheBase {
        // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
        // TODO operator new: DEPENDENT * operator new(DEPENDENT)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
        // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
        // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
        // TODO OrientationCacheBase: DEPENDENT OrientationCacheBase()
        // TODO m_numCacheHits: its type differs between instantiations, such as ?
        // TODO m_numCacheAccesses: its type differs between instantiations, such as ?
        hkArray<hkIntVector, hkContainerHeapAllocator> m_data;
        hkIntVector m_mul;
    };
    typedef const hkcdPlanarGeometryPrimitives::Plane & PlaneParam;
    typedef hkcdMathErrorBoundsCalculator::Vector ApproxVertex;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static unsigned int coplanar(const hkVector4d &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane *, int);
    static unsigned int coplanar(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane *, int);
    static hkcdPlanarGeometryPredicates::Coplanarity coplanar(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &);
    static int sameOrientation(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &);
    static hkcdPlanarGeometryPredicates::Orientation approximateOrientation(const hkVector4d &, const hkcdPlanarGeometryPrimitives::Plane &);
    static hkcdPlanarGeometryPredicates::Orientation approximateOrientation(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &);
    static hkcdPlanarGeometryPredicates::Orientation orientation(const hkIntVector &, const hkcdPlanarGeometryPrimitives::Plane &);
    static hkcdPlanarGeometryPredicates::Orientation orientation(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &);
    static unsigned int edgeOnPlane(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &);
    static void computeIntersectionDeterminants(const hkcdPlanarGeometryPrimitives::Plane (&)[3], hkSimdInt<256> *, hkSimdInt<256> *, hkSimdInt<256> *, hkSimdInt<256> *);
    static void computeIntersectionDeterminants(const hkVector4d &, const hkVector4d &, const hkVector4d &, hkcdMathErrorBoundsCalculator::Vector &);
    static void approximateIntersection(const hkcdPlanarGeometryPrimitives::Plane (&)[3], hkIntVector &);
    static void approximateIntersectionFast(const hkcdPlanarGeometryPrimitives::Plane (&)[3], hkVector4d &);
    static void approximateEdgeDirection(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, hkIntVector &);
    static void approximateEdgeDirectionFast(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, hkIntVector &);
    static hkcdPlanarGeometryPredicates::Winding triangleWinding(const hkcdPlanarGeometryPrimitives::Plane (&)[3], const hkcdPlanarGeometryPrimitives::Plane (&)[3], const hkcdPlanarGeometryPrimitives::Plane (&)[3], const hkcdPlanarGeometryPrimitives::Plane &);
protected:
    static unsigned int computeApproxDet3(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, hkVector4dComparison &, hkVector4dComparison &);
    static void computeExactDet3(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, hkVector4dComparison &, hkVector4dComparison &);
    static unsigned int computeApproxDet4(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, hkVector4dComparison &, hkVector4dComparison &);
    static void computeExactDet4(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, hkVector4dComparison &, hkVector4dComparison &);
    static int mulSigns(const hkVector4dComparison &, const hkVector4dComparison &, const hkVector4dComparison &, const hkVector4dComparison &);
    static hkcdPlanarGeometryPredicates::Winding estimateTriangleWinding(const hkcdPlanarGeometryPrimitives::Plane (&)[3], const hkcdPlanarGeometryPrimitives::Plane (&)[3], const hkcdPlanarGeometryPrimitives::Plane (&)[3], const hkcdPlanarGeometryPrimitives::Plane &, int, int, int);
    static hkcdPlanarGeometryPredicates::Winding computeExactTriangleWinding(const hkcdPlanarGeometryPrimitives::Plane (&)[3], const hkcdPlanarGeometryPrimitives::Plane (&)[3], const hkcdPlanarGeometryPrimitives::Plane (&)[3], const hkcdPlanarGeometryPrimitives::Plane &, int, int, int);
};
