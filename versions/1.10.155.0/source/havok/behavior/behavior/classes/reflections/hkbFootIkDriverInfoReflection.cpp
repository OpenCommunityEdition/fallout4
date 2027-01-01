#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"

extern const hkClass hkbFootIkDriverInfoClass;
extern const hkClass hkbFootIkDriverInfoLegClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkTypeInfo hkbFootIkDriverInfoLegTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbFootIkDriverInfoTypeInfo;

static const hkbRoleAttribute hkbFootIkDriverInfoLeg_kneeAxisLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_kneeAxisLS_hkDescription = {"The axis of rotation of the knee, in local space of the knee."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_kneeAxisLS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkDriverInfoLeg_kneeAxisLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfoLeg_kneeAxisLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_kneeAxisLS_Attributes = {hkbFootIkDriverInfoLeg_kneeAxisLS_AttributesList, 2};

static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_footEndLS_hkDescription = {"The end of the foot, in the local space of the ankle/foot. If this is zero the length of the foot won't be considered, so only one raycast will be used."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_footEndLS_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfoLeg_footEndLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_footEndLS_Attributes = {hkbFootIkDriverInfoLeg_footEndLS_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_footPlantedAnkleHeightMS_hkDescription = {"The height of the ankle below which the foot is considered planted. Used to calculate gains."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_footPlantedAnkleHeightMS_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfoLeg_footPlantedAnkleHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_footPlantedAnkleHeightMS_Attributes = {hkbFootIkDriverInfoLeg_footPlantedAnkleHeightMS_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_footRaisedAnkleHeightMS_hkDescription = {"The height of the ankle above which the foot is considered fully raised. Used to calculate gains."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_footRaisedAnkleHeightMS_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfoLeg_footRaisedAnkleHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_footRaisedAnkleHeightMS_Attributes = {hkbFootIkDriverInfoLeg_footRaisedAnkleHeightMS_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_maxAnkleHeightMS_hkDescription = {"The maximum height the ankle can reach, in model space, as a result of foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_maxAnkleHeightMS_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfoLeg_maxAnkleHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_maxAnkleHeightMS_Attributes = {hkbFootIkDriverInfoLeg_maxAnkleHeightMS_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_minAnkleHeightMS_hkDescription = {"The minimum height the ankle can reach, in model space, as a result of foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_minAnkleHeightMS_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfoLeg_minAnkleHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_minAnkleHeightMS_Attributes = {hkbFootIkDriverInfoLeg_minAnkleHeightMS_AttributesList, 1};

static const hkRangeRealAttribute hkbFootIkDriverInfoLeg_maxKneeAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_maxKneeAngleDegrees_hkDescription = {"The maximum knee angle that is allowed as a result of foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_maxKneeAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkDriverInfoLeg_maxKneeAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfoLeg_maxKneeAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_maxKneeAngleDegrees_Attributes = {hkbFootIkDriverInfoLeg_maxKneeAngleDegrees_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkDriverInfoLeg_minKneeAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_minKneeAngleDegrees_hkDescription = {"The minimum knee angle that is allowed as a result of foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_minKneeAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkDriverInfoLeg_minKneeAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfoLeg_minKneeAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_minKneeAngleDegrees_Attributes = {hkbFootIkDriverInfoLeg_minKneeAngleDegrees_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkDriverInfoLeg_maxAnkleAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_maxAnkleAngleDegrees_hkDescription = {"The maximum ankle angle that is allowed as a result of foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_maxAnkleAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkDriverInfoLeg_maxAnkleAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfoLeg_maxAnkleAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_maxAnkleAngleDegrees_Attributes = {hkbFootIkDriverInfoLeg_maxAnkleAngleDegrees_AttributesList, 2};

static const hkbRoleAttribute hkbFootIkDriverInfoLeg_hipIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbFootIkDriverInfoLeg_hipIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Foot IK Bones", "", false, false, false};
static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_hipIndex_hkDescription = {"The hip bone."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_hipIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkDriverInfoLeg_hipIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbFootIkDriverInfoLeg_hipIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfoLeg_hipIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_hipIndex_Attributes = {hkbFootIkDriverInfoLeg_hipIndex_AttributesList, 3};

static const hkbRoleAttribute hkbFootIkDriverInfoLeg_hipSiblingIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbFootIkDriverInfoLeg_hipSiblingIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Foot IK Sibling Bones", "", false, false, false};
static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_hipSiblingIndex_hkDescription = {"The sibling of the hip bone. If the bone is specified then the foot IK driver applies the same rotation to the sibling bone as it does to the hip bone."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_hipSiblingIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkDriverInfoLeg_hipSiblingIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbFootIkDriverInfoLeg_hipSiblingIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfoLeg_hipSiblingIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_hipSiblingIndex_Attributes = {hkbFootIkDriverInfoLeg_hipSiblingIndex_AttributesList, 3};

static const hkbRoleAttribute hkbFootIkDriverInfoLeg_kneeIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbFootIkDriverInfoLeg_kneeIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Foot IK Bones", "", false, false, false};
static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_kneeIndex_hkDescription = {"The knee bone."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_kneeIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkDriverInfoLeg_kneeIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbFootIkDriverInfoLeg_kneeIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfoLeg_kneeIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_kneeIndex_Attributes = {hkbFootIkDriverInfoLeg_kneeIndex_AttributesList, 3};

static const hkbRoleAttribute hkbFootIkDriverInfoLeg_kneeSiblingIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbFootIkDriverInfoLeg_kneeSiblingIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Foot IK Sibling Bones", "", false, false, false};
static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_kneeSiblingIndex_hkDescription = {"The sibling of the knee bone. If the bone is specified then the foot IK driver applies the same rotation to the sibling bone as it does to the knee bone."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_kneeSiblingIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkDriverInfoLeg_kneeSiblingIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbFootIkDriverInfoLeg_kneeSiblingIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfoLeg_kneeSiblingIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_kneeSiblingIndex_Attributes = {hkbFootIkDriverInfoLeg_kneeSiblingIndex_AttributesList, 3};

static const hkbRoleAttribute hkbFootIkDriverInfoLeg_ankleIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbFootIkDriverInfoLeg_ankleIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Foot IK Bones", "", false, false, false};
static const hkDescriptionAttribute hkbFootIkDriverInfoLeg_ankleIndex_hkDescription = {"The ankle bone."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfoLeg_ankleIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkDriverInfoLeg_ankleIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbFootIkDriverInfoLeg_ankleIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfoLeg_ankleIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfoLeg_ankleIndex_Attributes = {hkbFootIkDriverInfoLeg_ankleIndex_AttributesList, 3};

static const hkInternalClassMember hkbFootIkDriverInfo_LegClass_Members[] = {
    {"kneeAxisLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_kneeAxisLS), &hkbFootIkDriverInfoLeg_kneeAxisLS_Attributes},
    {"footEndLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_footEndLS), &hkbFootIkDriverInfoLeg_footEndLS_Attributes},
    {"footPlantedAnkleHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_footPlantedAnkleHeightMS), &hkbFootIkDriverInfoLeg_footPlantedAnkleHeightMS_Attributes},
    {"footRaisedAnkleHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_footRaisedAnkleHeightMS), &hkbFootIkDriverInfoLeg_footRaisedAnkleHeightMS_Attributes},
    {"maxAnkleHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_maxAnkleHeightMS), &hkbFootIkDriverInfoLeg_maxAnkleHeightMS_Attributes},
    {"minAnkleHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_minAnkleHeightMS), &hkbFootIkDriverInfoLeg_minAnkleHeightMS_Attributes},
    {"maxKneeAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_maxKneeAngleDegrees), &hkbFootIkDriverInfoLeg_maxKneeAngleDegrees_Attributes},
    {"minKneeAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_minKneeAngleDegrees), &hkbFootIkDriverInfoLeg_minKneeAngleDegrees_Attributes},
    {"maxAnkleAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_maxAnkleAngleDegrees), &hkbFootIkDriverInfoLeg_maxAnkleAngleDegrees_Attributes},
    {"hipIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_hipIndex), &hkbFootIkDriverInfoLeg_hipIndex_Attributes},
    {"hipSiblingIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_hipSiblingIndex), &hkbFootIkDriverInfoLeg_hipSiblingIndex_Attributes},
    {"kneeIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_kneeIndex), &hkbFootIkDriverInfoLeg_kneeIndex_Attributes},
    {"kneeSiblingIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_kneeSiblingIndex), &hkbFootIkDriverInfoLeg_kneeSiblingIndex_Attributes},
    {"ankleIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo::Leg, m_ankleIndex), &hkbFootIkDriverInfoLeg_ankleIndex_Attributes},
};

namespace {
struct hkbFootIkDriverInfoLeg_DefaultStruct {
    int s_defaultOffsets[14];
    float m_kneeAxisLS[4];
    float m_footEndLS[4];
    float m_footRaisedAnkleHeightMS;
    float m_maxAnkleHeightMS;
    float m_minAnkleHeightMS;
    float m_maxKneeAngleDegrees;
    float m_maxAnkleAngleDegrees;
    short m_hipIndex;
    short m_hipSiblingIndex;
    short m_kneeIndex;
    short m_kneeSiblingIndex;
    short m_ankleIndex;
};
const hkbFootIkDriverInfoLeg_DefaultStruct hkbFootIkDriverInfoLeg_Default = {
    {
        HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct, m_kneeAxisLS), HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct,
        m_footEndLS), -2, HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct, m_footRaisedAnkleHeightMS),
        HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct, m_maxAnkleHeightMS), HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct,
        m_minAnkleHeightMS), HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct, m_maxKneeAngleDegrees), -2,
        HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct, m_maxAnkleAngleDegrees),
        HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct, m_hipIndex), HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct,
        m_hipSiblingIndex), HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct, m_kneeIndex),
        HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct, m_kneeSiblingIndex), HK_OFFSET_OF(hkbFootIkDriverInfoLeg_DefaultStruct,
        m_ankleIndex)
    },
    {0.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    0.5f,
    0.7f,
    -0.1f,
    180.0f,
    45.0f,
    -1,
    -1,
    -1,
    -1,
    -1,
};
}  // namespace

const hkClass hkbFootIkDriverInfoLegClass(
    "hkbFootIkDriverInfoLeg",
    0,
    sizeof(hkbFootIkDriverInfo::Leg),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbFootIkDriverInfo_LegClass_Members),
    14,
    &hkbFootIkDriverInfoLeg_Default,
    0,
    0,
    1);

const hkClass &hkbFootIkDriverInfo::Leg::staticClass() {
    return hkbFootIkDriverInfoLegClass;
}

static void finishLoadedObjecthkbFootIkDriverInfoLeg(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbFootIkDriverInfo::Leg(f);
}

static void cleanupLoadedObjecthkbFootIkDriverInfoLeg(void *p) {
    static_cast<hkbFootIkDriverInfo::Leg *>(p)->~Leg();
}

const hkTypeInfo hkbFootIkDriverInfoLegTypeInfo(
    "hkbFootIkDriverInfoLeg",
    "!hkbFootIkDriverInfo::Leg",
    finishLoadedObjecthkbFootIkDriverInfoLeg,
    cleanupLoadedObjecthkbFootIkDriverInfoLeg,
    0,
    sizeof(hkbFootIkDriverInfo::Leg));

static const hkDescriptionAttribute hkbFootIkDriverInfo_legs_hkDescription = {"The properties of each leg of the character."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_legs_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfo_legs_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_legs_Attributes = {hkbFootIkDriverInfo_legs_AttributesList, 1};

static const hkRangeRealAttribute hkbFootIkDriverInfo_raycastDistanceUp_hkRangeReal(0.0f, 1000.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkDriverInfo_raycastDistanceUp_hkDescription = {"When ray casting from the foot towards the ground, the distance above the foot where the ray starts."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_raycastDistanceUp_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkDriverInfo_raycastDistanceUp_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfo_raycastDistanceUp_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_raycastDistanceUp_Attributes = {hkbFootIkDriverInfo_raycastDistanceUp_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkDriverInfo_raycastDistanceDown_hkRangeReal(0.0f, 1000.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkDriverInfo_raycastDistanceDown_hkDescription = {"When ray casting from the foot towards the ground, the distance below the foot where the ray ends."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_raycastDistanceDown_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkDriverInfo_raycastDistanceDown_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfo_raycastDistanceDown_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_raycastDistanceDown_Attributes = {hkbFootIkDriverInfo_raycastDistanceDown_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkDriverInfo_originalGroundHeightMS_hkRangeReal(-10.0f, 10.0f, -1.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkDriverInfo_originalGroundHeightMS_hkDescription = {"The height of the ground where the model was created/animated, in model space."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_originalGroundHeightMS_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkDriverInfo_originalGroundHeightMS_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfo_originalGroundHeightMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_originalGroundHeightMS_Attributes = {hkbFootIkDriverInfo_originalGroundHeightMS_AttributesList, 2};

static const hkRangeRealAttribute hkbFootIkDriverInfo_verticalOffset_hkRangeReal(-10.0f, 10.0f, -1.0f, 1.0f);
static const hkDescriptionAttribute hkbFootIkDriverInfo_verticalOffset_hkDescription = {"The extra vertical distance the character is offset during IK.  Useful for crouching the character."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_verticalOffset_AttributesList[] = {
    {"hk.RangeReal", &hkbFootIkDriverInfo_verticalOffset_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbFootIkDriverInfo_verticalOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_verticalOffset_Attributes = {hkbFootIkDriverInfo_verticalOffset_AttributesList, 2};

static const hkDescriptionAttribute hkbFootIkDriverInfo_collisionFilterInfo_hkDescription = {"The collision filter info to use when raycasting the ground.  Normally, you should set this to a layer that collides with your ground terrain."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_collisionFilterInfo_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfo_collisionFilterInfo_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_collisionFilterInfo_Attributes = {hkbFootIkDriverInfo_collisionFilterInfo_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfo_forwardAlignFraction_hkDescription = {"How much to align the character to the ground normal in the forward direction."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_forwardAlignFraction_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfo_forwardAlignFraction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_forwardAlignFraction_Attributes = {hkbFootIkDriverInfo_forwardAlignFraction_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfo_sidewaysAlignFraction_hkDescription = {"How much to align the character to the ground normal in the sideways direction."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_sidewaysAlignFraction_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfo_sidewaysAlignFraction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_sidewaysAlignFraction_Attributes = {hkbFootIkDriverInfo_sidewaysAlignFraction_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfo_sidewaysSampleWidth_hkDescription = {"How far from the world-from-model in the sideways direction to cast the rays to compute the ground slope in the sideways direction. This applies only when the m_isQuadrupedNarrow is set to true."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_sidewaysSampleWidth_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfo_sidewaysSampleWidth_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_sidewaysSampleWidth_Attributes = {hkbFootIkDriverInfo_sidewaysSampleWidth_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfo_lockFeetWhenPlanted_hkDescription = {"Whether to lock the feet on the ground."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_lockFeetWhenPlanted_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfo_lockFeetWhenPlanted_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_lockFeetWhenPlanted_Attributes = {hkbFootIkDriverInfo_lockFeetWhenPlanted_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfo_useCharacterUpVector_hkDescription = {"Whether to use the character up-vector as the up-vector instead of world up vector. If this is set to true the rays are cast in the direction opposite to model up vector instead of in the direction of gravity. This is useful if you want the character to be in any orientation. When this is set to true you would probably want the m_hipOrientationGain to be zero and  m_alignWorldFromModelGain to be greater than zero."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_useCharacterUpVector_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfo_useCharacterUpVector_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_useCharacterUpVector_Attributes = {hkbFootIkDriverInfo_useCharacterUpVector_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfo_isQuadrupedNarrow_hkDescription = {"This works for any character with more the two legs. If the character is such that in the sideways direction the feet are really close then set this to true."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_isQuadrupedNarrow_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfo_isQuadrupedNarrow_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_isQuadrupedNarrow_Attributes = {hkbFootIkDriverInfo_isQuadrupedNarrow_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkDriverInfo_keepSourceFootEndAboveGround_hkDescription = {"If true, the desired foot height will be displaced upward if foot end of the source animation penetrates ground.  This can be useful if blending animations causes the blended foot position to go below ground.  Uses legs' Foot End LS parameter."};
static const hkInternalCustomAttributes::Attribute hkbFootIkDriverInfo_keepSourceFootEndAboveGround_AttributesList[] = {
    {"hk.Description", &hkbFootIkDriverInfo_keepSourceFootEndAboveGround_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkDriverInfo_keepSourceFootEndAboveGround_Attributes = {hkbFootIkDriverInfo_keepSourceFootEndAboveGround_AttributesList, 1};

static const hkInternalClassMember hkbFootIkDriverInfoClass_Members[] = {
    {"legs", &hkbFootIkDriverInfoLegClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_legs), &hkbFootIkDriverInfo_legs_Attributes},
    {"raycastDistanceUp", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_raycastDistanceUp), &hkbFootIkDriverInfo_raycastDistanceUp_Attributes},
    {"raycastDistanceDown", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_raycastDistanceDown), &hkbFootIkDriverInfo_raycastDistanceDown_Attributes},
    {"originalGroundHeightMS", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_originalGroundHeightMS), &hkbFootIkDriverInfo_originalGroundHeightMS_Attributes},
    {"verticalOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_verticalOffset), &hkbFootIkDriverInfo_verticalOffset_Attributes},
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_collisionFilterInfo), &hkbFootIkDriverInfo_collisionFilterInfo_Attributes},
    {"forwardAlignFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_forwardAlignFraction), &hkbFootIkDriverInfo_forwardAlignFraction_Attributes},
    {"sidewaysAlignFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_sidewaysAlignFraction), &hkbFootIkDriverInfo_sidewaysAlignFraction_Attributes},
    {"sidewaysSampleWidth", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_sidewaysSampleWidth), &hkbFootIkDriverInfo_sidewaysSampleWidth_Attributes},
    {"lockFeetWhenPlanted", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_lockFeetWhenPlanted), &hkbFootIkDriverInfo_lockFeetWhenPlanted_Attributes},
    {"useCharacterUpVector", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_useCharacterUpVector), &hkbFootIkDriverInfo_useCharacterUpVector_Attributes},
    {"isQuadrupedNarrow", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_isQuadrupedNarrow), &hkbFootIkDriverInfo_isQuadrupedNarrow_Attributes},
    {"keepSourceFootEndAboveGround", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkDriverInfo, m_keepSourceFootEndAboveGround), &hkbFootIkDriverInfo_keepSourceFootEndAboveGround_Attributes},
};

namespace {
struct hkbFootIkDriverInfo_DefaultStruct {
    int s_defaultOffsets[13];
    float m_raycastDistanceUp;
    float m_raycastDistanceDown;
    unsigned int m_collisionFilterInfo;
    float m_forwardAlignFraction;
    float m_sidewaysAlignFraction;
    signed char m_keepSourceFootEndAboveGround;
};
const hkbFootIkDriverInfo_DefaultStruct hkbFootIkDriverInfo_Default = {
    {
        -1, HK_OFFSET_OF(hkbFootIkDriverInfo_DefaultStruct, m_raycastDistanceUp), HK_OFFSET_OF(hkbFootIkDriverInfo_DefaultStruct,
        m_raycastDistanceDown), -2, -2, HK_OFFSET_OF(hkbFootIkDriverInfo_DefaultStruct, m_collisionFilterInfo),
        HK_OFFSET_OF(hkbFootIkDriverInfo_DefaultStruct, m_forwardAlignFraction), HK_OFFSET_OF(hkbFootIkDriverInfo_DefaultStruct,
        m_sidewaysAlignFraction), -2, -2, -2, -2, HK_OFFSET_OF(hkbFootIkDriverInfo_DefaultStruct, m_keepSourceFootEndAboveGround)
    },
    0.5f,
    0.8f,
    3,
    1.0f,
    1.0f,
    1,
};
}  // namespace

const hkClass hkbFootIkDriverInfoClass(
    "hkbFootIkDriverInfo",
    &hkReferencedObjectClass,
    sizeof(hkbFootIkDriverInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbFootIkDriverInfoClass_Members),
    13,
    &hkbFootIkDriverInfo_Default,
    0,
    0,
    1);

const hkClass &hkbFootIkDriverInfo::staticClass() {
    return hkbFootIkDriverInfoClass;
}

static void finishLoadedObjecthkbFootIkDriverInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbFootIkDriverInfo(f);
}

static void cleanupLoadedObjecthkbFootIkDriverInfo(void *p) {
    static_cast<hkbFootIkDriverInfo *>(p)->~hkbFootIkDriverInfo();
}

static const void *getVtablehkbFootIkDriverInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbFootIkDriverInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbFootIkDriverInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbFootIkDriverInfoTypeInfo(
    "hkbFootIkDriverInfo",
    "!hkbFootIkDriverInfo",
    finishLoadedObjecthkbFootIkDriverInfo,
    cleanupLoadedObjecthkbFootIkDriverInfo,
    getVtablehkbFootIkDriverInfo(),
    sizeof(hkbFootIkDriverInfo));
