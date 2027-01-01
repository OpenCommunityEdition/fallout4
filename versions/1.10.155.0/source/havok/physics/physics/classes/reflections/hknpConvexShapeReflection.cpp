#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshape.h"

extern const hkClass hknpConvexShapeClass;
extern const hkClass hknpShapeClass;
extern const hkTypeInfo hknpConvexShapeTypeInfo;

const hkInternalClassMember hknpConvexShape::Members[] = {
    {"vertices", 0, 0, hkClassMember::TYPE_RELARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hknpConvexShape, m_vertices), 0},
};

const hkClass hknpConvexShapeClass(
    "hknpConvexShape",
    &hknpShapeClass,
    sizeof(hknpConvexShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpConvexShape::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpConvexShape::staticClass() {
    return hknpConvexShapeClass;
}

static void finishLoadedObjecthknpConvexShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpConvexShape(f);
}

static void cleanupLoadedObjecthknpConvexShape(void *p) {
    static_cast<hknpConvexShape *>(p)->~hknpConvexShape();
}

static const void *getVtablehknpConvexShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpConvexShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpConvexShape(f);
    return u.pointer;
}

const hkTypeInfo hknpConvexShapeTypeInfo(
    "hknpConvexShape",
    "!hknpConvexShape",
    finishLoadedObjecthknpConvexShape,
    cleanupLoadedObjecthknpConvexShape,
    getVtablehknpConvexShape(),
    sizeof(hknpConvexShape));
