#include "havok/cloth/cloth/collide/shape/capsule/hclcapsuleshape.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclCapsuleShapeClass;
extern const hkClass hclShapeClass;
extern const hkTypeInfo hclCapsuleShapeTypeInfo;

const hkInternalClassMember hclCapsuleShape::Members[] = {
    {"start", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCapsuleShape, m_start), 0},
    {"end", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCapsuleShape, m_end), 0},
    {"dir", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCapsuleShape, m_dir), 0},
    {"radius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCapsuleShape, m_radius), 0},
    {"capLenSqrdInv", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCapsuleShape, m_capLenSqrdInv), 0},
};

const hkClass hclCapsuleShapeClass(
    "hclCapsuleShape",
    &hclShapeClass,
    sizeof(hclCapsuleShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclCapsuleShape::Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hclCapsuleShape::staticClass() {
    return hclCapsuleShapeClass;
}

static void cleanupLoadedObjecthclCapsuleShape(void *p) {
    static_cast<hclCapsuleShape *>(p)->~hclCapsuleShape();
}

static const void *getVtablehclCapsuleShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclCapsuleShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclCapsuleShape(f);
    return u.pointer;
}

static void finishLoadedObjecthclCapsuleShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclCapsuleShape(f);
}

const hkTypeInfo hclCapsuleShapeTypeInfo(
    "hclCapsuleShape",
    "!hclCapsuleShape",
    finishLoadedObjecthclCapsuleShape,
    cleanupLoadedObjecthclCapsuleShape,
    getVtablehclCapsuleShape(),
    sizeof(hclCapsuleShape));
