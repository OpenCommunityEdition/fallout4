#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"

extern const hkClass hkcdPlanarGeometryPrimitivesPlaneClass;
extern const hkTypeInfo hkcdPlanarGeometryPrimitivesPlaneTypeInfo;

const hkInternalClassMember hkcdPlanarGeometryPrimitives::Plane::Members[] = {
    {"iEqn", 0, 0, hkClassMember::TYPE_INT64, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hkcdPlanarGeometryPrimitives::Plane, m_iEqn), 0},
    {"dEqn", 0, 0, hkClassMember::TYPE_INT64, hkClassMember::TYPE_VOID, 4, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkcdPlanarGeometryPrimitives::Plane, m_dEqn), 0},
};

const hkClass hkcdPlanarGeometryPrimitivesPlaneClass(
    "hkcdPlanarGeometryPrimitivesPlane",
    0,
    sizeof(hkcdPlanarGeometryPrimitives::Plane),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarGeometryPrimitives::Plane::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarGeometryPrimitives::Plane::staticClass() {
    return hkcdPlanarGeometryPrimitivesPlaneClass;
}

static void finishLoadedObjecthkcdPlanarGeometryPrimitivesPlane(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarGeometryPrimitives::Plane(f);
}

static void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesPlane(void *p) {
    static_cast<hkcdPlanarGeometryPrimitives::Plane *>(p)->~Plane();
}

const hkTypeInfo hkcdPlanarGeometryPrimitivesPlaneTypeInfo(
    "hkcdPlanarGeometryPrimitivesPlane",
    "!hkcdPlanarGeometryPrimitives::Plane",
    finishLoadedObjecthkcdPlanarGeometryPrimitivesPlane,
    cleanupLoadedObjecthkcdPlanarGeometryPrimitivesPlane,
    0,
    sizeof(hkcdPlanarGeometryPrimitives::Plane));
