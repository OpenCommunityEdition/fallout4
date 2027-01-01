#include "havok/behavior/behavior/modifier/twist/hkbtwistmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbTwistModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClassEnum *hkbTwistModifierSetAngleMethodEnum;
extern const hkClassEnum *hkbTwistModifierRotationAxisCoordinatesEnum;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbTwistModifierTypeInfo;

static const hkInternalClassEnumItem hkbTwistModifierSetAngleMethodEnumItems[] = {
    {0, "LINEAR"},
    {1, "RAMPED"},
};

static const hkInternalClassEnumItem hkbTwistModifierRotationAxisCoordinatesEnumItems[] = {
    {0, "ROTATION_AXIS_IN_MODEL_COORDINATES"},
    {1, "ROTATION_AXIS_IN_PARENT_COORDINATES"},
    {2, "ROTATION_AXIS_IN_LOCAL_COORDINATES"},
};

static const hkInternalClassEnum hkbTwistModifierEnums[] = {
    {"SetAngleMethod", hkbTwistModifierSetAngleMethodEnumItems, 2, 0, 0},
    {"RotationAxisCoordinates", hkbTwistModifierRotationAxisCoordinatesEnumItems, 3, 0, 0},
};

const hkClassEnum *hkbTwistModifierSetAngleMethodEnum = reinterpret_cast<const hkClassEnum *>(&hkbTwistModifierEnums[0]);
const hkClassEnum *hkbTwistModifierRotationAxisCoordinatesEnum = reinterpret_cast<const hkClassEnum *>(&hkbTwistModifierEnums[1]);

static const hkbRoleAttribute hkbTwistModifier_axisOfRotation_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbTwistModifier_axisOfRotation_hkDescription = {"Defines the axis of rotation along the chain"};
static const hkInternalCustomAttributes::Attribute hkbTwistModifier_axisOfRotation_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbTwistModifier_axisOfRotation_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbTwistModifier_axisOfRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTwistModifier_axisOfRotation_Attributes = {hkbTwistModifier_axisOfRotation_AttributesList, 2};

