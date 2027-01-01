#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/modifier/bsalignbone/bsalignbonemodifier.h"

extern const hkClass BSAlignBoneModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *BSAlignBoneModifierCONTEXTEnum;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSAlignBoneModifierTypeInfo;

static const hkInternalClassEnumItem BSAlignBoneModifierCONTEXTEnumItems[] = {
    {0, "None"},
    {1, "WeaponGrip"},
};

static const hkInternalClassEnum BSAlignBoneModifierEnums[] = {
    {"CONTEXT", BSAlignBoneModifierCONTEXTEnumItems, 2, 0, 0},
};

const hkClassEnum *BSAlignBoneModifierCONTEXTEnum = reinterpret_cast<const hkClassEnum *>(&BSAlignBoneModifierEnums[0]);

static const hkDescriptionAttribute BSAlignBoneModifier_context_hkDescription = {"The context."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_context_AttributesList[] = {
    {"hk.Description", &BSAlignBoneModifier_context_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_context_Attributes = {BSAlignBoneModifier_context_AttributesList, 1};

static const hkbRoleAttribute BSAlignBoneModifier_boneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAlignBoneModifier_boneIndex_hkDescription = {"The bone index."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_boneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAlignBoneModifier_boneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAlignBoneModifier_boneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_boneIndex_Attributes = {BSAlignBoneModifier_boneIndex_AttributesList, 2};

static const hkDescriptionAttribute BSAlignBoneModifier_targetName_hkDescription = {"The name of the target bone."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_targetName_AttributesList[] = {
    {"hk.Description", &BSAlignBoneModifier_targetName_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_targetName_Attributes = {BSAlignBoneModifier_targetName_AttributesList, 1};

static const hkDescriptionAttribute BSAlignBoneModifier_rotation_hkDescription = {"Whether or not to align the rotation."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_rotation_AttributesList[] = {
    {"hk.Description", &BSAlignBoneModifier_rotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_rotation_Attributes = {BSAlignBoneModifier_rotation_AttributesList, 1};

static const hkDescriptionAttribute BSAlignBoneModifier_translation_hkDescription = {"Whether or not to align the translation."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_translation_AttributesList[] = {
    {"hk.Description", &BSAlignBoneModifier_translation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_translation_Attributes = {BSAlignBoneModifier_translation_AttributesList, 1};

static const hkDescriptionAttribute BSAlignBoneModifier_mirrored_hkDescription = {"Whether or not mirroring must be accounted for."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_mirrored_AttributesList[] = {
    {"hk.Description", &BSAlignBoneModifier_mirrored_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_mirrored_Attributes = {BSAlignBoneModifier_mirrored_AttributesList, 1};

static const hkbRoleAttribute BSAlignBoneModifier_weaponBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAlignBoneModifier_weaponBoneIndex_hkDescription = {"For weapon contexts, the index of the weapon bone."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_weaponBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAlignBoneModifier_weaponBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAlignBoneModifier_weaponBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_weaponBoneIndex_Attributes = {BSAlignBoneModifier_weaponBoneIndex_AttributesList, 2};

static const hkbRoleAttribute BSAlignBoneModifier_weaponMirroredBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAlignBoneModifier_weaponMirroredBoneIndex_hkDescription = {"For weapon contexts, the index of the mirrored weapon bone."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_weaponMirroredBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAlignBoneModifier_weaponMirroredBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAlignBoneModifier_weaponMirroredBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_weaponMirroredBoneIndex_Attributes = {BSAlignBoneModifier_weaponMirroredBoneIndex_AttributesList, 2};

static const hkDescriptionAttribute BSAlignBoneModifier_debugVisuals_hkDescription = {"Whether or not to draw debug visuals."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_debugVisuals_AttributesList[] = {
    {"hk.Description", &BSAlignBoneModifier_debugVisuals_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_debugVisuals_Attributes = {BSAlignBoneModifier_debugVisuals_AttributesList, 1};

static const hkDescriptionAttribute BSAlignBoneModifier_debugMode_hkDescription = {"Whether or not to use the debug target location and rotation."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_debugMode_AttributesList[] = {
    {"hk.Description", &BSAlignBoneModifier_debugMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_debugMode_Attributes = {BSAlignBoneModifier_debugMode_AttributesList, 1};

static const hkDescriptionAttribute BSAlignBoneModifier_debugTargetLocation_hkDescription = {"The target location to use in debug mode."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_debugTargetLocation_AttributesList[] = {
    {"hk.Description", &BSAlignBoneModifier_debugTargetLocation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_debugTargetLocation_Attributes = {BSAlignBoneModifier_debugTargetLocation_AttributesList, 1};

static const hkDescriptionAttribute BSAlignBoneModifier_debugTargetRotation_hkDescription = {"The target rotation to use in debug mode."};
static const hkInternalCustomAttributes::Attribute BSAlignBoneModifier_debugTargetRotation_AttributesList[] = {
    {"hk.Description", &BSAlignBoneModifier_debugTargetRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAlignBoneModifier_debugTargetRotation_Attributes = {BSAlignBoneModifier_debugTargetRotation_AttributesList, 1};

const hkInternalClassMember BSAlignBoneModifier::Members[] = {
    {"context", 0, BSAlignBoneModifierCONTEXTEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_context), &BSAlignBoneModifier_context_Attributes},
    {"boneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_boneIndex), &BSAlignBoneModifier_boneIndex_Attributes},
    {"targetName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_targetName), &BSAlignBoneModifier_targetName_Attributes},
    {"rotation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_rotation), &BSAlignBoneModifier_rotation_Attributes},
    {"translation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_translation), &BSAlignBoneModifier_translation_Attributes},
    {"mirrored", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_mirrored), &BSAlignBoneModifier_mirrored_Attributes},
    {"weaponBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_weaponBoneIndex), &BSAlignBoneModifier_weaponBoneIndex_Attributes},
    {"weaponMirroredBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_weaponMirroredBoneIndex), &BSAlignBoneModifier_weaponMirroredBoneIndex_Attributes},
    {"debugVisuals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_debugVisuals), &BSAlignBoneModifier_debugVisuals_Attributes},
    {"debugMode", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_debugMode), &BSAlignBoneModifier_debugMode_Attributes},
    {"debugTargetLocation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_debugTargetLocation), &BSAlignBoneModifier_debugTargetLocation_Attributes},
    {"debugTargetRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAlignBoneModifier, m_debugTargetRotation), &BSAlignBoneModifier_debugTargetRotation_Attributes},
    {"hasTarget", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSAlignBoneModifier, m_hasTarget), 0},
    {"targetMS", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSAlignBoneModifier, m_targetMS), 0},
};

namespace {
struct BSAlignBoneModifier_DefaultStruct {
    int s_defaultOffsets[14];
    short m_boneIndex;
    signed char m_rotation;
    signed char m_translation;
    short m_weaponBoneIndex;
    short m_weaponMirroredBoneIndex;
    float m_debugTargetLocation[4];
    float m_debugTargetRotation[4];
};
const BSAlignBoneModifier_DefaultStruct BSAlignBoneModifier_Default = {
    {
        -1, HK_OFFSET_OF(BSAlignBoneModifier_DefaultStruct, m_boneIndex), -1, HK_OFFSET_OF(BSAlignBoneModifier_DefaultStruct,
        m_rotation), HK_OFFSET_OF(BSAlignBoneModifier_DefaultStruct, m_translation), -2,
        HK_OFFSET_OF(BSAlignBoneModifier_DefaultStruct, m_weaponBoneIndex), HK_OFFSET_OF(BSAlignBoneModifier_DefaultStruct,
        m_weaponMirroredBoneIndex), -2, -2, HK_OFFSET_OF(BSAlignBoneModifier_DefaultStruct, m_debugTargetLocation),
        HK_OFFSET_OF(BSAlignBoneModifier_DefaultStruct, m_debugTargetRotation), -1, -1
    },
    -1,
    1,
    1,
    -1,
    -1,
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass BSAlignBoneModifierClass(
    "BSAlignBoneModifier",
    &hkbModifierClass,
    sizeof(BSAlignBoneModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(BSAlignBoneModifierEnums),
    1,
    reinterpret_cast<const hkClassMember *>(BSAlignBoneModifier::Members),
    14,
    &BSAlignBoneModifier_Default,
    0,
    0,
    1);

const hkClass &BSAlignBoneModifier::staticClass() {
    return BSAlignBoneModifierClass;
}

static void finishLoadedObjectBSAlignBoneModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSAlignBoneModifier(f);
}

static void cleanupLoadedObjectBSAlignBoneModifier(void *p) {
    static_cast<BSAlignBoneModifier *>(p)->~BSAlignBoneModifier();
}

static const void *getVtableBSAlignBoneModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSAlignBoneModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSAlignBoneModifier(f);
    return u.pointer;
}

const hkTypeInfo BSAlignBoneModifierTypeInfo(
    "BSAlignBoneModifier",
    "!BSAlignBoneModifier",
    finishLoadedObjectBSAlignBoneModifier,
    cleanupLoadedObjectBSAlignBoneModifier,
    getVtableBSAlignBoneModifier(),
    sizeof(BSAlignBoneModifier));
