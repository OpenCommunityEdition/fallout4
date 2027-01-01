#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"

extern hkClass hkcdPlanarGeometryPolygonCollectionClass;

const hkClass &hkcdPlanarGeometryPolygonCollection::staticClass() {
    return hkcdPlanarGeometryPolygonCollectionClass;
}
