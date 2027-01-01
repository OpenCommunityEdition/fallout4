#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/filter/constraint/hknpconstraintcollisionfilter.h"

extern const hkClass hknpConstraintCollisionFilterClass;
extern const hkClass hknpPairCollisionFilterClass;
extern const hkTypeInfo hknpConstraintCollisionFilterTypeInfo;

const hkInternalClassMember hknpConstraintCollisionFilter::Members[] = {
    {"subscribedWorld", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpConstraintCollisionFilter, m_subscribedWorld), 0},
};

const hkClass hknpConstraintCollisionFilterClass(
    "hknpConstraintCollisionFilter",
    &hknpPairCollisionFilterClass,
    sizeof(hknpConstraintCollisionFilter),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpConstraintCollisionFilter::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpConstraintCollisionFilter::staticClass() {
    return hknpConstraintCollisionFilterClass;
}

static void finishLoadedObjecthknpConstraintCollisionFilter(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpConstraintCollisionFilter(f);
}

static void cleanupLoadedObjecthknpConstraintCollisionFilter(void *p) {
    static_cast<hknpConstraintCollisionFilter *>(p)->~hknpConstraintCollisionFilter();
}

static const void *getVtablehknpConstraintCollisionFilter() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpConstraintCollisionFilter)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpConstraintCollisionFilter(f);
    return u.pointer;
}

const hkTypeInfo hknpConstraintCollisionFilterTypeInfo(
    "hknpConstraintCollisionFilter",
    "!hknpConstraintCollisionFilter",
    finishLoadedObjecthknpConstraintCollisionFilter,
    cleanupLoadedObjecthknpConstraintCollisionFilter,
    getVtablehknpConstraintCollisionFilter(),
    sizeof(hknpConstraintCollisionFilter));
