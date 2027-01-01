#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"

extern hkClass hkcdPlanarSolidNodeStorageClass;
extern hkClass hkcdPlanarSolidNodeClass;
extern hkClass hkcdPlanarSolidClass;

const hkClass &hkcdPlanarSolid::NodeStorage::staticClass() {
    return hkcdPlanarSolidNodeStorageClass;
}

const hkClass &hkcdPlanarSolid::Node::staticClass() {
    return hkcdPlanarSolidNodeClass;
}

const hkClass &hkcdPlanarSolid::staticClass() {
    return hkcdPlanarSolidClass;
}
