#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"

extern const hkClass hknpTriangleShapeClass;
extern const hkClass hknpConvexPolytopeShapeClass;
extern const hkTypeInfo hknpTriangleShapeTypeInfo;

const hkClass hknpTriangleShapeClass(
    "hknpTriangleShape",
    &hknpConvexPolytopeShapeClass,
    sizeof(hknpTriangleShape),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    1);

const hkClass &hknpTriangleShape::staticClass() {
    return hknpTriangleShapeClass;
}

static void finishLoadedObjecthknpTriangleShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpTriangleShape(f);
}

static void cleanupLoadedObjecthknpTriangleShape(void *p) {
    static_cast<hknpTriangleShape *>(p)->~hknpTriangleShape();
}

static const void *getVtablehknpTriangleShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpTriangleShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpTriangleShape(f);
    return u.pointer;
}

const hkTypeInfo hknpTriangleShapeTypeInfo(
    "hknpTriangleShape",
    "!hknpTriangleShape",
    finishLoadedObjecthknpTriangleShape,
    cleanupLoadedObjecthknpTriangleShape,
    getVtablehknpTriangleShape(),
    sizeof(hknpTriangleShape));
