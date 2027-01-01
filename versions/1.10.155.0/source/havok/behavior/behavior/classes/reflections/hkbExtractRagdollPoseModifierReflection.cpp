#include "havok/behavior/behavior/modifier/ragdoll/hkbextractragdollposemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbExtractRagdollPoseModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbExtractRagdollPoseModifierTypeInfo;

static const hkbRoleAttribute hkbExtractRagdollPoseModifier_poseMatchingBone0_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbExtractRagdollPoseModifier_poseMatchingBone0_hkUi = {true, true, hkUiAttribute::NONE, "", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbExtractRagdollPoseModifier_poseMatchingBone0_hkDescription = {"A bone to use for pose matching when computing the world-from-model."};
static const hkInternalCustomAttributes::Attribute hkbExtractRagdollPoseModifier_poseMatchingBone0_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbExtractRagdollPoseModifier_poseMatchingBone0_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbExtractRagdollPoseModifier_poseMatchingBone0_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbExtractRagdollPoseModifier_poseMatchingBone0_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbExtractRagdollPoseModifier_poseMatchingBone0_Attributes = {hkbExtractRagdollPoseModifier_poseMatchingBone0_AttributesList, 3};

static const hkbRoleAttribute hkbExtractRagdollPoseModifier_poseMatchingBone1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbExtractRagdollPoseModifier_poseMatchingBone1_hkUi = {true, true, hkUiAttribute::NONE, "", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbExtractRagdollPoseModifier_poseMatchingBone1_hkDescription = {"A bone to use for pose matching when computing the world-from-model."};
static const hkInternalCustomAttributes::Attribute hkbExtractRagdollPoseModifier_poseMatchingBone1_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbExtractRagdollPoseModifier_poseMatchingBone1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbExtractRagdollPoseModifier_poseMatchingBone1_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbExtractRagdollPoseModifier_poseMatchingBone1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbExtractRagdollPoseModifier_poseMatchingBone1_Attributes = {hkbExtractRagdollPoseModifier_poseMatchingBone1_AttributesList, 3};

static const hkbRoleAttribute hkbExtractRagdollPoseModifier_poseMatchingBone2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbExtractRagdollPoseModifier_poseMatchingBone2_hkUi = {true, true, hkUiAttribute::NONE, "", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbExtractRagdollPoseModifier_poseMatchingBone2_hkDescription = {"A bone to use for pose matching when computing the world-from-model."};
static const hkInternalCustomAttributes::Attribute hkbExtractRagdollPoseModifier_poseMatchingBone2_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbExtractRagdollPoseModifier_poseMatchingBone2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbExtractRagdollPoseModifier_poseMatchingBone2_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbExtractRagdollPoseModifier_poseMatchingBone2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbExtractRagdollPoseModifier_poseMatchingBone2_Attributes = {hkbExtractRagdollPoseModifier_poseMatchingBone2_AttributesList, 3};

static const hkDescriptionAttribute hkbExtractRagdollPoseModifier_enableComputeWorldFromModel_hkDescription = {"Whether to enable the computation of the world-from-model from the ragdoll pose."};
static const hkInternalCustomAttributes::Attribute hkbExtractRagdollPoseModifier_enableComputeWorldFromModel_AttributesList[] = {
    {"hk.Description", &hkbExtractRagdollPoseModifier_enableComputeWorldFromModel_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbExtractRagdollPoseModifier_enableComputeWorldFromModel_Attributes = {hkbExtractRagdollPoseModifier_enableComputeWorldFromModel_AttributesList, 1};

static const hkInternalClassMember hkbExtractRagdollPoseModifierClass_Members[] = {
    {"poseMatchingBone0", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtractRagdollPoseModifier, m_poseMatchingBone0), &hkbExtractRagdollPoseModifier_poseMatchingBone0_Attributes},
    {"poseMatchingBone1", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtractRagdollPoseModifier, m_poseMatchingBone1), &hkbExtractRagdollPoseModifier_poseMatchingBone1_Attributes},
    {"poseMatchingBone2", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtractRagdollPoseModifier, m_poseMatchingBone2), &hkbExtractRagdollPoseModifier_poseMatchingBone2_Attributes},
    {"enableComputeWorldFromModel", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbExtractRagdollPoseModifier, m_enableComputeWorldFromModel), &hkbExtractRagdollPoseModifier_enableComputeWorldFromModel_Attributes},
};

namespace {
struct hkbExtractRagdollPoseModifier_DefaultStruct {
    int s_defaultOffsets[4];
    short m_poseMatchingBone0;
    short m_poseMatchingBone1;
    short m_poseMatchingBone2;
};
const hkbExtractRagdollPoseModifier_DefaultStruct hkbExtractRagdollPoseModifier_Default = {
    {
        HK_OFFSET_OF(hkbExtractRagdollPoseModifier_DefaultStruct, m_poseMatchingBone0),
        HK_OFFSET_OF(hkbExtractRagdollPoseModifier_DefaultStruct, m_poseMatchingBone1),
        HK_OFFSET_OF(hkbExtractRagdollPoseModifier_DefaultStruct, m_poseMatchingBone2), -2
    },
    -1,
    -1,
    -1,
};
}  // namespace

const hkClass hkbExtractRagdollPoseModifierClass(
    "hkbExtractRagdollPoseModifier",
    &hkbModifierClass,
    sizeof(hkbExtractRagdollPoseModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbExtractRagdollPoseModifierClass_Members),
    4,
    &hkbExtractRagdollPoseModifier_Default,
    0,
    0,
    1);

const hkClass &hkbExtractRagdollPoseModifier::staticClass() {
    return hkbExtractRagdollPoseModifierClass;
}

static void finishLoadedObjecthkbExtractRagdollPoseModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbExtractRagdollPoseModifier(f);
}

static void cleanupLoadedObjecthkbExtractRagdollPoseModifier(void *p) {
    static_cast<hkbExtractRagdollPoseModifier *>(p)->~hkbExtractRagdollPoseModifier();
}

static const void *getVtablehkbExtractRagdollPoseModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbExtractRagdollPoseModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbExtractRagdollPoseModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbExtractRagdollPoseModifierTypeInfo(
    "hkbExtractRagdollPoseModifier",
    "!hkbExtractRagdollPoseModifier",
    finishLoadedObjecthkbExtractRagdollPoseModifier,
    cleanupLoadedObjecthkbExtractRagdollPoseModifier,
    getVtablehkbExtractRagdollPoseModifier(),
    sizeof(hkbExtractRagdollPoseModifier));
