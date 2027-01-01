#include "havok/behavior/utilities/modifier/alignbone/hkbalignbonemodifier.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbAlignBoneModifierClass;
extern const hkClassEnum *hkbAlignBoneModifierAlignModeABAMEnum;
extern const hkClassEnum *hkbAlignBoneModifierAlignTargetModeEnum;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbAlignBoneModifierTypeInfo;

static const hkInternalClassEnumItem hkbAlignBoneModifierAlignModeABAMEnumItems[] = {
    {0, "ALIGN_MODE_CHARACTER_WORLD_FROM_MODEL"},
    {1, "ALIGN_MODE_ANIMATION_SKELETON_BONE"},
};

static const hkInternalClassEnumItem hkbAlignBoneModifierAlignTargetModeEnumItems[] = {
    {0, "ALIGN_TARGET_MODE_CHARACTER_WORLD_FROM_MODEL"},
    {1, "ALIGN_TARGET_MODE_RAGDOLL_SKELETON_BONE"},
    {2, "ALIGN_TARGET_MODE_ANIMATION_SKELETON_BONE"},
    {3, "ALIGN_TARGET_MODE_USER_SPECIFIED_FRAME_OF_REFERENCE"},
};

static const hkInternalClassEnum hkbAlignBoneModifierEnums[] = {
    {"AlignModeABAM", hkbAlignBoneModifierAlignModeABAMEnumItems, 2, 0, 0},
    {"AlignTargetMode", hkbAlignBoneModifierAlignTargetModeEnumItems, 4, 0, 0},
};

const hkClassEnum *hkbAlignBoneModifierAlignModeABAMEnum = reinterpret_cast<const hkClassEnum *>(&hkbAlignBoneModifierEnums[0]);
const hkClassEnum *hkbAlignBoneModifierAlignTargetModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbAlignBoneModifierEnums[1]);

static const hkbRoleAttribute hkbAlignBoneModifier_duration_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbAlignBoneModifier_duration_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbAlignBoneModifier_duration_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbAlignBoneModifier_duration_Attributes = {hkbAlignBoneModifier_duration_AttributesList, 1};

const hkInternalClassMember hkbAlignBoneModifier::Members[] = {
    {"alignMode", 0, hkbAlignBoneModifierAlignModeABAMEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbAlignBoneModifier, m_alignMode), 0},
    {"alignTargetMode", 0, hkbAlignBoneModifierAlignTargetModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbAlignBoneModifier, m_alignTargetMode), 0},
    {"alignSingleAxis", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAlignBoneModifier, m_alignSingleAxis), 0},
    {"alignAxis", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAlignBoneModifier, m_alignAxis), 0},
    {"alignTargetAxis", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAlignBoneModifier, m_alignTargetAxis), 0},
    {"frameOfReference", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAlignBoneModifier, m_frameOfReference), 0},
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAlignBoneModifier, m_duration), &hkbAlignBoneModifier_duration_Attributes},
    {"alignModeIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAlignBoneModifier, m_alignModeIndex), 0},
    {"alignTargetModeIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAlignBoneModifier, m_alignTargetModeIndex), 0},
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbAlignBoneModifier, m_time), 0},
    {"timeSinceLastModify", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbAlignBoneModifier, m_timeSinceLastModify), 0},
};

const hkClass hkbAlignBoneModifierClass(
    "hkbAlignBoneModifier",
    &hkbModifierClass,
    sizeof(hkbAlignBoneModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbAlignBoneModifierEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbAlignBoneModifier::Members),
    11,
    0,
    0,
    0,
    0);

const hkClass &hkbAlignBoneModifier::staticClass() {
    return hkbAlignBoneModifierClass;
}

static void finishLoadedObjecthkbAlignBoneModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAlignBoneModifier(f);
}

static void cleanupLoadedObjecthkbAlignBoneModifier(void *p) {
    static_cast<hkbAlignBoneModifier *>(p)->~hkbAlignBoneModifier();
}

static const void *getVtablehkbAlignBoneModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbAlignBoneModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbAlignBoneModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbAlignBoneModifierTypeInfo(
    "hkbAlignBoneModifier",
    "!hkbAlignBoneModifier",
    finishLoadedObjecthkbAlignBoneModifier,
    cleanupLoadedObjecthkbAlignBoneModifier,
    getVtablehkbAlignBoneModifier(),
    sizeof(hkbAlignBoneModifier));
