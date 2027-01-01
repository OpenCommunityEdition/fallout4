#pragma once
#include "havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree2d.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"

struct hkContainerHeapAllocator;
template <class T, int U, class V> struct hkHandle;
template <class T> class hkLocalArray;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }
namespace hkndPlanarSimplificationImpl { struct EdgePolyPair; struct PolyMtlPair; }

namespace hkndPlanarSimplificationImpl {

struct PolyMtlPair {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static bool less(const hkndPlanarSimplificationImpl::PolyMtlPair &, const hkndPlanarSimplificationImpl::PolyMtlPair &);
    unsigned int m_materialId;  // 0x0
    hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> m_vPolyId;  // 0x4
};

struct EdgePolyPair {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static bool polyLess(const hkndPlanarSimplificationImpl::EdgePolyPair &, const hkndPlanarSimplificationImpl::EdgePolyPair &);
    static bool edgeLess(const hkndPlanarSimplificationImpl::EdgePolyPair &, const hkndPlanarSimplificationImpl::EdgePolyPair &);
    static bool edgeEqual(const hkndPlanarSimplificationImpl::EdgePolyPair &, const hkndPlanarSimplificationImpl::EdgePolyPair &);
    hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> m_edgeId;  // 0x0
    unsigned int m_vPolyIdx;  // 0x4
};

class Simplifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Simplifier(hkcdPlanarGeometry *, const hkcdVertexGeometry *);
    void execute();
    bool buildSimplifyingSolidForBoundedGroup(hkcdPlanarSolid &, const hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkLocalArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> > &, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> &, unsigned int);
protected:
    void simplifyCoplanar(const hkndPlanarSimplificationImpl::PolyMtlPair *, int, unsigned int);
    void simplifyBoundedGroup(const hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &, unsigned int);
    void collectBoundaryEdges(const hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator> &);
    void extractBoundaryPlanes(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, const hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> &);
    hkcdPlanarGeometry & m_planarGeom;  // 0x0
    const hkcdVertexGeometry & m_vertexGeom;  // 0x8
    hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator> m_edgePolyPairs;  // 0x10
    hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> m_polyGroupIds;  // 0x20
    hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> m_boundaryPlanes;  // 0x30
    hkcdPlanarGeometry m_workingGeom;  // 0x40
    hkcdPlanarSolid m_workingSolid;  // 0x70
    hkcdConvexCellsTree2D m_workingRegions;  // 0xa0
    hkPseudoRandomGenerator m_rng;  // 0xd0
};

}  // namespace hkndPlanarSimplificationImpl
