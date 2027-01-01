#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"

namespace hkcdOperandImpl { struct SrcPoly; }
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; }

namespace hkcdOperandImpl {

struct SrcPoly {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SrcPoly);
    static bool less(const hkcdOperandImpl::SrcPoly &, const hkcdOperandImpl::SrcPoly &);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getSupportPlaneId() const;
    int getSource() const;
    void set(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, int);
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId;
    unsigned int m_uid;
};

}  // namespace hkcdOperandImpl
