#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"

extern hkClass hkcdPlanarGeometryPlanesCollectionClass;

const hkClass &hkcdPlanarGeometryPlanesCollection::staticClass() {
    return hkcdPlanarGeometryPlanesCollectionClass;
}
