#pragma once
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"
#include "havok/source/common/base/types/hkhandle.h"

class hkcdPlanarGeometryPlanesCollection;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; struct Plane; }
namespace hkcdVertexGeometryImpl { struct VertexLinePair; struct VertexPlanePair; struct VertexPlanePairLess; }

namespace hkcdVertexGeometryImpl {

struct VertexLinePair {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static bool less(const hkcdVertexGeometryImpl::VertexLinePair &, const hkcdVertexGeometryImpl::VertexLinePair &);
    static bool equal(const hkcdVertexGeometryImpl::VertexLinePair &, const hkcdVertexGeometryImpl::VertexLinePair &);
    int m_vtxId;  // 0x0
    hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant> m_lineId;  // 0x4
};

struct VertexPlanePair {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_planeId;  // 0x0
    int m_vertexIdx;  // 0x4
};

struct VertexPlanePairLess {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    VertexPlanePairLess(const hkcdVertexGeometryImpl::VertexPlanePairLess &);
    VertexPlanePairLess(const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPrimitives::Plane &, const hkcdPlanarGeometryPlanesCollection *);
    unsigned int operator()(const hkcdVertexGeometryImpl::VertexPlanePair &, const hkcdVertexGeometryImpl::VertexPlanePair &) const;
    const hkcdPlanarGeometryPrimitives::Plane & m_edgePlane0;  // 0x0
    const hkcdPlanarGeometryPrimitives::Plane & m_edgePlane1;  // 0x8
    const hkcdPlanarGeometryPlanesCollection * m_geomPlanes;  // 0x10
};

}  // namespace hkcdVertexGeometryImpl
