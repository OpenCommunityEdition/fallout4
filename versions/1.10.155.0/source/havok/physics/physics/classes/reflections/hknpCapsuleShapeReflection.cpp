#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/convex/capsule/hknpcapsuleshape.h"

extern const hkClass hknpCapsuleShapeClass;
extern const hkClass hknpConvexPolytopeShapeClass;
extern const hkTypeInfo hknpCapsuleShapeTypeInfo;

static const hkInternalClassMember hknpCapsuleShapeClass_Members[] = {
    {"a", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCapsuleShape, m_a), 0},
    {"b", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCapsuleShape, m_b), 0},
};

const hkClass hknpCapsuleShapeClass(
    "hknpCapsuleShape",
    &hknpConvexPolytopeShapeClass,
    sizeof(hknpCapsuleShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpCapsuleShapeClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpCapsuleShape::staticClass() {
    return hknpCapsuleShapeClass;
}

static void finishLoadedObjecthknpCapsuleShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpCapsuleShape(f);
}

static void cleanupLoadedObjecthknpCapsuleShape(void *p) {
    static_cast<hknpCapsuleShape *>(p)->~hknpCapsuleShape();
}

static const void *getVtablehknpCapsuleShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpCapsuleShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpCapsuleShape(f);
    return u.pointer;
}

const hkTypeInfo hknpCapsuleShapeTypeInfo(
    "hknpCapsuleShape",
    "!hknpCapsuleShape",
    finishLoadedObjecthknpCapsuleShape,
    cleanupLoadedObjecthknpCapsuleShape,
    getVtablehknpCapsuleShape(),
    sizeof(hknpCapsuleShape));
