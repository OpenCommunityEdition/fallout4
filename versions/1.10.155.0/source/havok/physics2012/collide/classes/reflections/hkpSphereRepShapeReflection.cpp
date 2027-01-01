#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/heightfield/hkpsphererepshape.h"

extern const hkClass hkpSphereRepShapeClass;
extern const hkClass hkpShapeClass;
extern const hkTypeInfo hkpSphereRepShapeTypeInfo;

const hkClass hkpSphereRepShapeClass(
    "hkpSphereRepShape",
    &hkpShapeClass,
    sizeof(hkpSphereRepShape),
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

const hkClass &hkpSphereRepShape::staticClass() {
    return hkpSphereRepShapeClass;
}

static void cleanupLoadedObjecthkpSphereRepShape(void *p) {
    static_cast<hkpSphereRepShape *>(p)->~hkpSphereRepShape();
}

static void finishLoadedObjecthkpSphereRepShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSphereRepShape(f);
}

const hkTypeInfo hkpSphereRepShapeTypeInfo(
    "hkpSphereRepShape",
    "!hkpSphereRepShape",
    finishLoadedObjecthkpSphereRepShape,
    cleanupLoadedObjecthkpSphereRepShape,
    getVtablehkpSphereRepShape(),
    sizeof(hkpSphereRepShape));
