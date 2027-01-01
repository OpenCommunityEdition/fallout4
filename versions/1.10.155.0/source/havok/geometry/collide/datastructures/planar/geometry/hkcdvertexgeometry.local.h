#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"

class hkcdPlanarGeometryPlanesCollection;
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; struct Plane; }
namespace hkcdVertexGeometryImpl { struct VertexLinePair; struct VertexPlanePair; struct VertexPlanePairLess; }

namespace hkcdVertexGeometryImpl {

struct VertexLinePair {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexLinePair);
    static bool less(const hkcdVertexGeometryImpl::VertexLinePair &, const hkcdVertexGeometryImpl::VertexLinePair &);
    static bool equal(const hkcdVertexGeometryImpl::VertexLinePair &, const hkcdVertexGeometryImpl::VertexLinePair &);
    int m_vtxId;
    hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant> m_lineId;
};

struct VertexPlanePair {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexPlanePair);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_planeId;
    int m_vertexIdx;
};

struct VertexPlanePairLess {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexPlanePairLess);
    VertexPlanePairLess(const hkcdVertexGeometryImpl::VertexPlanePairLess &);
    VertexPlanePairLess(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPlanesCollection *);
    unsigned int operator()(const hkcdVertexGeometryImpl::VertexPlanePair &, const hkcdVertexGeometryImpl::VertexPlanePair &) const;
    const hkcdPlanarGeometryPrimitives::Plane &m_edgePlane0;
    const hkcdPlanarGeometryPrimitives::Plane &m_edgePlane1;
    const hkcdPlanarGeometryPlanesCollection *m_geomPlanes;
};

}  // namespace hkcdVertexGeometryImpl
