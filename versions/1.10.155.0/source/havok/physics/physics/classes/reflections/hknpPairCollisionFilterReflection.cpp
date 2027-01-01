#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/filter/pair/hknppaircollisionfilter.h"

extern const hkClass hknpPairCollisionFilterClass;
extern const hkClass hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass;
extern const hkTypeInfo hknpPairCollisionFilterMapPairFilterKeyOverrideTypeTypeInfo;
extern const hkClass hknpCollisionFilterClass;
extern const hkTypeInfo hknpPairCollisionFilterTypeInfo;

static const hkInternalClassMember hknpPairCollisionFilter_MapPairFilterKeyOverrideTypeClass_Members[] = {
    {"elem", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpPairCollisionFilter::MapPairFilterKeyOverrideType, m_elem), 0},
    {"numElems", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpPairCollisionFilter::MapPairFilterKeyOverrideType, m_numElems), 0},
    {"hashMod", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpPairCollisionFilter::MapPairFilterKeyOverrideType, m_hashMod), 0},
};

const hkClass hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass(
    "hknpPairCollisionFilterMapPairFilterKeyOverrideType",
    0,
    sizeof(hknpPairCollisionFilter::MapPairFilterKeyOverrideType),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpPairCollisionFilter_MapPairFilterKeyOverrideTypeClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpPairCollisionFilter::MapPairFilterKeyOverrideType::staticClass() {
    return hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass;
}

static void cleanupLoadedObjecthknpPairCollisionFilterMapPairFilterKeyOverrideType(void *p) {
    static_cast<hknpPairCollisionFilter::MapPairFilterKeyOverrideType *>(p)->~MapPairFilterKeyOverrideType();
}

const hkTypeInfo hknpPairCollisionFilterMapPairFilterKeyOverrideTypeTypeInfo(
    "hknpPairCollisionFilterMapPairFilterKeyOverrideType",
    "!hknpPairCollisionFilter::MapPairFilterKeyOverrideType",
    0,
    cleanupLoadedObjecthknpPairCollisionFilterMapPairFilterKeyOverrideType,
    0,
    sizeof(hknpPairCollisionFilter::MapPairFilterKeyOverrideType));

static const hkInternalClassMember hknpPairCollisionFilterClass_Members[] = {
    {"disabledPairs", &hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpPairCollisionFilter, m_disabledPairs), 0},
    {"childFilter", &hknpCollisionFilterClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpPairCollisionFilter, m_childFilter), 0},
};

const hkClass hknpPairCollisionFilterClass(
    "hknpPairCollisionFilter",
    &hknpCollisionFilterClass,
    sizeof(hknpPairCollisionFilter),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpPairCollisionFilterClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpPairCollisionFilter::staticClass() {
    return hknpPairCollisionFilterClass;
}

static void finishLoadedObjecthknpPairCollisionFilter(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpPairCollisionFilter(f);
}

static void cleanupLoadedObjecthknpPairCollisionFilter(void *p) {
    static_cast<hknpPairCollisionFilter *>(p)->~hknpPairCollisionFilter();
}

static const void *getVtablehknpPairCollisionFilter() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpPairCollisionFilter)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpPairCollisionFilter(f);
    return u.pointer;
}

const hkTypeInfo hknpPairCollisionFilterTypeInfo(
    "hknpPairCollisionFilter",
    "!hknpPairCollisionFilter",
    finishLoadedObjecthknpPairCollisionFilter,
    cleanupLoadedObjecthknpPairCollisionFilter,
    getVtablehknpPairCollisionFilter(),
    sizeof(hknpPairCollisionFilter));
