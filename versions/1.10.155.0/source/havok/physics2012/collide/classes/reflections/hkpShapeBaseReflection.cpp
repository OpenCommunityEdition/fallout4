#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/hkpshapebase.h"

extern const hkClass hkpShapeBaseClass;
extern const hkClass hkcdShapeClass;
extern const hkTypeInfo hkpShapeBaseTypeInfo;

const hkClass hkpShapeBaseClass(
    "hkpShapeBase",
    &hkcdShapeClass,
    sizeof(hkpShapeBase),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkpShapeBase::staticClass() {
    return hkpShapeBaseClass;
}

static void finishLoadedObjecthkpShapeBase(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpShapeBase(f);
}

static void cleanupLoadedObjecthkpShapeBase(void *p) {
    static_cast<hkpShapeBase *>(p)->~hkpShapeBase();
}

static const void *getVtablehkpShapeBase() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpShapeBase)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpShapeBase(f);
    return u.pointer;
}

const hkTypeInfo hkpShapeBaseTypeInfo(
    "hkpShapeBase",
    "!hkpShapeBase",
    finishLoadedObjecthkpShapeBase,
    cleanupLoadedObjecthkpShapeBase,
    getVtablehkpShapeBase(),
    sizeof(hkpShapeBase));
