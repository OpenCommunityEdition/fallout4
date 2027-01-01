#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"

extern hkClass hkcdPlanarGeometryPrimitivesPlaneClass;

namespace hkcdPlanarGeometryPrimitives {

const hkClass &Plane::staticClass() {
    return hkcdPlanarGeometryPrimitivesPlaneClass;
}

}  // namespace hkcdPlanarGeometryPrimitives
