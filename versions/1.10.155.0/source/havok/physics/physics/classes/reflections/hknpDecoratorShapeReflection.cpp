#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/decorator/hknpdecoratorshape.h"

extern const hkClass hknpDecoratorShapeClass;
extern const hkClass hknpShapeClass;
extern const hkTypeInfo hknpDecoratorShapeTypeInfo;

static const hkInternalClassMember hknpDecoratorShapeClass_Members[] = {
    {"coreShape", &hknpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpDecoratorShape, m_coreShape), 0},
    {"coreShapeSize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpDecoratorShape, m_coreShapeSize), 0},
};

const hkClass hknpDecoratorShapeClass(
    "hknpDecoratorShape",
    &hknpShapeClass,
    sizeof(hknpDecoratorShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpDecoratorShapeClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpDecoratorShape::staticClass() {
    return hknpDecoratorShapeClass;
}

static void finishLoadedObjecthknpDecoratorShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpDecoratorShape(f);
}

static void cleanupLoadedObjecthknpDecoratorShape(void *p) {
    static_cast<hknpDecoratorShape *>(p)->~hknpDecoratorShape();
}

static const void *getVtablehknpDecoratorShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpDecoratorShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpDecoratorShape(f);
    return u.pointer;
}

const hkTypeInfo hknpDecoratorShapeTypeInfo(
    "hknpDecoratorShape",
    "!hknpDecoratorShape",
    finishLoadedObjecthknpDecoratorShape,
    cleanupLoadedObjecthknpDecoratorShape,
    getVtablehknpDecoratorShape(),
    sizeof(hknpDecoratorShape));
