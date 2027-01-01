#include "havok/behavior/behavior/modifier/footik/hkbfootikmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbFootIkModifierClass;
extern const hkClass hkbFootIkModifierLegClass;
extern const hkClass hkbFootIkModifierInternalLegDataClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkTypeInfo hkbFootIkModifierLegTypeInfo;
extern const hkTypeInfo hkbFootIkModifierInternalLegDataTypeInfo;
extern const hkClass hkbFootIkGainsClass;
extern const hkClassEnum *hkbFootIkModifierAlignModeEnum;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbFootIkModifierTypeInfo;

static const hkbRoleAttribute hkbFootIkModifierLeg_originalAnkleTransformMS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_originalAnkleTransformMS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierLeg_originalAnkleTransformMS_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_originalAnkleTransformMS_Attributes = {hkbFootIkModifierLeg_originalAnkleTransformMS_AttributesList, 1};

static const hkbRoleAttribute hkbFootIkModifierLeg_kneeAxisLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbFootIkModifierLeg_kneeAxisLS_hkDescription = {"The axis of rotation of the knee, in local space of the knee."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_kneeAxisLS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierLeg_kneeAxisLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_kneeAxisLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_kneeAxisLS_Attributes = {hkbFootIkModifierLeg_kneeAxisLS_AttributesList, 2};

static const hkDescriptionAttribute hkbFootIkModifierLeg_footEndLS_hkDescription = {"The end of the foot, in the local space of the ankle/foot. If this is zero the length of the foot won't be considered, so only one raycast will be used."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_footEndLS_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifierLeg_footEndLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_footEndLS_Attributes = {hkbFootIkModifierLeg_footEndLS_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifierLeg_ungroundedEvent_hkDescription = {"This event is sent if any of the foot raycasts do not find a hit."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_ungroundedEvent_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifierLeg_ungroundedEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_ungroundedEvent_Attributes = {hkbFootIkModifierLeg_ungroundedEvent_AttributesList, 1};

static const hkRangeRealAttribute hkbFootIkModifierLeg_footPlantedAnkleHeightMS_hkRangeReal(-10.0f, 10.0f, -1.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkModifierLeg_footPlantedAnkleHeightMS_hkDescription = {"The height of the ankle below which the foot is considered planted. Used to calculate gains."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_footPlantedAnkleHeightMS_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifierLeg_footPlantedAnkleHeightMS_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_footPlantedAnkleHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_footPlantedAnkleHeightMS_Attributes = {hkbFootIkModifierLeg_footPlantedAnkleHeightMS_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkModifierLeg_footRaisedAnkleHeightMS_hkRangeReal(-10.0f, 10.0f, -1.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkModifierLeg_footRaisedAnkleHeightMS_hkDescription = {"The height of the ankle above which the foot is considered fully raised. Used to calculate gains."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_footRaisedAnkleHeightMS_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifierLeg_footRaisedAnkleHeightMS_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_footRaisedAnkleHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_footRaisedAnkleHeightMS_Attributes = {hkbFootIkModifierLeg_footRaisedAnkleHeightMS_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkModifierLeg_maxAnkleHeightMS_hkRangeReal(-10.0f, 10.0f, -1.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkModifierLeg_maxAnkleHeightMS_hkDescription = {"The maximum height the ankle can reach, in model space, as a result of foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_maxAnkleHeightMS_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifierLeg_maxAnkleHeightMS_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_maxAnkleHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_maxAnkleHeightMS_Attributes = {hkbFootIkModifierLeg_maxAnkleHeightMS_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkModifierLeg_minAnkleHeightMS_hkRangeReal(-10.0f, 10.0f, -1.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkModifierLeg_minAnkleHeightMS_hkDescription = {"The minimum height the ankle can reach, in model space, as a result of foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_minAnkleHeightMS_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifierLeg_minAnkleHeightMS_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_minAnkleHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_minAnkleHeightMS_Attributes = {hkbFootIkModifierLeg_minAnkleHeightMS_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkModifierLeg_maxKneeAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbFootIkModifierLeg_maxKneeAngleDegrees_hkDescription = {"The maximum knee angle that is allowed as a result of foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_maxKneeAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifierLeg_maxKneeAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_maxKneeAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_maxKneeAngleDegrees_Attributes = {hkbFootIkModifierLeg_maxKneeAngleDegrees_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkModifierLeg_minKneeAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbFootIkModifierLeg_minKneeAngleDegrees_hkDescription = {"The minimum knee angle that is allowed as a result of foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_minKneeAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifierLeg_minKneeAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_minKneeAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_minKneeAngleDegrees_Attributes = {hkbFootIkModifierLeg_minKneeAngleDegrees_AttributesList, 2};

static const hkbRoleAttribute hkbFootIkModifierLeg_verticalError_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbFootIkModifierLeg_verticalError_hkDescription = {"The distance between the input foot height and the ground."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_verticalError_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierLeg_verticalError_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_verticalError_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_verticalError_Attributes = {hkbFootIkModifierLeg_verticalError_AttributesList, 2};

static const hkbRoleAttribute hkbFootIkModifierLeg_hipIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbFootIkModifierLeg_hipIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Foot Ik Bones", "", false, false, false};
static const hkDescriptionAttribute hkbFootIkModifierLeg_hipIndex_hkDescription = {"The hip bone."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_hipIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierLeg_hipIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbFootIkModifierLeg_hipIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_hipIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_hipIndex_Attributes = {hkbFootIkModifierLeg_hipIndex_AttributesList, 3};

static const hkbRoleAttribute hkbFootIkModifierLeg_kneeIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbFootIkModifierLeg_kneeIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Foot Ik Bones", "", false, false, false};
static const hkDescriptionAttribute hkbFootIkModifierLeg_kneeIndex_hkDescription = {"The knee bone."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_kneeIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierLeg_kneeIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbFootIkModifierLeg_kneeIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_kneeIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_kneeIndex_Attributes = {hkbFootIkModifierLeg_kneeIndex_AttributesList, 3};

static const hkbRoleAttribute hkbFootIkModifierLeg_ankleIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbFootIkModifierLeg_ankleIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Foot Ik Bones", "", false, false, false};
static const hkDescriptionAttribute hkbFootIkModifierLeg_ankleIndex_hkDescription = {"The ankle bone."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_ankleIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierLeg_ankleIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbFootIkModifierLeg_ankleIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_ankleIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_ankleIndex_Attributes = {hkbFootIkModifierLeg_ankleIndex_AttributesList, 3};

static const hkbRoleAttribute hkbFootIkModifierLeg_hitSomething_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbFootIkModifierLeg_hitSomething_hkDescription = {"Whether or not the ground was hit by the raycast."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_hitSomething_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierLeg_hitSomething_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_hitSomething_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_hitSomething_Attributes = {hkbFootIkModifierLeg_hitSomething_AttributesList, 2};

static const hkbRoleAttribute hkbFootIkModifierLeg_isPlantedMS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbFootIkModifierLeg_isPlantedMS_hkDescription = {"Whether or not the foot is planted in model space in the incoming animation. If the height of the ankle goes below m_footPlantedAnkleHeightMS the foot is considered planted."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_isPlantedMS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierLeg_isPlantedMS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkModifierLeg_isPlantedMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_isPlantedMS_Attributes = {hkbFootIkModifierLeg_isPlantedMS_AttributesList, 2};

static const hkbRoleAttribute hkbFootIkModifierLeg_isOriginalAnkleTransformMSSet_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierLeg_isOriginalAnkleTransformMSSet_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierLeg_isOriginalAnkleTransformMSSet_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierLeg_isOriginalAnkleTransformMSSet_Attributes = {hkbFootIkModifierLeg_isOriginalAnkleTransformMSSet_AttributesList, 1};

static const hkInternalClassMember hkbFootIkModifier_LegClass_Members[] = {
    {"originalAnkleTransformMS", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_originalAnkleTransformMS), &hkbFootIkModifierLeg_originalAnkleTransformMS_Attributes},
    {"kneeAxisLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_kneeAxisLS), &hkbFootIkModifierLeg_kneeAxisLS_Attributes},
    {"footEndLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_footEndLS), &hkbFootIkModifierLeg_footEndLS_Attributes},
    {"ungroundedEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_ungroundedEvent), &hkbFootIkModifierLeg_ungroundedEvent_Attributes},
    {"footPlantedAnkleHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_footPlantedAnkleHeightMS), &hkbFootIkModifierLeg_footPlantedAnkleHeightMS_Attributes},
    {"footRaisedAnkleHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_footRaisedAnkleHeightMS), &hkbFootIkModifierLeg_footRaisedAnkleHeightMS_Attributes},
    {"maxAnkleHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_maxAnkleHeightMS), &hkbFootIkModifierLeg_maxAnkleHeightMS_Attributes},
    {"minAnkleHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_minAnkleHeightMS), &hkbFootIkModifierLeg_minAnkleHeightMS_Attributes},
    {"maxKneeAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_maxKneeAngleDegrees), &hkbFootIkModifierLeg_maxKneeAngleDegrees_Attributes},
    {"minKneeAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_minKneeAngleDegrees), &hkbFootIkModifierLeg_minKneeAngleDegrees_Attributes},
    {"verticalError", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_verticalError), &hkbFootIkModifierLeg_verticalError_Attributes},
    {"hipIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_hipIndex), &hkbFootIkModifierLeg_hipIndex_Attributes},
    {"kneeIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_kneeIndex), &hkbFootIkModifierLeg_kneeIndex_Attributes},
    {"ankleIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_ankleIndex), &hkbFootIkModifierLeg_ankleIndex_Attributes},
    {"hitSomething", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_hitSomething), &hkbFootIkModifierLeg_hitSomething_Attributes},
    {"isPlantedMS", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_isPlantedMS), &hkbFootIkModifierLeg_isPlantedMS_Attributes},
    {"isOriginalAnkleTransformMSSet", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::Leg, m_isOriginalAnkleTransformMSSet), &hkbFootIkModifierLeg_isOriginalAnkleTransformMSSet_Attributes},
};

namespace {
struct hkbFootIkModifierLeg_DefaultStruct {
    int s_defaultOffsets[17];
    float m_originalAnkleTransformMS[12];
    float m_kneeAxisLS[4];
    float m_footEndLS[4];
    float m_footRaisedAnkleHeightMS;
    float m_maxAnkleHeightMS;
    float m_minAnkleHeightMS;
    float m_maxKneeAngleDegrees;
    short m_hipIndex;
    short m_kneeIndex;
    short m_ankleIndex;
};
const hkbFootIkModifierLeg_DefaultStruct hkbFootIkModifierLeg_Default = {
    {
        HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct, m_originalAnkleTransformMS),
        HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct, m_kneeAxisLS), HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct,
        m_footEndLS), -1, -2, HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct, m_footRaisedAnkleHeightMS),
        HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct, m_maxAnkleHeightMS), HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct,
        m_minAnkleHeightMS), HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct, m_maxKneeAngleDegrees), -2, -2,
        HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct, m_hipIndex), HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct,
        m_kneeIndex), HK_OFFSET_OF(hkbFootIkModifierLeg_DefaultStruct, m_ankleIndex), -2, -2, -2
    },
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    0.5f,
    0.7f,
    -0.1f,
    180.0f,
    -1,
    -1,
    -1,
};
}  // namespace

const hkClass hkbFootIkModifierLegClass(
    "hkbFootIkModifierLeg",
    0,
    sizeof(hkbFootIkModifier::Leg),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbFootIkModifier_LegClass_Members),
    17,
    &hkbFootIkModifierLeg_Default,
    0,
    0,
    2);

const hkClass &hkbFootIkModifier::Leg::staticClass() {
    return hkbFootIkModifierLegClass;
}

static void finishLoadedObjecthkbFootIkModifierLeg(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbFootIkModifier::Leg(f);
}

static void cleanupLoadedObjecthkbFootIkModifierLeg(void *p) {
    static_cast<hkbFootIkModifier::Leg *>(p)->~Leg();
}

const hkTypeInfo hkbFootIkModifierLegTypeInfo(
    "hkbFootIkModifierLeg",
    "!hkbFootIkModifier::Leg",
    finishLoadedObjecthkbFootIkModifierLeg,
    cleanupLoadedObjecthkbFootIkModifierLeg,
    0,
    sizeof(hkbFootIkModifier::Leg));

static const hkbRoleAttribute hkbFootIkModifierInternalLegData_groundPosition_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifierInternalLegData_groundPosition_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifierInternalLegData_groundPosition_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifierInternalLegData_groundPosition_Attributes = {hkbFootIkModifierInternalLegData_groundPosition_AttributesList, 1};

static const hkInternalClassMember hkbFootIkModifier_InternalLegDataClass_Members[] = {
    {"groundPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier::InternalLegData, m_groundPosition), &hkbFootIkModifierInternalLegData_groundPosition_Attributes},
    {"footIkSolver", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbFootIkModifier::InternalLegData, m_footIkSolver), 0},
};

const hkClass hkbFootIkModifierInternalLegDataClass(
    "hkbFootIkModifierInternalLegData",
    0,
    sizeof(hkbFootIkModifier::InternalLegData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbFootIkModifier_InternalLegDataClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkbFootIkModifier::InternalLegData::staticClass() {
    return hkbFootIkModifierInternalLegDataClass;
}

static void cleanupLoadedObjecthkbFootIkModifierInternalLegData(void *p) {
    static_cast<hkbFootIkModifier::InternalLegData *>(p)->~InternalLegData();
}

const hkTypeInfo hkbFootIkModifierInternalLegDataTypeInfo(
    "hkbFootIkModifierInternalLegData",
    "!hkbFootIkModifier::InternalLegData",
    0,
    cleanupLoadedObjecthkbFootIkModifierInternalLegData,
    0,
    sizeof(hkbFootIkModifier::InternalLegData));

static const hkInternalClassEnumItem hkbFootIkModifierAlignModeEnumItems[] = {
    {0, "ALIGN_MODE_FORWARD_RIGHT"},
    {1, "ALIGN_MODE_FORWARD"},
};

static const hkInternalClassEnum hkbFootIkModifierEnums[] = {
    {"AlignMode", hkbFootIkModifierAlignModeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbFootIkModifierAlignModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbFootIkModifierEnums[0]);

static const hkDescriptionAttribute hkbFootIkModifier_gains_hkDescription = {"The gains that can be used to smooth out the foot IK, avoiding abrupt changes from one frame to the next."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_gains_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_gains_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_gains_Attributes = {hkbFootIkModifier_gains_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifier_legs_hkDescription = {"The properties of each leg of the character."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_legs_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_legs_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_legs_Attributes = {hkbFootIkModifier_legs_AttributesList, 1};

static const hkRangeRealAttribute hkbFootIkModifier_raycastDistanceUp_hkRangeReal(0.0f, 100.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkModifier_raycastDistanceUp_hkDescription = {"When ray casting from the foot towards the ground, the distance above the foot where the ray starts."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_raycastDistanceUp_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifier_raycastDistanceUp_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifier_raycastDistanceUp_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_raycastDistanceUp_Attributes = {hkbFootIkModifier_raycastDistanceUp_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkModifier_raycastDistanceDown_hkRangeReal(0.0f, 100.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkModifier_raycastDistanceDown_hkDescription = {"When ray casting from the foot towards the ground, the distance below the foot where the ray ends."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_raycastDistanceDown_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifier_raycastDistanceDown_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifier_raycastDistanceDown_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_raycastDistanceDown_Attributes = {hkbFootIkModifier_raycastDistanceDown_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkModifier_originalGroundHeightMS_hkRangeReal(-10.0f, 10.0f, -1.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkModifier_originalGroundHeightMS_hkDescription = {"The height of the ground where the model was created/animated, in model space."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_originalGroundHeightMS_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifier_originalGroundHeightMS_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifier_originalGroundHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_originalGroundHeightMS_Attributes = {hkbFootIkModifier_originalGroundHeightMS_AttributesList, 2};

static const hkbRoleAttribute hkbFootIkModifier_errorOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbFootIkModifier_errorOut_hkDescription = {"This is the weighted average of the min and the max distance between the actual feet position relative to the ground and the desired feet position relative to the ground based on m_gains.m_errorUpDownBias. The modifier computes this information and stores it in this property. Based on m_gains.m_worldFromModelFeedbackGain property it then decides whether to apply it or not."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_errorOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkModifier_errorOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkModifier_errorOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_errorOut_Attributes = {hkbFootIkModifier_errorOut_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkModifier_verticalOffset_hkRangeReal(-10.0f, 10.0f, -1.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkModifier_verticalOffset_hkDescription = {"The extra vertical distance the character is offset during IK.  Useful for crouching the character."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_verticalOffset_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkModifier_verticalOffset_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkModifier_verticalOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_verticalOffset_Attributes = {hkbFootIkModifier_verticalOffset_AttributesList, 2};

static const hkDescriptionAttribute hkbFootIkModifier_collisionFilterInfo_hkDescription = {"The collision filter info to use when raycasting the ground.  Normally, you should set this to a layer that collides with your ground terrain."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_collisionFilterInfo_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_collisionFilterInfo_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_collisionFilterInfo_Attributes = {hkbFootIkModifier_collisionFilterInfo_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifier_forwardAlignFraction_hkDescription = {"How much to align the character to the ground normal in the forward direction. This works only when the m_alignMode is set to ALIGN_MODE_FORWARD."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_forwardAlignFraction_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_forwardAlignFraction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_forwardAlignFraction_Attributes = {hkbFootIkModifier_forwardAlignFraction_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifier_sidewaysAlignFraction_hkDescription = {"How much to align the character to the ground normal in the sideways direction. This works only when the m_alignMode is set to ALIGN_MODE_FORWARD."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_sidewaysAlignFraction_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_sidewaysAlignFraction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_sidewaysAlignFraction_Attributes = {hkbFootIkModifier_sidewaysAlignFraction_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifier_sidewaysSampleWidth_hkDescription = {"How far from the world-from-model in the sideways direction to cast the rays to compute the ground slope in the sideways direction. This works only when the m_alignMode is set to ALIGN_MODE_FORWARD."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_sidewaysSampleWidth_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_sidewaysSampleWidth_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_sidewaysSampleWidth_Attributes = {hkbFootIkModifier_sidewaysSampleWidth_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifier_useTrackData_hkDescription = {"Set this to true if you are using the Foot IK Controls Modifier to turn on foot IK.  Set this to false if you just want foot IK to be on all the time."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_useTrackData_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_useTrackData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_useTrackData_Attributes = {hkbFootIkModifier_useTrackData_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifier_lockFeetWhenPlanted_hkDescription = {"Whether to lock the feet on the ground."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_lockFeetWhenPlanted_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_lockFeetWhenPlanted_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_lockFeetWhenPlanted_Attributes = {hkbFootIkModifier_lockFeetWhenPlanted_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifier_useCharacterUpVector_hkDescription = {"Whether to use the character up-vector as the up-vector instead of world up vector. If this is set to true the rays are cast in the direction opposite to model up vector instead of in the direction of gravity. This is useful if you want the character to be in any orientation. When this is set to true you would probably want the m_hipOrientationGain to be zero and  m_alignWorldFromModelGain to be greater than zero."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_useCharacterUpVector_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_useCharacterUpVector_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_useCharacterUpVector_Attributes = {hkbFootIkModifier_useCharacterUpVector_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifier_keepSourceFootEndAboveGround_hkDescription = {"If true, the desired foot height will be displaced upward if foot end of the source animation penetrates ground.  This can be useful if blending animations causes the blended foot position to go below ground.  Uses legs' Foot End LS parameter."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_keepSourceFootEndAboveGround_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_keepSourceFootEndAboveGround_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_keepSourceFootEndAboveGround_Attributes = {hkbFootIkModifier_keepSourceFootEndAboveGround_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkModifier_alignMode_hkDescription = {"How to align the world-from-model when hkbFootIkGains::m_alignWorldFromModelGain is non-zero."};
static const hkInternalCustomAttributes::Attribute hkbFootIkModifier_alignMode_AttributesList[] = {
    {"hk.Description", &hkbFootIkModifier_alignMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkModifier_alignMode_Attributes = {hkbFootIkModifier_alignMode_AttributesList, 1};

const hkInternalClassMember hkbFootIkModifier::Members[] = {
    {"gains", &hkbFootIkGainsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_gains), &hkbFootIkModifier_gains_Attributes},
    {"legs", &hkbFootIkModifierLegClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_legs), &hkbFootIkModifier_legs_Attributes},
    {"raycastDistanceUp", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_raycastDistanceUp), &hkbFootIkModifier_raycastDistanceUp_Attributes},
    {"raycastDistanceDown", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_raycastDistanceDown), &hkbFootIkModifier_raycastDistanceDown_Attributes},
    {"originalGroundHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_originalGroundHeightMS), &hkbFootIkModifier_originalGroundHeightMS_Attributes},
    {"errorOut", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_errorOut), &hkbFootIkModifier_errorOut_Attributes},
    {"verticalOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_verticalOffset), &hkbFootIkModifier_verticalOffset_Attributes},
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_collisionFilterInfo), &hkbFootIkModifier_collisionFilterInfo_Attributes},
    {"forwardAlignFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_forwardAlignFraction), &hkbFootIkModifier_forwardAlignFraction_Attributes},
    {"sidewaysAlignFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_sidewaysAlignFraction), &hkbFootIkModifier_sidewaysAlignFraction_Attributes},
    {"sidewaysSampleWidth", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_sidewaysSampleWidth), &hkbFootIkModifier_sidewaysSampleWidth_Attributes},
    {"useTrackData", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_useTrackData), &hkbFootIkModifier_useTrackData_Attributes},
    {"lockFeetWhenPlanted", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_lockFeetWhenPlanted), &hkbFootIkModifier_lockFeetWhenPlanted_Attributes},
    {"useCharacterUpVector", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_useCharacterUpVector), &hkbFootIkModifier_useCharacterUpVector_Attributes},
    {"keepSourceFootEndAboveGround", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_keepSourceFootEndAboveGround), &hkbFootIkModifier_keepSourceFootEndAboveGround_Attributes},
    {"alignMode", 0, hkbFootIkModifierAlignModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbFootIkModifier, m_alignMode), &hkbFootIkModifier_alignMode_Attributes},
    {"internalLegData", &hkbFootIkModifierInternalLegDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbFootIkModifier, m_internalLegData), 0},
    {"prevIsFootIkEnabled", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbFootIkModifier, m_prevIsFootIkEnabled), 0},
    {"isSetUp", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbFootIkModifier, m_isSetUp), 0},
    {"isGroundPositionValid", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbFootIkModifier, m_isGroundPositionValid), 0},
};

namespace {
struct hkbFootIkModifier_DefaultStruct {
    int s_defaultOffsets[20];
    float m_raycastDistanceUp;
    float m_raycastDistanceDown;
    unsigned int m_collisionFilterInfo;
    float m_forwardAlignFraction;
    float m_sidewaysSampleWidth;
    signed char m_keepSourceFootEndAboveGround;
    signed char m_alignMode;
};
const hkbFootIkModifier_DefaultStruct hkbFootIkModifier_Default = {
    {
        -1, -1, HK_OFFSET_OF(hkbFootIkModifier_DefaultStruct, m_raycastDistanceUp), HK_OFFSET_OF(hkbFootIkModifier_DefaultStruct,
        m_raycastDistanceDown), -2, -2, -2, HK_OFFSET_OF(hkbFootIkModifier_DefaultStruct, m_collisionFilterInfo),
        HK_OFFSET_OF(hkbFootIkModifier_DefaultStruct, m_forwardAlignFraction), -2, HK_OFFSET_OF(hkbFootIkModifier_DefaultStruct,
        m_sidewaysSampleWidth), -2, -2, -2, HK_OFFSET_OF(hkbFootIkModifier_DefaultStruct, m_keepSourceFootEndAboveGround),
        HK_OFFSET_OF(hkbFootIkModifier_DefaultStruct, m_alignMode), -1, -1, -1, -1
    },
    0.5f,
    0.8f,
    3,
    1.0f,
    0.2f,
    1,
    0,
};
}  // namespace

const hkClass hkbFootIkModifierClass(
    "hkbFootIkModifier",
    &hkbModifierClass,
    sizeof(hkbFootIkModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbFootIkModifierEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbFootIkModifier::Members),
    20,
    &hkbFootIkModifier_Default,
    0,
    0,
    4);

const hkClass &hkbFootIkModifier::staticClass() {
    return hkbFootIkModifierClass;
}

static void finishLoadedObjecthkbFootIkModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbFootIkModifier(f);
}

static void cleanupLoadedObjecthkbFootIkModifier(void *p) {
    static_cast<hkbFootIkModifier *>(p)->~hkbFootIkModifier();
}

static const void *getVtablehkbFootIkModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbFootIkModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbFootIkModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbFootIkModifierTypeInfo(
    "hkbFootIkModifier",
    "!hkbFootIkModifier",
    finishLoadedObjecthkbFootIkModifier,
    cleanupLoadedObjecthkbFootIkModifier,
    getVtablehkbFootIkModifier(),
    sizeof(hkbFootIkModifier));
