#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"

extern const hkClass hknpScaledConvexShapeBaseClass;
extern const hkClass hknpScaledConvexShapeClass;
extern const hkClass hknpShapeSignalsClass;
extern const hkTypeInfo hknpScaledConvexShapeTypeInfo;
extern const hkClass hknpDecoratorShapeClass;
extern const hkTypeInfo hknpScaledConvexShapeBaseTypeInfo;

const hkInternalClassMember hknpScaledConvexShape::Members[] = {
    {"mutationSignals", &hknpShapeSignalsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpScaledConvexShape, m_mutationSignals), 0},
};

const hkClass hknpScaledConvexShapeClass(
    "hknpScaledConvexShape",
    &hknpScaledConvexShapeBaseClass,
    sizeof(hknpScaledConvexShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpScaledConvexShape::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpScaledConvexShape::staticClass() {
    return hknpScaledConvexShapeClass;
}

static void finishLoadedObjecthknpScaledConvexShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpScaledConvexShape(f);
}

static void cleanupLoadedObjecthknpScaledConvexShape(void *p) {
    static_cast<hknpScaledConvexShape *>(p)->~hknpScaledConvexShape();
}

static const void *getVtablehknpScaledConvexShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpScaledConvexShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpScaledConvexShape(f);
    return u.pointer;
}

const hkTypeInfo hknpScaledConvexShapeTypeInfo(
    "hknpScaledConvexShape",
    "!hknpScaledConvexShape",
    finishLoadedObjecthknpScaledConvexShape,
    cleanupLoadedObjecthknpScaledConvexShape,
    getVtablehknpScaledConvexShape(),
    sizeof(hknpScaledConvexShape));

const hkInternalClassMember hknpScaledConvexShapeBase::Members[] = {
    {"scale", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpScaledConvexShapeBase, m_scale), 0},
    {"translation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpScaledConvexShapeBase, m_translation), 0},
};

const hkClass hknpScaledConvexShapeBaseClass(
    "hknpScaledConvexShapeBase",
    &hknpDecoratorShapeClass,
    sizeof(hknpScaledConvexShapeBase),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpScaledConvexShapeBase::Members),
    2,
    0,
    0,
    0,
    2);

const hkClass &hknpScaledConvexShapeBase::staticClass() {
    return hknpScaledConvexShapeBaseClass;
}

static void finishLoadedObjecthknpScaledConvexShapeBase(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpScaledConvexShapeBase(f);
}

static void cleanupLoadedObjecthknpScaledConvexShapeBase(void *p) {
    static_cast<hknpScaledConvexShapeBase *>(p)->~hknpScaledConvexShapeBase();
}

static const void *getVtablehknpScaledConvexShapeBase() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpScaledConvexShapeBase)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpScaledConvexShapeBase(f);
    return u.pointer;
}

const hkTypeInfo hknpScaledConvexShapeBaseTypeInfo(
    "hknpScaledConvexShapeBase",
    "!hknpScaledConvexShapeBase",
    finishLoadedObjecthknpScaledConvexShapeBase,
    cleanupLoadedObjecthknpScaledConvexShapeBase,
    getVtablehknpScaledConvexShapeBase(),
    sizeof(hknpScaledConvexShapeBase));
