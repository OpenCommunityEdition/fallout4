#include "havok/behavior/utilities/modifier/computeworldfrommodel/hkbcomputeworldfrommodelmodifier.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbComputeWorldFromModelModifierClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbComputeWorldFromModelModifierTypeInfo;

static const hkInternalClassMember hkbComputeWorldFromModelModifierClass_Members[] = {
    {"poseMatchingRootBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeWorldFromModelModifier, m_poseMatchingRootBoneIndex), 0},
    {"poseMatchingOtherBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeWorldFromModelModifier, m_poseMatchingOtherBoneIndex), 0},
    {"poseMatchingAnotherBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeWorldFromModelModifier, m_poseMatchingAnotherBoneIndex), 0},
};

namespace {
struct hkbComputeWorldFromModelModifier_DefaultStruct {
    int s_defaultOffsets[3];
    short m_poseMatchingRootBoneIndex;
    short m_poseMatchingOtherBoneIndex;
    short m_poseMatchingAnotherBoneIndex;
};
const hkbComputeWorldFromModelModifier_DefaultStruct hkbComputeWorldFromModelModifier_Default = {
    {
        HK_OFFSET_OF(hkbComputeWorldFromModelModifier_DefaultStruct, m_poseMatchingRootBoneIndex),
        HK_OFFSET_OF(hkbComputeWorldFromModelModifier_DefaultStruct, m_poseMatchingOtherBoneIndex),
        HK_OFFSET_OF(hkbComputeWorldFromModelModifier_DefaultStruct, m_poseMatchingAnotherBoneIndex)
    },
    -1,
    -1,
    -1,
};
}  // namespace

const hkClass hkbComputeWorldFromModelModifierClass(
    "hkbComputeWorldFromModelModifier",
    &hkbModifierClass,
    sizeof(hkbComputeWorldFromModelModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbComputeWorldFromModelModifierClass_Members),
    3,
    &hkbComputeWorldFromModelModifier_Default,
    0,
    0,
    0);

const hkClass &hkbComputeWorldFromModelModifier::staticClass() {
    return hkbComputeWorldFromModelModifierClass;
}

static void finishLoadedObjecthkbComputeWorldFromModelModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbComputeWorldFromModelModifier(f);
}

static void cleanupLoadedObjecthkbComputeWorldFromModelModifier(void *p) {
    static_cast<hkbComputeWorldFromModelModifier *>(p)->~hkbComputeWorldFromModelModifier();
}

static const void *getVtablehkbComputeWorldFromModelModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbComputeWorldFromModelModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbComputeWorldFromModelModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbComputeWorldFromModelModifierTypeInfo(
    "hkbComputeWorldFromModelModifier",
    "!hkbComputeWorldFromModelModifier",
    finishLoadedObjecthkbComputeWorldFromModelModifier,
    cleanupLoadedObjecthkbComputeWorldFromModelModifier,
    getVtablehkbComputeWorldFromModelModifier(),
    sizeof(hkbComputeWorldFromModelModifier));
