#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/dummy/hknpdummyshape.h"

extern const hkClass hknpDummyShapeClass;
extern const hkClass hkAabbClass;
extern const hkClass hknpShapeSignalsClass;
extern const hkClass hknpShapeClass;
extern const hkTypeInfo hknpDummyShapeTypeInfo;

const hkInternalClassMember hknpDummyShape::Members[] = {
    {"aabb", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpDummyShape, m_aabb), 0},
    {"signals", &hknpShapeSignalsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpDummyShape, m_signals), 0},
};

const hkClass hknpDummyShapeClass(
    "hknpDummyShape",
    &hknpShapeClass,
    sizeof(hknpDummyShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpDummyShape::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpDummyShape::staticClass() {
    return hknpDummyShapeClass;
}

static void finishLoadedObjecthknpDummyShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpDummyShape(f);
}

static void cleanupLoadedObjecthknpDummyShape(void *p) {
    static_cast<hknpDummyShape *>(p)->~hknpDummyShape();
}

static const void *getVtablehknpDummyShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpDummyShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpDummyShape(f);
    return u.pointer;
}

const hkTypeInfo hknpDummyShapeTypeInfo(
    "hknpDummyShape",
    "!hknpDummyShape",
    finishLoadedObjecthknpDummyShape,
    cleanupLoadedObjecthknpDummyShape,
    getVtablehknpDummyShape(),
    sizeof(hknpDummyShape));
