#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"

extern hkClass hkcdPlanarEntityClass;

const hkClass &hkcdPlanarEntity::staticClass() {
    return hkcdPlanarEntityClass;
}
