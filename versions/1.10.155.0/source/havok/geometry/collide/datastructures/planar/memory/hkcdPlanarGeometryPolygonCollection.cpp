#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkcdPlanarGeometryPolygonCollection::hkcdPlanarGeometryPolygonCollection() {
    clear();
}

hkcdPlanarGeometryPolygonCollection::hkcdPlanarGeometryPolygonCollection(const hkcdPlanarGeometryPolygonCollection &arHkcdPlanarGeometryPolygonCollection) {
    copy(arHkcdPlanarGeometryPolygonCollection);
}

hkcdPlanarGeometryPolygonCollection::hkcdPlanarGeometryPolygonCollection(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                         hkcdPlanarGeometryPrimitives::Collection<28>(aFinishLoadedObjectFlag) {}
