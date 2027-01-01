#pragma once
#include "havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree2d.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"

struct hkContainerHeapAllocator;
template <class T, int U, class V> struct hkHandle;
template <class T> class hkLocalArray;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }
namespace hkndPlanarSimplificationImpl { struct EdgePolyPair; struct PolyMtlPair; }

namespace hkndPlanarSimplificationImpl {

struct PolyMtlPair {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PolyMtlPair);
    static bool less(const hkndPlanarSimplificationImpl::PolyMtlPair &, const hkndPlanarSimplificationImpl::PolyMtlPair &);
    unsigned int m_materialId;
    hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> m_vPolyId;
};

struct EdgePolyPair {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(EdgePolyPair);
    static bool polyLess(const hkndPlanarSimplificationImpl::EdgePolyPair &, const hkndPlanarSimplificationImpl::EdgePolyPair &);
    static bool edgeLess(const hkndPlanarSimplificationImpl::EdgePolyPair &, const hkndPlanarSimplificationImpl::EdgePolyPair &);
    static bool edgeEqual(const hkndPlanarSimplificationImpl::EdgePolyPair &, const hkndPlanarSimplificationImpl::EdgePolyPair &);
    hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> m_edgeId;
    unsigned int m_vPolyIdx;
};

class Simplifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Simplifier);
    Simplifier(hkcdPlanarGeometry *, const hkcdVertexGeometry *);
    void execute();
    bool buildSimplifyingSolidForBoundedGroup(hkcdPlanarSolid &, const hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkLocalArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> > &, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> &, unsigned int);
protected:
    void simplifyCoplanar(const hkndPlanarSimplificationImpl::PolyMtlPair *, int, unsigned int);
    void simplifyBoundedGroup(const hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &, unsigned int);
    void collectBoundaryEdges(const hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator> &);
    void extractBoundaryPlanes(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, const hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> &);
    hkcdPlanarGeometry &m_planarGeom;
    const hkcdVertexGeometry &m_vertexGeom;
    hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator> m_edgePolyPairs;
    hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> m_polyGroupIds;
    hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> m_boundaryPlanes;
    hkcdPlanarGeometry m_workingGeom;
    hkcdPlanarSolid m_workingSolid;
    hkcdConvexCellsTree2D m_workingRegions;
    hkPseudoRandomGenerator m_rng;
};

}  // namespace hkndPlanarSimplificationImpl
