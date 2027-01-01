#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"

extern const hkClass hkReferencedObjectClass;
extern const hkClass hkcdPlanarGeometryPrimitivesCollection28Class;

const hkClass hkcdPlanarGeometryPrimitivesCollection28Class("hkcdPlanarGeometryPrimitivesCollection28", &hkReferencedObjectClass,
    sizeof(hkcdPlanarGeometryPrimitives::Collection<28>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarGeometryPrimitives::Collection<28>::Members), 4, 0, 0, 0, 0);
