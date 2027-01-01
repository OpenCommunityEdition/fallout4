#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"

extern const hkClass hkaSkeletonMapperClass;
extern const hkClass hkaSkeletonMapperDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkaSkeletonMapperTypeInfo;

static const hkInternalClassEnumItem hkaSkeletonMapperConstraintSourceEnumItems[] = {
    {0, "NO_CONSTRAINTS"},
    {1, "REFERENCE_POSE"},
    {2, "CURRENT_POSE"},
};

static const hkInternalClassEnum hkaSkeletonMapperEnums[] = {
    {"ConstraintSource", hkaSkeletonMapperConstraintSourceEnumItems, 3, 0, 0},
};

const hkClassEnum *hkaSkeletonMapperConstraintSourceEnum = reinterpret_cast<const hkClassEnum *>(&hkaSkeletonMapperEnums[0]);

static const hkInternalClassMember hkaSkeletonMapperClass_Members[] = {
    {"mapping", &hkaSkeletonMapperDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaSkeletonMapper, m_mapping), 0},
};

const hkClass hkaSkeletonMapperClass(
    "hkaSkeletonMapper",
    &hkReferencedObjectClass,
    sizeof(hkaSkeletonMapper),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkaSkeletonMapperEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkaSkeletonMapperClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkaSkeletonMapper::staticClass() {
    return hkaSkeletonMapperClass;
}

static void finishLoadedObjecthkaSkeletonMapper(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaSkeletonMapper(f);
}

static void cleanupLoadedObjecthkaSkeletonMapper(void *p) {
    static_cast<hkaSkeletonMapper *>(p)->~hkaSkeletonMapper();
}

static const void *getVtablehkaSkeletonMapper() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaSkeletonMapper)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaSkeletonMapper(f);
    return u.pointer;
}

const hkTypeInfo hkaSkeletonMapperTypeInfo(
    "hkaSkeletonMapper",
    "!hkaSkeletonMapper",
    finishLoadedObjecthkaSkeletonMapper,
    cleanupLoadedObjecthkaSkeletonMapper,
    getVtablehkaSkeletonMapper(),
    sizeof(hkaSkeletonMapper));
