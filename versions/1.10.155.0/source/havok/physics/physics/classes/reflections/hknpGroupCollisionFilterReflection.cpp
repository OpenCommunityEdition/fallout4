#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/filter/group/hknpgroupcollisionfilter.h"

extern const hkClass hknpGroupCollisionFilterClass;
extern const hkClass hknpCollisionFilterClass;
extern const hkClass hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class;
extern const hkTypeInfo hknpGroupCollisionFilterTypeInfo;

const hkClass hknpGroupCollisionFilterClass(
    "hknpGroupCollisionFilter",
    &hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class,
    sizeof(hknpGroupCollisionFilter),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    2);

const hkClass &hknpGroupCollisionFilter::staticClass() {
    return hknpGroupCollisionFilterClass;
}

static void finishLoadedObjecthknpGroupCollisionFilter(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpGroupCollisionFilter(f);
}

static void cleanupLoadedObjecthknpGroupCollisionFilter(void *p) {
    static_cast<hknpGroupCollisionFilter *>(p)->~hknpGroupCollisionFilter();
}

static const void *getVtablehknpGroupCollisionFilter() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpGroupCollisionFilter)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpGroupCollisionFilter(f);
    return u.pointer;
}

const hkTypeInfo hknpGroupCollisionFilterTypeInfo(
    "hknpGroupCollisionFilter",
    "!hknpGroupCollisionFilter",
    finishLoadedObjecthknpGroupCollisionFilter,
    cleanupLoadedObjecthknpGroupCollisionFilter,
    getVtablehknpGroupCollisionFilter(),
    sizeof(hknpGroupCollisionFilter));

const hkInternalClassMember hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_typenameClass_Members[] = {
    { "nextFreeSystemGroup", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, 32, 0 },
    { "collisionLookupTable", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 32, hkClassMember::FLAGS_NONE, 36, 0 },
};

const hkClass hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class("hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516", &hknpCollisionFilterClass, sizeof(hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> >), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_typenameClass_Members), 2, 0, 0, 0, 0);
