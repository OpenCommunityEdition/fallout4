#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"

extern hkClass hkcdPlanarGeometryClass;

const hkClass &hkcdPlanarGeometry::staticClass() {
    return hkcdPlanarGeometryClass;
}
