#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"

extern const hkClass hknpSphereShapeClass;
extern const hkClass hknpConvexShapeClass;
extern const hkTypeInfo hknpSphereShapeTypeInfo;

const hkClass hknpSphereShapeClass(
    "hknpSphereShape",
    &hknpConvexShapeClass,
    sizeof(hknpSphereShape),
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

const hkClass &hknpSphereShape::staticClass() {
    return hknpSphereShapeClass;
}

static void finishLoadedObjecthknpSphereShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpSphereShape(f);
}

static void cleanupLoadedObjecthknpSphereShape(void *p) {
    static_cast<hknpSphereShape *>(p)->~hknpSphereShape();
}

static const void *getVtablehknpSphereShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpSphereShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpSphereShape(f);
    return u.pointer;
}

const hkTypeInfo hknpSphereShapeTypeInfo(
    "hknpSphereShape",
    "!hknpSphereShape",
    finishLoadedObjecthknpSphereShape,
    cleanupLoadedObjecthknpSphereShape,
    getVtablehknpSphereShape(),
    sizeof(hknpSphereShape));
