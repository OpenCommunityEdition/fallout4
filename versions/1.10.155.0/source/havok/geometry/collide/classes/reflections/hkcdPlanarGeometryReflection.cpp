#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"

extern const hkClass hkcdPlanarGeometryClass;
extern const hkClass hkcdPlanarGeometryPlanesCollectionClass;
extern const hkClass hkcdPlanarGeometryPolygonCollectionClass;
extern const hkClass hkcdPlanarEntityClass;
extern const hkTypeInfo hkcdPlanarGeometryTypeInfo;

const hkInternalClassMember hkcdPlanarGeometry::Members[] = {
    {"planes", &hkcdPlanarGeometryPlanesCollectionClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarGeometry, m_planes), 0},
    {"polys", &hkcdPlanarGeometryPolygonCollectionClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarGeometry, m_polys), 0},
    {"vertices", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkcdPlanarGeometry, m_vertices), 0},
};

const hkClass hkcdPlanarGeometryClass(
    "hkcdPlanarGeometry",
    &hkcdPlanarEntityClass,
    sizeof(hkcdPlanarGeometry),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarGeometry::Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarGeometry::staticClass() {
    return hkcdPlanarGeometryClass;
}

static void finishLoadedObjecthkcdPlanarGeometry(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarGeometry(f);
}

static void cleanupLoadedObjecthkcdPlanarGeometry(void *p) {
    static_cast<hkcdPlanarGeometry *>(p)->~hkcdPlanarGeometry();
}

static const void *getVtablehkcdPlanarGeometry() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkcdPlanarGeometry)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkcdPlanarGeometry(f);
    return u.pointer;
}

const hkTypeInfo hkcdPlanarGeometryTypeInfo(
    "hkcdPlanarGeometry",
    "!hkcdPlanarGeometry",
    finishLoadedObjecthkcdPlanarGeometry,
    cleanupLoadedObjecthkcdPlanarGeometry,
    getVtablehkcdPlanarGeometry(),
    sizeof(hkcdPlanarGeometry));