static const hkRangeRealAttribute hkbTwistModifier_twistAngle_hkRangeReal(-360.0f, 360.0f, -360.0f, 360.0f);
static const hkDescriptionAttribute hkbTwistModifier_twistAngle_hkDescription = {"The total twist angle in degrees distributed along the chain"};
static const hkInternalCustomAttributes::Attribute hkbTwistModifier_twistAngle_AttributesList[] = {
    {"hk.RangeReal", &hkbTwistModifier_twistAngle_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbTwistModifier_twistAngle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTwistModifier_twistAngle_Attributes = {hkbTwistModifier_twistAngle_AttributesList, 2};

static const hkbRoleAttribute hkbTwistModifier_startBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbTwistModifier_startBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Twist Bones", "", false, false, false};
static const hkDescriptionAttribute hkbTwistModifier_startBoneIndex_hkDescription = {"The first bone in the chain.  This bone must be closer to the root than endBoneIndex."};
static const hkInternalCustomAttributes::Attribute hkbTwistModifier_startBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbTwistModifier_startBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbTwistModifier_startBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbTwistModifier_startBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTwistModifier_startBoneIndex_Attributes = {hkbTwistModifier_startBoneIndex_AttributesList, 3};

static const hkbRoleAttribute hkbTwistModifier_endBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbTwistModifier_endBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Twist Bones", "", false, false, false};
static const hkDescriptionAttribute hkbTwistModifier_endBoneIndex_hkDescription = {"The last bone in the chain.  This bone must be farther from the root than startBoneIndex."};
static const hkInternalCustomAttributes::Attribute hkbTwistModifier_endBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbTwistModifier_endBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbTwistModifier_endBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbTwistModifier_endBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTwistModifier_endBoneIndex_Attributes = {hkbTwistModifier_endBoneIndex_AttributesList, 3};

static const hkDescriptionAttribute hkbTwistModifier_setAngleMethod_hkDescription = {"How the rotations are distributed along the bone chain. Ramped distributes the angles exponentially whereas linear distributes the angles equally"};
static const hkInternalCustomAttributes::Attribute hkbTwistModifier_setAngleMethod_AttributesList[] = {
    {"hk.Description", &hkbTwistModifier_setAngleMethod_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTwistModifier_setAngleMethod_Attributes = {hkbTwistModifier_setAngleMethod_AttributesList, 1};

static const hkDescriptionAttribute hkbTwistModifier_rotationAxisCoordinates_hkDescription = {"Whether the m_axisOfRotation is in model space, parent bone, or local space."};
static const hkInternalCustomAttributes::Attribute hkbTwistModifier_rotationAxisCoordinates_AttributesList[] = {
    {"hk.Description", &hkbTwistModifier_rotationAxisCoordinates_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTwistModifier_rotationAxisCoordinates_Attributes = {hkbTwistModifier_rotationAxisCoordinates_AttributesList, 1};

static const hkDescriptionAttribute hkbTwistModifier_isAdditive_hkDescription = {"If true the twist angle per bone adds to the existing rotation, otherwise it replaces it"};
static const hkInternalCustomAttributes::Attribute hkbTwistModifier_isAdditive_AttributesList[] = {
    {"hk.Description", &hkbTwistModifier_isAdditive_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTwistModifier_isAdditive_Attributes = {hkbTwistModifier_isAdditive_AttributesList, 1};

const hkInternalClassMember hkbTwistModifier::Members[] = {
    {"axisOfRotation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTwistModifier, m_axisOfRotation), &hkbTwistModifier_axisOfRotation_Attributes},
    {"twistAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTwistModifier, m_twistAngle), &hkbTwistModifier_twistAngle_Attributes},
    {"startBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTwistModifier, m_startBoneIndex), &hkbTwistModifier_startBoneIndex_Attributes},
    {"endBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTwistModifier, m_endBoneIndex), &hkbTwistModifier_endBoneIndex_Attributes},
    {"setAngleMethod", 0, hkbTwistModifierSetAngleMethodEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbTwistModifier, m_setAngleMethod), &hkbTwistModifier_setAngleMethod_Attributes},
    {"rotationAxisCoordinates", 0, hkbTwistModifierRotationAxisCoordinatesEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbTwistModifier, m_rotationAxisCoordinates), &hkbTwistModifier_rotationAxisCoordinates_Attributes},
    {"isAdditive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTwistModifier, m_isAdditive), &hkbTwistModifier_isAdditive_Attributes},
    {"boneChainIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbTwistModifier, m_boneChainIndices), 0},
    {"parentBoneIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbTwistModifier, m_parentBoneIndices), 0},
};

namespace {
struct hkbTwistModifier_DefaultStruct {
    int s_defaultOffsets[9];
    float m_axisOfRotation[4];
    short m_startBoneIndex;
    short m_endBoneIndex;
    signed char m_rotationAxisCoordinates;
    signed char m_isAdditive;
};
const hkbTwistModifier_DefaultStruct hkbTwistModifier_Default = {
    {
        HK_OFFSET_OF(hkbTwistModifier_DefaultStruct, m_axisOfRotation), -2, HK_OFFSET_OF(hkbTwistModifier_DefaultStruct,
        m_startBoneIndex), HK_OFFSET_OF(hkbTwistModifier_DefaultStruct, m_endBoneIndex), -2,
        HK_OFFSET_OF(hkbTwistModifier_DefaultStruct, m_rotationAxisCoordinates), HK_OFFSET_OF(hkbTwistModifier_DefaultStruct,
        m_isAdditive), -1, -1
    },
    {1.0f, 0.0f, 0.0f, 0.0f},
    -1,
    -1,
    0,
    1,
};
}  // namespace

const hkClass hkbTwistModifierClass(
    "hkbTwistModifier",
    &hkbModifierClass,
    sizeof(hkbTwistModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbTwistModifierEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbTwistModifier::Members),
    9,
    &hkbTwistModifier_Default,
    0,
    0,
    1);

const hkClass &hkbTwistModifier::staticClass() {
    return hkbTwistModifierClass;
}

static void finishLoadedObjecthkbTwistModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbTwistModifier(f);
}

static void cleanupLoadedObjecthkbTwistModifier(void *p) {
    static_cast<hkbTwistModifier *>(p)->~hkbTwistModifier();
}

static const void *getVtablehkbTwistModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbTwistModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbTwistModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbTwistModifierTypeInfo(
    "hkbTwistModifier",
    "!hkbTwistModifier",
    finishLoadedObjecthkbTwistModifier,
    cleanupLoadedObjecthkbTwistModifier,
    getVtablehkbTwistModifier(),
    sizeof(hkbTwistModifier));
