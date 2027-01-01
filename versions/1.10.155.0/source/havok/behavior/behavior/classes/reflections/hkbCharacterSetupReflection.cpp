#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"

extern const hkClass hkbCharacterSetupClass;
extern const hkClass hkaSkeletonMapperClass;
extern const hkClass hkaSkeletonClass;
extern const hkClass hkbCharacterDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbCharacterSetupTypeInfo;

const hkInternalClassMember hkbCharacterSetup::Members[] = {
    {"retargetingSkeletonMappers", &hkaSkeletonMapperClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbCharacterSetup, m_retargetingSkeletonMappers), 0},
    {"animationSkeleton", &hkaSkeletonClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterSetup, m_animationSkeleton), 0},
    {"ragdollToAnimationSkeletonMapper", &hkaSkeletonMapperClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterSetup, m_ragdollToAnimationSkeletonMapper), 0},
    {"animationToRagdollSkeletonMapper", &hkaSkeletonMapperClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterSetup, m_animationToRagdollSkeletonMapper), 0},
    {"animationBindingSet", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacterSetup, m_animationBindingSet), 0},
    {"data", &hkbCharacterDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterSetup, m_data), 0},
    {"unscaledAnimationSkeleton", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacterSetup, m_unscaledAnimationSkeleton), 0},
    {"mirroredSkeleton", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacterSetup, m_mirroredSkeleton), 0},
    {"characterPropertyIdMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacterSetup, m_characterPropertyIdMap), 0},
    {"criticalSection", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacterSetup, m_criticalSection), 0},
};

const hkClass hkbCharacterSetupClass(
    "hkbCharacterSetup",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterSetup),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterSetup::Members),
    10,
    0,
    0,
    0,
    2);

const hkClass &hkbCharacterSetup::staticClass() {
    return hkbCharacterSetupClass;
}

static void finishLoadedObjecthkbCharacterSetup(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterSetup(f);
}

static void cleanupLoadedObjecthkbCharacterSetup(void *p) {
    static_cast<hkbCharacterSetup *>(p)->~hkbCharacterSetup();
}

static const void *getVtablehkbCharacterSetup() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterSetup)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterSetup(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterSetupTypeInfo(
    "hkbCharacterSetup",
    "!hkbCharacterSetup",
    finishLoadedObjecthkbCharacterSetup,
    cleanupLoadedObjecthkbCharacterSetup,
    getVtablehkbCharacterSetup(),
    sizeof(hkbCharacterSetup));
