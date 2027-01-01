#include "havok/cloth/cloth/collide/shape/plane/hclplaneshape.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclPlaneShapeClass;
extern const hkClass hclShapeClass;
extern const hkTypeInfo hclPlaneShapeTypeInfo;

const hkInternalClassMember hclPlaneShape::Members[] = {
    {"planeEquation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclPlaneShape, m_planeEquation), 0},
};

const hkClass hclPlaneShapeClass(
    "hclPlaneShape",
    &hclShapeClass,
    sizeof(hclPlaneShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclPlaneShape::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclPlaneShape::staticClass() {
    return hclPlaneShapeClass;
}

static void cleanupLoadedObjecthclPlaneShape(void *p) {
    static_cast<hclPlaneShape *>(p)->~hclPlaneShape();
}

static const void *getVtablehclPlaneShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclPlaneShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclPlaneShape(f);
    return u.pointer;
}

static void finishLoadedObjecthclPlaneShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclPlaneShape(f);
}

const hkTypeInfo hclPlaneShapeTypeInfo(
    "hclPlaneShape",
    "!hclPlaneShape",
    finishLoadedObjecthclPlaneShape,
    cleanupLoadedObjecthclPlaneShape,
    getVtablehclPlaneShape(),
    sizeof(hclPlaneShape));
