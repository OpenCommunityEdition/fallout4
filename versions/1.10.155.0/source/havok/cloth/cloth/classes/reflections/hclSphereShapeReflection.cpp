#include "havok/cloth/cloth/collide/shape/sphere/hclsphereshape.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclSphereShapeClass;
extern const hkClass hkSphereClass;
extern const hkClass hclShapeClass;
extern const hkTypeInfo hclSphereShapeTypeInfo;

const hkInternalClassMember hclSphereShape::Members[] = {
    {"sphere", &hkSphereClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSphereShape, m_sphere), 0},
};

const hkClass hclSphereShapeClass(
    "hclSphereShape",
    &hclShapeClass,
    sizeof(hclSphereShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSphereShape::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclSphereShape::staticClass() {
    return hclSphereShapeClass;
}

static void cleanupLoadedObjecthclSphereShape(void *p) {
    static_cast<hclSphereShape *>(p)->~hclSphereShape();
}

static const void *getVtablehclSphereShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSphereShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSphereShape(f);
    return u.pointer;
}

static void finishLoadedObjecthclSphereShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSphereShape(f);
}

const hkTypeInfo hclSphereShapeTypeInfo(
    "hclSphereShape",
    "!hclSphereShape",
    finishLoadedObjecthclSphereShape,
    cleanupLoadedObjecthclSphereShape,
    getVtablehclSphereShape(),
    sizeof(hclSphereShape));
