#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/filter/disablecollision/hknpdisablecollisionfilter.h"

extern const hkClass hknpDisableCollisionFilterClass;
extern const hkClass hknpCollisionFilterClass;
extern const hkTypeInfo hknpDisableCollisionFilterTypeInfo;

const hkClass hknpDisableCollisionFilterClass(
    "hknpDisableCollisionFilter",
    &hknpCollisionFilterClass,
    sizeof(hknpDisableCollisionFilter),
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

const hkClass &hknpDisableCollisionFilter::staticClass() {
    return hknpDisableCollisionFilterClass;
}

static void finishLoadedObjecthknpDisableCollisionFilter(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpDisableCollisionFilter(f);
}

static void cleanupLoadedObjecthknpDisableCollisionFilter(void *p) {
    static_cast<hknpDisableCollisionFilter *>(p)->~hknpDisableCollisionFilter();
}

static const void *getVtablehknpDisableCollisionFilter() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpDisableCollisionFilter)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpDisableCollisionFilter(f);
    return u.pointer;
}

const hkTypeInfo hknpDisableCollisionFilterTypeInfo(
    "hknpDisableCollisionFilter",
    "!hknpDisableCollisionFilter",
    finishLoadedObjecthknpDisableCollisionFilter,
    cleanupLoadedObjecthknpDisableCollisionFilter,
    getVtablehknpDisableCollisionFilter(),
    sizeof(hknpDisableCollisionFilter));
