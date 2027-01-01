#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.local.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"

hkcdVertexGeometry::~hkcdVertexGeometry() {
}

hkcdVertexGeometry::VPolygonCollectionBase::VPolygonCollectionBase() {
    clear();
}

hkcdVertexGeometry::VPolygonCollectionBase::VPolygonCollectionBase(const hkcdVertexGeometry::VPolygonCollectionBase &arVPolygonCollectionBase) {
    copy(arVPolygonCollectionBase);
}

namespace hkcdVertexGeometryImpl {

bool VertexLinePair::less(const VertexLinePair &arVertexLinePair, const VertexLinePair &arVertexLinePair2) {
    return arVertexLinePair.m_lineId.value() < arVertexLinePair2.m_lineId.value();
}

bool VertexLinePair::equal(const VertexLinePair &arVertexLinePair, const VertexLinePair &arVertexLinePair2) {
    return arVertexLinePair.m_lineId.value() == arVertexLinePair2.m_lineId.value();
}

VertexPlanePairLess::VertexPlanePairLess(const hkcdPlanarGeometryPrimitives::Plane &arPlane,
                                         const hkcdPlanarGeometryPrimitives::Plane &arPlane2,
                                         const hkcdPlanarGeometryPlanesCollection *apHkcdPlanarGeometryPlanesCollection) :
                                         m_edgePlane0(arPlane), m_edgePlane1(arPlane2),
                                         m_geomPlanes(apHkcdPlanarGeometryPlanesCollection) {}

VertexPlanePairLess::VertexPlanePairLess(const VertexPlanePairLess &arVertexPlanePairLess) :
                                         m_edgePlane0(arVertexPlanePairLess.m_edgePlane0),
                                         m_edgePlane1(arVertexPlanePairLess.m_edgePlane1),
                                         m_geomPlanes(arVertexPlanePairLess.m_geomPlanes) {}

}  // namespace hkcdVertexGeometryImpl
