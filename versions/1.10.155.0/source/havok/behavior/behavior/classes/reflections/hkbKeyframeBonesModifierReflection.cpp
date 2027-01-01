#include "havok/behavior/behavior/modifier/ragdoll/hkbkeyframebonesmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbKeyframeBonesModifierClass;
extern const hkClass hkbKeyframeBonesModifierKeyframeInfoClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkTypeInfo hkbKeyframeBonesModifierKeyframeInfoTypeInfo;
extern const hkClass hkbBoneIndexArrayClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbKeyframeBonesModifierTypeInfo;

static const hkDescriptionAttribute hkbKeyframeBonesModifierKeyframeInfo_keyframedPosition_hkDescription = {"The position of the keyframed bone."};
static const hkInternalCustomAttributes::Attribute hkbKeyframeBonesModifierKeyframeInfo_keyframedPosition_AttributesList[] = {
    {"hk.Description", &hkbKeyframeBonesModifierKeyframeInfo_keyframedPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyframeBonesModifierKeyframeInfo_keyframedPosition_Attributes = {hkbKeyframeBonesModifierKeyframeInfo_keyframedPosition_AttributesList, 1};

static const hkDescriptionAttribute hkbKeyframeBonesModifierKeyframeInfo_keyframedRotation_hkDescription = {"The orientation of the keyframed bone."};
static const hkInternalCustomAttributes::Attribute hkbKeyframeBonesModifierKeyframeInfo_keyframedRotation_AttributesList[] = {
    {"hk.Description", &hkbKeyframeBonesModifierKeyframeInfo_keyframedRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyframeBonesModifierKeyframeInfo_keyframedRotation_Attributes = {hkbKeyframeBonesModifierKeyframeInfo_keyframedRotation_AttributesList, 1};

static const hkbRoleAttribute hkbKeyframeBonesModifierKeyframeInfo_boneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbKeyframeBonesModifierKeyframeInfo_boneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Target Bone Index", "Target Bone", "", false, false, false};
static const hkDescriptionAttribute hkbKeyframeBonesModifierKeyframeInfo_boneIndex_hkDescription = {"The ragdoll bone to be keyframed."};
static const hkInternalCustomAttributes::Attribute hkbKeyframeBonesModifierKeyframeInfo_boneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbKeyframeBonesModifierKeyframeInfo_boneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbKeyframeBonesModifierKeyframeInfo_boneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbKeyframeBonesModifierKeyframeInfo_boneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyframeBonesModifierKeyframeInfo_boneIndex_Attributes = {hkbKeyframeBonesModifierKeyframeInfo_boneIndex_AttributesList, 3};

static const hkDescriptionAttribute hkbKeyframeBonesModifierKeyframeInfo_isValid_hkDescription = {"Whether or not m_keyframedPosition and m_keyframedRotation are valid."};
static const hkInternalCustomAttributes::Attribute hkbKeyframeBonesModifierKeyframeInfo_isValid_AttributesList[] = {
    {"hk.Description", &hkbKeyframeBonesModifierKeyframeInfo_isValid_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyframeBonesModifierKeyframeInfo_isValid_Attributes = {hkbKeyframeBonesModifierKeyframeInfo_isValid_AttributesList, 1};

static const hkInternalClassMember hkbKeyframeBonesModifier_KeyframeInfoClass_Members[] = {
    {"keyframedPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyframeBonesModifier::KeyframeInfo, m_keyframedPosition), &hkbKeyframeBonesModifierKeyframeInfo_keyframedPosition_Attributes},
    {"keyframedRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyframeBonesModifier::KeyframeInfo, m_keyframedRotation), &hkbKeyframeBonesModifierKeyframeInfo_keyframedRotation_Attributes},
    {"boneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyframeBonesModifier::KeyframeInfo, m_boneIndex), &hkbKeyframeBonesModifierKeyframeInfo_boneIndex_Attributes},
    {"isValid", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbKeyframeBonesModifier::KeyframeInfo, m_isValid), &hkbKeyframeBonesModifierKeyframeInfo_isValid_Attributes},
};

namespace {
struct hkbKeyframeBonesModifierKeyframeInfo_DefaultStruct {
    int s_defaultOffsets[4];
    float m_keyframedPosition[4];
    float m_keyframedRotation[4];
    short m_boneIndex;
};
const hkbKeyframeBonesModifierKeyframeInfo_DefaultStruct hkbKeyframeBonesModifierKeyframeInfo_Default = {
    {
        HK_OFFSET_OF(hkbKeyframeBonesModifierKeyframeInfo_DefaultStruct, m_keyframedPosition),
        HK_OFFSET_OF(hkbKeyframeBonesModifierKeyframeInfo_DefaultStruct, m_keyframedRotation),
        HK_OFFSET_OF(hkbKeyframeBonesModifierKeyframeInfo_DefaultStruct, m_boneIndex), -2
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    -1,
};
}  // namespace

const hkClass hkbKeyframeBonesModifierKeyframeInfoClass(
    "hkbKeyframeBonesModifierKeyframeInfo",
    0,
    sizeof(hkbKeyframeBonesModifier::KeyframeInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbKeyframeBonesModifier_KeyframeInfoClass_Members),
    4,
    &hkbKeyframeBonesModifierKeyframeInfo_Default,
    0,
    0,
    0);

const hkClass &hkbKeyframeBonesModifier::KeyframeInfo::staticClass() {
    return hkbKeyframeBonesModifierKeyframeInfoClass;
}

static void finishLoadedObjecthkbKeyframeBonesModifierKeyframeInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbKeyframeBonesModifier::KeyframeInfo(f);
}

static void cleanupLoadedObjecthkbKeyframeBonesModifierKeyframeInfo(void *p) {
    static_cast<hkbKeyframeBonesModifier::KeyframeInfo *>(p)->~KeyframeInfo();
}

const hkTypeInfo hkbKeyframeBonesModifierKeyframeInfoTypeInfo(
    "hkbKeyframeBonesModifierKeyframeInfo",
    "!hkbKeyframeBonesModifier::KeyframeInfo",
    finishLoadedObjecthkbKeyframeBonesModifierKeyframeInfo,
    cleanupLoadedObjecthkbKeyframeBonesModifierKeyframeInfo,
    0,
    sizeof(hkbKeyframeBonesModifier::KeyframeInfo));

static const hkDescriptionAttribute hkbKeyframeBonesModifier_keyframeInfo_hkDescription = {"The bones that will be keyframed to explicit targets, not the pose."};
static const hkInternalCustomAttributes::Attribute hkbKeyframeBonesModifier_keyframeInfo_AttributesList[] = {
    {"hk.Description", &hkbKeyframeBonesModifier_keyframeInfo_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyframeBonesModifier_keyframeInfo_Attributes = {hkbKeyframeBonesModifier_keyframeInfo_AttributesList, 1};

static const hkbRoleAttribute hkbKeyframeBonesModifier_keyframedBonesList_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, static_cast<hkbRoleAttribute::RoleFlags>(5)};
static const hkUiAttribute hkbKeyframeBonesModifier_keyframedBonesList_hkUi = {true, true, hkUiAttribute::NONE, "", "Keyframed Bones", "", false, false, false};
static const hkDescriptionAttribute hkbKeyframeBonesModifier_keyframedBonesList_hkDescription = {"The bones that will be keyframed to the pose."};
static const hkInternalCustomAttributes::Attribute hkbKeyframeBonesModifier_keyframedBonesList_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbKeyframeBonesModifier_keyframedBonesList_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbKeyframeBonesModifier_keyframedBonesList_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbKeyframeBonesModifier_keyframedBonesList_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbKeyframeBonesModifier_keyframedBonesList_Attributes = {hkbKeyframeBonesModifier_keyframedBonesList_AttributesList, 3};

static const hkInternalClassMember hkbKeyframeBonesModifierClass_Members[] = {
    {"keyframeInfo", &hkbKeyframeBonesModifierKeyframeInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbKeyframeBonesModifier, m_keyframeInfo), &hkbKeyframeBonesModifier_keyframeInfo_Attributes},
    {"keyframedBonesList", &hkbBoneIndexArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbKeyframeBonesModifier, m_keyframedBonesList), &hkbKeyframeBonesModifier_keyframedBonesList_Attributes},
};

const hkClass hkbKeyframeBonesModifierClass(
    "hkbKeyframeBonesModifier",
    &hkbModifierClass,
    sizeof(hkbKeyframeBonesModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbKeyframeBonesModifierClass_Members),
    2,
    0,
    0,
    0,
    3);

const hkClass &hkbKeyframeBonesModifier::staticClass() {
    return hkbKeyframeBonesModifierClass;
}

static void finishLoadedObjecthkbKeyframeBonesModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbKeyframeBonesModifier(f);
}

static void cleanupLoadedObjecthkbKeyframeBonesModifier(void *p) {
    static_cast<hkbKeyframeBonesModifier *>(p)->~hkbKeyframeBonesModifier();
}

static const void *getVtablehkbKeyframeBonesModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbKeyframeBonesModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbKeyframeBonesModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbKeyframeBonesModifierTypeInfo(
    "hkbKeyframeBonesModifier",
    "!hkbKeyframeBonesModifier",
    finishLoadedObjecthkbKeyframeBonesModifier,
    cleanupLoadedObjecthkbKeyframeBonesModifier,
    getVtablehkbKeyframeBonesModifier(),
    sizeof(hkbKeyframeBonesModifier));
