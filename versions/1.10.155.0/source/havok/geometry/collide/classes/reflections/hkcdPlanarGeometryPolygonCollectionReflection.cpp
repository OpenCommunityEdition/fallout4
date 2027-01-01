#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"

extern const hkClass hkcdPlanarGeometryPolygonCollectionClass;
extern const hkClass hkcdPlanarGeometryPrimitivesCollection28Class;
extern const hkTypeInfo hkcdPlanarGeometryPolygonCollectionTypeInfo;

const hkClass hkcdPlanarGeometryPolygonCollectionClass(
    "hkcdPlanarGeometryPolygonCollection",
    &hkcdPlanarGeometryPrimitivesCollection28Class,
    sizeof(hkcdPlanarGeometryPolygonCollection),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarGeometryPolygonCollection::staticClass() {
    return hkcdPlanarGeometryPolygonCollectionClass;
}

static void finishLoadedObjecthkcdPlanarGeometryPolygonCollection(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarGeometryPolygonCollection(f);
}

static void cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection(void *p) {
    static_cast<hkcdPlanarGeometryPolygonCollection *>(p)->~hkcdPlanarGeometryPolygonCollection();
}

static const void *getVtablehkcdPlanarGeometryPolygonCollection() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkcdPlanarGeometryPolygonCollection)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkcdPlanarGeometryPolygonCollection(f);
    return u.pointer;
}

const hkTypeInfo hkcdPlanarGeometryPolygonCollectionTypeInfo(
    "hkcdPlanarGeometryPolygonCollection",
    "!hkcdPlanarGeometryPolygonCollection",
    finishLoadedObjecthkcdPlanarGeometryPolygonCollection,
    cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection,
    getVtablehkcdPlanarGeometryPolygonCollection(),
    sizeof(hkcdPlanarGeometryPolygonCollection));
