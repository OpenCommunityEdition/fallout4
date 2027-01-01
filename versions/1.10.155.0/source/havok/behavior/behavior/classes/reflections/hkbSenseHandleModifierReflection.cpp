#include "havok/behavior/behavior/modifier/sensehandle/hkbsensehandlemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbSenseHandleModifierClass;
extern const hkClass hkbSenseHandleModifierRangeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkTypeInfo hkbSenseHandleModifierRangeTypeInfo;
extern const hkClass hkbHandleClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClassEnum *hkbSenseHandleModifierSensingModeEnum;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbSenseHandleModifierTypeInfo;

static const hkDescriptionAttribute hkbSenseHandleModifierRange_event_hkDescription = {"The event to send if the handle is found in this range."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifierRange_event_AttributesList[] = {
    {"hk.Description", &hkbSenseHandleModifierRange_event_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifierRange_event_Attributes = {hkbSenseHandleModifierRange_event_AttributesList, 1};

static const hkRangeRealAttribute hkbSenseHandleModifierRange_minDistance_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbSenseHandleModifierRange_minDistance_hkDescription = {"The minimum distance between the sensor position and the sensed handle."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifierRange_minDistance_AttributesList[] = {
    {"hk.RangeReal", &hkbSenseHandleModifierRange_minDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbSenseHandleModifierRange_minDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifierRange_minDistance_Attributes = {hkbSenseHandleModifierRange_minDistance_AttributesList, 2};

static const hkRangeRealAttribute hkbSenseHandleModifierRange_maxDistance_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbSenseHandleModifierRange_maxDistance_hkDescription = {"The maximum distance between the sensor position and the sensed handle."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifierRange_maxDistance_AttributesList[] = {
    {"hk.RangeReal", &hkbSenseHandleModifierRange_maxDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbSenseHandleModifierRange_maxDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifierRange_maxDistance_Attributes = {hkbSenseHandleModifierRange_maxDistance_AttributesList, 2};

static const hkDescriptionAttribute hkbSenseHandleModifierRange_ignoreHandle_hkDescription = {"Whether or not to output the handle found."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifierRange_ignoreHandle_AttributesList[] = {
    {"hk.Description", &hkbSenseHandleModifierRange_ignoreHandle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifierRange_ignoreHandle_Attributes = {hkbSenseHandleModifierRange_ignoreHandle_AttributesList, 1};

static const hkInternalClassMember hkbSenseHandleModifier_RangeClass_Members[] = {
    {"event", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier::Range, m_event), &hkbSenseHandleModifierRange_event_Attributes},
    {"minDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier::Range, m_minDistance), &hkbSenseHandleModifierRange_minDistance_Attributes},
    {"maxDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier::Range, m_maxDistance), &hkbSenseHandleModifierRange_maxDistance_Attributes},
    {"ignoreHandle", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier::Range, m_ignoreHandle), &hkbSenseHandleModifierRange_ignoreHandle_Attributes},
};

namespace {
struct hkbSenseHandleModifierRange_DefaultStruct {
    int s_defaultOffsets[4];
    float m_maxDistance;
};
const hkbSenseHandleModifierRange_DefaultStruct hkbSenseHandleModifierRange_Default = {
    {-1, -2, HK_OFFSET_OF(hkbSenseHandleModifierRange_DefaultStruct, m_maxDistance), -1},
    1.0f,
};
}  // namespace

const hkClass hkbSenseHandleModifierRangeClass(
    "hkbSenseHandleModifierRange",
    0,
    sizeof(hkbSenseHandleModifier::Range),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSenseHandleModifier_RangeClass_Members),
    4,
    &hkbSenseHandleModifierRange_Default,
    0,
    0,
    0);

const hkClass &hkbSenseHandleModifier::Range::staticClass() {
    return hkbSenseHandleModifierRangeClass;
}

static void finishLoadedObjecthkbSenseHandleModifierRange(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSenseHandleModifier::Range(f);
}

static void cleanupLoadedObjecthkbSenseHandleModifierRange(void *p) {
    static_cast<hkbSenseHandleModifier::Range *>(p)->~Range();
}

const hkTypeInfo hkbSenseHandleModifierRangeTypeInfo(
    "hkbSenseHandleModifierRange",
    "!hkbSenseHandleModifier::Range",
    finishLoadedObjecthkbSenseHandleModifierRange,
    cleanupLoadedObjecthkbSenseHandleModifierRange,
    0,
    sizeof(hkbSenseHandleModifier::Range));

static const hkInternalClassEnumItem hkbSenseHandleModifierSensingModeEnumItems[] = {
    {0, "SENSE_IN_NEARBY_RIGID_BODIES"},
    {1, "SENSE_IN_RIGID_BODIES_OUTSIDE_THIS_CHARACTER"},
    {2, "SENSE_IN_OTHER_CHARACTER_RIGID_BODIES"},
    {3, "SENSE_IN_THIS_CHARACTER_RIGID_BODIES"},
    {4, "SENSE_IN_GIVEN_CHARACTER_RIGID_BODIES"},
    {5, "SENSE_IN_GIVEN_RIGID_BODY"},
    {6, "SENSE_IN_OTHER_CHARACTER_SKELETON"},
    {7, "SENSE_IN_THIS_CHARACTER_SKELETON"},
    {8, "SENSE_IN_GIVEN_CHARACTER_SKELETON"},
    {9, "SENSE_IN_GIVEN_LOCAL_FRAME_GROUP"},
};

static const hkInternalClassEnum hkbSenseHandleModifierEnums[] = {
    {"SensingMode", hkbSenseHandleModifierSensingModeEnumItems, 10, 0, 0},
};

const hkClassEnum *hkbSenseHandleModifierSensingModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbSenseHandleModifierEnums[0]);

static const hkbRoleAttribute hkbSenseHandleModifier_sensorLocalOffset_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbSenseHandleModifier_sensorLocalOffset_hkDescription = {"The offset of the sensor location in the space of the sensor bone or character."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_sensorLocalOffset_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSenseHandleModifier_sensorLocalOffset_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSenseHandleModifier_sensorLocalOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_sensorLocalOffset_Attributes = {hkbSenseHandleModifier_sensorLocalOffset_AttributesList, 2};

static const hkDescriptionAttribute hkbSenseHandleModifier_ranges_hkDescription = {"The ranges of distances in which to look for handles."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_ranges_AttributesList[] = {
    {"hk.Description", &hkbSenseHandleModifier_ranges_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_ranges_Attributes = {hkbSenseHandleModifier_ranges_AttributesList, 1};

static const hkbRoleAttribute hkbSenseHandleModifier_handleOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(48)};
static const hkDescriptionAttribute hkbSenseHandleModifier_handleOut_hkDescription = {"The handle that has been sensed. This will be null if no handle has been sensed."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_handleOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSenseHandleModifier_handleOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSenseHandleModifier_handleOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_handleOut_Attributes = {hkbSenseHandleModifier_handleOut_AttributesList, 2};

static const hkbRoleAttribute hkbSenseHandleModifier_handleIn_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_CHARACTER_PROPERTY};
static const hkDescriptionAttribute hkbSenseHandleModifier_handleIn_hkDescription = {"In sensing modes beginning with SENSE_IN_GIVEN, a handle will be sensed relative to this handle."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_handleIn_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSenseHandleModifier_handleIn_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSenseHandleModifier_handleIn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_handleIn_Attributes = {hkbSenseHandleModifier_handleIn_AttributesList, 2};

static const hkDescriptionAttribute hkbSenseHandleModifier_localFrameName_hkDescription = {"The name of the local frame to be sensed, if any."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_localFrameName_AttributesList[] = {
    {"hk.Description", &hkbSenseHandleModifier_localFrameName_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_localFrameName_Attributes = {hkbSenseHandleModifier_localFrameName_AttributesList, 1};

static const hkDescriptionAttribute hkbSenseHandleModifier_sensorLocalFrameName_hkDescription = {"The name of the handle to sense from, if any."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_sensorLocalFrameName_AttributesList[] = {
    {"hk.Description", &hkbSenseHandleModifier_sensorLocalFrameName_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_sensorLocalFrameName_Attributes = {hkbSenseHandleModifier_sensorLocalFrameName_AttributesList, 1};

static const hkRangeRealAttribute hkbSenseHandleModifier_minDistance_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbSenseHandleModifier_minDistance_hkDescription = {"The minimum distance between the sensor position and the sensed handle."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_minDistance_AttributesList[] = {
    {"hk.RangeReal", &hkbSenseHandleModifier_minDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbSenseHandleModifier_minDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_minDistance_Attributes = {hkbSenseHandleModifier_minDistance_AttributesList, 2};

static const hkRangeRealAttribute hkbSenseHandleModifier_maxDistance_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbSenseHandleModifier_maxDistance_hkDescription = {"The maximum distance between the sensing bone and the handle."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_maxDistance_AttributesList[] = {
    {"hk.RangeReal", &hkbSenseHandleModifier_maxDistance_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbSenseHandleModifier_maxDistance_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_maxDistance_Attributes = {hkbSenseHandleModifier_maxDistance_AttributesList, 2};

static const hkbRoleAttribute hkbSenseHandleModifier_distanceOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbSenseHandleModifier_distanceOut_hkDescription = {"The distance between the sensor and the sensed handle. This is only computed once when the handle is first sensed. If m_keepFirstSensedHandle is true, the distance will not be recomputed each frame."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_distanceOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSenseHandleModifier_distanceOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSenseHandleModifier_distanceOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_distanceOut_Attributes = {hkbSenseHandleModifier_distanceOut_AttributesList, 2};

static const hkDescriptionAttribute hkbSenseHandleModifier_collisionFilterInfo_hkDescription = {"The collision filter info used for sensing the rigid bodies."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_collisionFilterInfo_AttributesList[] = {
    {"hk.Description", &hkbSenseHandleModifier_collisionFilterInfo_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_collisionFilterInfo_Attributes = {hkbSenseHandleModifier_collisionFilterInfo_AttributesList, 1};

static const hkbRoleAttribute hkbSenseHandleModifier_sensorRagdollBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbSenseHandleModifier_sensorRagdollBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Sensor Bone Index", "Ragdoll Sensor Bone", "", false, false, false};
static const hkDescriptionAttribute hkbSenseHandleModifier_sensorRagdollBoneIndex_hkDescription = {"The ragdoll bone to be used for sensing.  You cannot specify both a ragdoll bone and an animation bone."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_sensorRagdollBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSenseHandleModifier_sensorRagdollBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbSenseHandleModifier_sensorRagdollBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbSenseHandleModifier_sensorRagdollBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_sensorRagdollBoneIndex_Attributes = {hkbSenseHandleModifier_sensorRagdollBoneIndex_AttributesList, 3};

static const hkbRoleAttribute hkbSenseHandleModifier_sensorAnimationBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbSenseHandleModifier_sensorAnimationBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Sensor Bone Index", "Animation Sensor Bone", "", false, false, false};
static const hkDescriptionAttribute hkbSenseHandleModifier_sensorAnimationBoneIndex_hkDescription = {"The animation bone to be used for sensing.  You cannot specify both a ragdoll bone and an animation bone."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_sensorAnimationBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSenseHandleModifier_sensorAnimationBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbSenseHandleModifier_sensorAnimationBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbSenseHandleModifier_sensorAnimationBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_sensorAnimationBoneIndex_Attributes = {hkbSenseHandleModifier_sensorAnimationBoneIndex_AttributesList, 3};

static const hkDescriptionAttribute hkbSenseHandleModifier_sensingMode_hkDescription = {"Where to look for a handle."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_sensingMode_AttributesList[] = {
    {"hk.Description", &hkbSenseHandleModifier_sensingMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_sensingMode_Attributes = {hkbSenseHandleModifier_sensingMode_AttributesList, 1};

static const hkDescriptionAttribute hkbSenseHandleModifier_extrapolateSensorPosition_hkDescription = {"Whether to extrapolate the sensing bone position using the rigid body velocity. This only works when using a ragdoll sensing bone."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_extrapolateSensorPosition_AttributesList[] = {
    {"hk.Description", &hkbSenseHandleModifier_extrapolateSensorPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_extrapolateSensorPosition_Attributes = {hkbSenseHandleModifier_extrapolateSensorPosition_AttributesList, 1};

static const hkDescriptionAttribute hkbSenseHandleModifier_keepFirstSensedHandle_hkDescription = {"If this is true, once one handle is found it is kept and no more handles are sensed.  The handle is re-evaluated each frame in case it is moving."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_keepFirstSensedHandle_AttributesList[] = {
    {"hk.Description", &hkbSenseHandleModifier_keepFirstSensedHandle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_keepFirstSensedHandle_Attributes = {hkbSenseHandleModifier_keepFirstSensedHandle_AttributesList, 1};

static const hkbRoleAttribute hkbSenseHandleModifier_foundHandleOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbSenseHandleModifier_foundHandleOut_hkDescription = {"Whether or not a handle was sensed."};
static const hkInternalCustomAttributes::Attribute hkbSenseHandleModifier_foundHandleOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbSenseHandleModifier_foundHandleOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbSenseHandleModifier_foundHandleOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSenseHandleModifier_foundHandleOut_Attributes = {hkbSenseHandleModifier_foundHandleOut_AttributesList, 2};

const hkInternalClassMember hkbSenseHandleModifier::Members[] = {
    {"handle", &hkbHandleClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSenseHandleModifier, m_handle), 0},
    {"sensorLocalOffset", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_sensorLocalOffset), &hkbSenseHandleModifier_sensorLocalOffset_Attributes},
    {"ranges", &hkbSenseHandleModifierRangeClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_ranges), &hkbSenseHandleModifier_ranges_Attributes},
    {"handleOut", &hkbHandleClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_handleOut), &hkbSenseHandleModifier_handleOut_Attributes},
    {"handleIn", &hkbHandleClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_handleIn), &hkbSenseHandleModifier_handleIn_Attributes},
    {"localFrameName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_localFrameName), &hkbSenseHandleModifier_localFrameName_Attributes},
    {"sensorLocalFrameName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_sensorLocalFrameName), &hkbSenseHandleModifier_sensorLocalFrameName_Attributes},
    {"minDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_minDistance), &hkbSenseHandleModifier_minDistance_Attributes},
    {"maxDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_maxDistance), &hkbSenseHandleModifier_maxDistance_Attributes},
    {"distanceOut", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_distanceOut), &hkbSenseHandleModifier_distanceOut_Attributes},
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_collisionFilterInfo), &hkbSenseHandleModifier_collisionFilterInfo_Attributes},
    {"sensorRagdollBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_sensorRagdollBoneIndex), &hkbSenseHandleModifier_sensorRagdollBoneIndex_Attributes},
    {"sensorAnimationBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_sensorAnimationBoneIndex), &hkbSenseHandleModifier_sensorAnimationBoneIndex_Attributes},
    {"sensingMode", 0, hkbSenseHandleModifierSensingModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_sensingMode), &hkbSenseHandleModifier_sensingMode_Attributes},
    {"extrapolateSensorPosition", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_extrapolateSensorPosition), &hkbSenseHandleModifier_extrapolateSensorPosition_Attributes},
    {"keepFirstSensedHandle", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_keepFirstSensedHandle), &hkbSenseHandleModifier_keepFirstSensedHandle_Attributes},
    {"foundHandleOut", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSenseHandleModifier, m_foundHandleOut), &hkbSenseHandleModifier_foundHandleOut_Attributes},
    {"timeSinceLastModify", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSenseHandleModifier, m_timeSinceLastModify), 0},
    {"rangeIndexForEventToSendNextUpdate", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbSenseHandleModifier, m_rangeIndexForEventToSendNextUpdate), 0},
};

namespace {
struct hkbSenseHandleModifier_DefaultStruct {
    int s_defaultOffsets[19];
    float m_sensorLocalOffset[4];
    float m_maxDistance;
    short m_sensorRagdollBoneIndex;
    short m_sensorAnimationBoneIndex;
    signed char m_sensingMode;
};
const hkbSenseHandleModifier_DefaultStruct hkbSenseHandleModifier_Default = {
    {
        -1, HK_OFFSET_OF(hkbSenseHandleModifier_DefaultStruct, m_sensorLocalOffset), -1, -1, -1, -1, -1, -2,
        HK_OFFSET_OF(hkbSenseHandleModifier_DefaultStruct, m_maxDistance), -2, -2,
        HK_OFFSET_OF(hkbSenseHandleModifier_DefaultStruct, m_sensorRagdollBoneIndex),
        HK_OFFSET_OF(hkbSenseHandleModifier_DefaultStruct, m_sensorAnimationBoneIndex),
        HK_OFFSET_OF(hkbSenseHandleModifier_DefaultStruct, m_sensingMode), -2, -2, -2, -1, -1
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    1.0f,
    -1,
    -1,
    0,
};
}  // namespace

const hkClass hkbSenseHandleModifierClass(
    "hkbSenseHandleModifier",
    &hkbModifierClass,
    sizeof(hkbSenseHandleModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbSenseHandleModifierEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbSenseHandleModifier::Members),
    19,
    &hkbSenseHandleModifier_Default,
    0,
    0,
    2);

const hkClass &hkbSenseHandleModifier::staticClass() {
    return hkbSenseHandleModifierClass;
}

static void finishLoadedObjecthkbSenseHandleModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSenseHandleModifier(f);
}

static void cleanupLoadedObjecthkbSenseHandleModifier(void *p) {
    static_cast<hkbSenseHandleModifier *>(p)->~hkbSenseHandleModifier();
}

static const void *getVtablehkbSenseHandleModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSenseHandleModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSenseHandleModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbSenseHandleModifierTypeInfo(
    "hkbSenseHandleModifier",
    "!hkbSenseHandleModifier",
    finishLoadedObjecthkbSenseHandleModifier,
    cleanupLoadedObjecthkbSenseHandleModifier,
    getVtablehkbSenseHandleModifier(),
    sizeof(hkbSenseHandleModifier));
