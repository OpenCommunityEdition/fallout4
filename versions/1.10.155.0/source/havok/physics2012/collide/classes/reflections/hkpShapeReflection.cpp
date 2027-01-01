#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

extern const hkClass hkpShapeClass;
extern const hkClass hkpShapeBaseClass;
extern const hkTypeInfo hkpShapeTypeInfo;

static const hkInternalClassMember hkpShapeClass_Members[] = {
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpShape, m_userData), 0},
};

const hkClass hkpShapeClass(
    "hkpShape",
    &hkpShapeBaseClass,
    sizeof(hkpShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpShapeClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkpShape::staticClass() {
    return hkpShapeClass;
}

static void finishLoadedObjecthkpShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpShape(f);
}

static void cleanupLoadedObjecthkpShape(void *p) {
    static_cast<hkpShape *>(p)->~hkpShape();
}

static const void *getVtablehkpShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpShape(f);
    return u.pointer;
}

const hkTypeInfo hkpShapeTypeInfo(
    "hkpShape",
    "!hkpShape",
    finishLoadedObjecthkpShape,
    cleanupLoadedObjecthkpShape,
    getVtablehkpShape(),
    sizeof(hkpShape));
