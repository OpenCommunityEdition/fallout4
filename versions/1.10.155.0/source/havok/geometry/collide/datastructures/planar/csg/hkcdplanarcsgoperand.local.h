#pragma once
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/source/common/base/types/hkhandle.h"

namespace hkcdOperandImpl { struct SrcPoly; }
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

namespace hkcdOperandImpl {

struct SrcPoly {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static bool less(const hkcdOperandImpl::SrcPoly &, const hkcdOperandImpl::SrcPoly &);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getSupportPlaneId() const;
    int getSource() const;
    void set(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, int);
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId;  // 0x0
    unsigned int m_uid;  // 0x4
};

}  // namespace hkcdOperandImpl
