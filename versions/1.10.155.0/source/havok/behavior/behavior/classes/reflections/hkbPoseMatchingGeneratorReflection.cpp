#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggenerator.h"

extern const hkClass hkbPoseMatchingGeneratorClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClassEnum *hkbPoseMatchingGeneratorModeEnum;
extern const hkClass hkbBlenderGeneratorClass;
extern const hkTypeInfo hkbPoseMatchingGeneratorTypeInfo;

static const hkInternalClassEnumItem hkbPoseMatchingGeneratorModeEnumItems[] = {
    {0, "MODE_MATCH"},
    {1, "MODE_PLAY"},
};

static const hkInternalClassEnum hkbPoseMatchingGeneratorEnums[] = {
    {"Mode", hkbPoseMatchingGeneratorModeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbPoseMatchingGeneratorModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbPoseMatchingGeneratorEnums[0]);

static const hkDescriptionAttribute hkbPoseMatchingGenerator_worldFromModelRotation_hkDescription = {"The rotation of the frame of reference used for pose matching."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_worldFromModelRotation_AttributesList[] = {
    {"hk.Description", &hkbPoseMatchingGenerator_worldFromModelRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_worldFromModelRotation_Attributes = {hkbPoseMatchingGenerator_worldFromModelRotation_AttributesList, 1};

static const hkRangeRealAttribute hkbPoseMatchingGenerator_blendSpeed_hkRangeReal(0.0001f, 1000.0f, 0.0001f, 10.0f);
static const hkDescriptionAttribute hkbPoseMatchingGenerator_blendSpeed_hkDescription = {"The speed at which to blend in and out the blend weights, in weight units per second, when the best match changes."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_blendSpeed_AttributesList[] = {
    {"hk.RangeReal", &hkbPoseMatchingGenerator_blendSpeed_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_blendSpeed_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_blendSpeed_Attributes = {hkbPoseMatchingGenerator_blendSpeed_AttributesList, 2};

static const hkRangeRealAttribute hkbPoseMatchingGenerator_minSpeedToSwitch_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbPoseMatchingGenerator_minSpeedToSwitch_hkDescription = {"The pelvis speed must be above this to switch poses."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_minSpeedToSwitch_AttributesList[] = {
    {"hk.RangeReal", &hkbPoseMatchingGenerator_minSpeedToSwitch_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_minSpeedToSwitch_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_minSpeedToSwitch_Attributes = {hkbPoseMatchingGenerator_minSpeedToSwitch_AttributesList, 2};

static const hkRangeRealAttribute hkbPoseMatchingGenerator_minSwitchTimeNoError_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbPoseMatchingGenerator_minSwitchTimeNoError_hkDescription = {"The minimum time between switching matches when the matching error is 0. In order to avoid too much oscillating back and forth between matches, we introduce some hysteresis.  We only allow a switch to a new match after a minimum amount of time has passed without a better match being found. The time bound is a linear function of the error."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_minSwitchTimeNoError_AttributesList[] = {
    {"hk.RangeReal", &hkbPoseMatchingGenerator_minSwitchTimeNoError_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_minSwitchTimeNoError_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_minSwitchTimeNoError_Attributes = {hkbPoseMatchingGenerator_minSwitchTimeNoError_AttributesList, 2};

static const hkRangeRealAttribute hkbPoseMatchingGenerator_minSwitchTimeFullError_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbPoseMatchingGenerator_minSwitchTimeFullError_hkDescription = {"The minimum time between switching matches when the matching error is 1."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_minSwitchTimeFullError_AttributesList[] = {
    {"hk.RangeReal", &hkbPoseMatchingGenerator_minSwitchTimeFullError_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_minSwitchTimeFullError_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_minSwitchTimeFullError_Attributes = {hkbPoseMatchingGenerator_minSwitchTimeFullError_AttributesList, 2};

static const hkbRoleAttribute hkbPoseMatchingGenerator_startPlayingEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbPoseMatchingGenerator_startPlayingEventId_hkDescription = {"When this event is received, the mode is changed from matching to playing."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_startPlayingEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbPoseMatchingGenerator_startPlayingEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_startPlayingEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_startPlayingEventId_Attributes = {hkbPoseMatchingGenerator_startPlayingEventId_AttributesList, 2};

static const hkbRoleAttribute hkbPoseMatchingGenerator_startMatchingEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbPoseMatchingGenerator_startMatchingEventId_hkDescription = {"When this event is received, the mode is changed from playing to matching."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_startMatchingEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbPoseMatchingGenerator_startMatchingEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_startMatchingEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_startMatchingEventId_Attributes = {hkbPoseMatchingGenerator_startMatchingEventId_AttributesList, 2};

static const hkbRoleAttribute hkbPoseMatchingGenerator_rootBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbPoseMatchingGenerator_rootBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbPoseMatchingGenerator_rootBoneIndex_hkDescription = {"The root bone used for pose matching.  Pose matching uses three bone from the ragdoll skeleton which are assumed to be representative of the pose.  The L-shaped skeleton between these three bones is matched to determine similar poses."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_rootBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbPoseMatchingGenerator_rootBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbPoseMatchingGenerator_rootBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_rootBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_rootBoneIndex_Attributes = {hkbPoseMatchingGenerator_rootBoneIndex_AttributesList, 3};

static const hkbRoleAttribute hkbPoseMatchingGenerator_otherBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbPoseMatchingGenerator_otherBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Other Bone Index 1", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbPoseMatchingGenerator_otherBoneIndex_hkDescription = {"A second bone used for pose matching."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_otherBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbPoseMatchingGenerator_otherBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbPoseMatchingGenerator_otherBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_otherBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_otherBoneIndex_Attributes = {hkbPoseMatchingGenerator_otherBoneIndex_AttributesList, 3};

static const hkbRoleAttribute hkbPoseMatchingGenerator_anotherBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbPoseMatchingGenerator_anotherBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Other Bone Index 2", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbPoseMatchingGenerator_anotherBoneIndex_hkDescription = {"A third bone used for pose matching."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_anotherBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbPoseMatchingGenerator_anotherBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbPoseMatchingGenerator_anotherBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_anotherBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_anotherBoneIndex_Attributes = {hkbPoseMatchingGenerator_anotherBoneIndex_AttributesList, 3};

static const hkbRoleAttribute hkbPoseMatchingGenerator_pelvisIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbPoseMatchingGenerator_pelvisIndex_hkUi = {true, true, hkUiAttribute::NONE, "Velocity Bone Index", "Velocity Bone", "", false, false, false};
static const hkDescriptionAttribute hkbPoseMatchingGenerator_pelvisIndex_hkDescription = {"The pelvis bone that is used to measure the speed of the character."};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_pelvisIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbPoseMatchingGenerator_pelvisIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbPoseMatchingGenerator_pelvisIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbPoseMatchingGenerator_pelvisIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_pelvisIndex_Attributes = {hkbPoseMatchingGenerator_pelvisIndex_AttributesList, 3};

static const hkbRoleAttribute hkbPoseMatchingGenerator_mode_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbPoseMatchingGenerator_mode_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbPoseMatchingGenerator_mode_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbPoseMatchingGenerator_mode_Attributes = {hkbPoseMatchingGenerator_mode_AttributesList, 1};

const hkInternalClassMember hkbPoseMatchingGenerator::Members[] = {
    {"worldFromModelRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_worldFromModelRotation), &hkbPoseMatchingGenerator_worldFromModelRotation_Attributes},
    {"blendSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_blendSpeed), &hkbPoseMatchingGenerator_blendSpeed_Attributes},
    {"minSpeedToSwitch", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_minSpeedToSwitch), &hkbPoseMatchingGenerator_minSpeedToSwitch_Attributes},
    {"minSwitchTimeNoError", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_minSwitchTimeNoError), &hkbPoseMatchingGenerator_minSwitchTimeNoError_Attributes},
    {"minSwitchTimeFullError", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_minSwitchTimeFullError), &hkbPoseMatchingGenerator_minSwitchTimeFullError_Attributes},
    {"startPlayingEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_startPlayingEventId), &hkbPoseMatchingGenerator_startPlayingEventId_Attributes},
    {"startMatchingEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_startMatchingEventId), &hkbPoseMatchingGenerator_startMatchingEventId_Attributes},
    {"rootBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_rootBoneIndex), &hkbPoseMatchingGenerator_rootBoneIndex_Attributes},
    {"otherBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_otherBoneIndex), &hkbPoseMatchingGenerator_otherBoneIndex_Attributes},
    {"anotherBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_anotherBoneIndex), &hkbPoseMatchingGenerator_anotherBoneIndex_Attributes},
    {"pelvisIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_pelvisIndex), &hkbPoseMatchingGenerator_pelvisIndex_Attributes},
    {"mode", 0, hkbPoseMatchingGeneratorModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_mode), &hkbPoseMatchingGenerator_mode_Attributes},
    {"currentMatch", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_currentMatch), 0},
    {"bestMatch", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_bestMatch), 0},
    {"timeSinceBetterMatch", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_timeSinceBetterMatch), 0},
    {"error", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_error), 0},
    {"resetCurrentMatchLocalTime", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_resetCurrentMatchLocalTime), 0},
    {"poseMatchingUtility", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbPoseMatchingGenerator, m_poseMatchingUtility), 0},
};

namespace {
struct hkbPoseMatchingGenerator_DefaultStruct {
    int s_defaultOffsets[18];
    float m_worldFromModelRotation[4];
    float m_blendSpeed;
    float m_minSpeedToSwitch;
    float m_minSwitchTimeNoError;
    int m_startPlayingEventId;
    int m_startMatchingEventId;
    short m_rootBoneIndex;
    short m_otherBoneIndex;
    short m_anotherBoneIndex;
    short m_pelvisIndex;
    signed char m_mode;
};
const hkbPoseMatchingGenerator_DefaultStruct hkbPoseMatchingGenerator_Default = {
    {
        HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct, m_worldFromModelRotation),
        HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct, m_blendSpeed), HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct,
        m_minSpeedToSwitch), HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct, m_minSwitchTimeNoError), -2,
        HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct, m_startPlayingEventId),
        HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct, m_startMatchingEventId),
        HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct, m_rootBoneIndex), HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct,
        m_otherBoneIndex), HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct, m_anotherBoneIndex),
        HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct, m_pelvisIndex), HK_OFFSET_OF(hkbPoseMatchingGenerator_DefaultStruct,
        m_mode), -1, -1, -1, -1, -1, -1
    },
    {0.0f, 0.0f, 0.0f, 1.0f},
    1.0f,
    0.2f,
    0.2f,
    -1,
    -1,
    -1,
    -1,
    -1,
    -1,
    0,
};
}  // namespace

const hkClass hkbPoseMatchingGeneratorClass(
    "hkbPoseMatchingGenerator",
    &hkbBlenderGeneratorClass,
    sizeof(hkbPoseMatchingGenerator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbPoseMatchingGeneratorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbPoseMatchingGenerator::Members),
    18,
    &hkbPoseMatchingGenerator_Default,
    0,
    0,
    2);

const hkClass &hkbPoseMatchingGenerator::staticClass() {
    return hkbPoseMatchingGeneratorClass;
}

static void finishLoadedObjecthkbPoseMatchingGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbPoseMatchingGenerator(f);
}

static void cleanupLoadedObjecthkbPoseMatchingGenerator(void *p) {
    static_cast<hkbPoseMatchingGenerator *>(p)->~hkbPoseMatchingGenerator();
}

static const void *getVtablehkbPoseMatchingGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbPoseMatchingGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbPoseMatchingGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbPoseMatchingGeneratorTypeInfo(
    "hkbPoseMatchingGenerator",
    "!hkbPoseMatchingGenerator",
    finishLoadedObjecthkbPoseMatchingGenerator,
    cleanupLoadedObjecthkbPoseMatchingGenerator,
    getVtablehkbPoseMatchingGenerator(),
    sizeof(hkbPoseMatchingGenerator));
