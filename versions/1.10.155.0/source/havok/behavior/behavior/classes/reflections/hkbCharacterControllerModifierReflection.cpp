#include "havok/behavior/behavior/modifier/charactercontroller/hkbcharactercontrollermodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbCharacterControllerModifierControlDataClass;
extern const hkClass hkbCharacterControllerModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *hkbCharacterControllerModifierInitialVelocityCoordinatesEnum;
extern const hkClassEnum *hkbCharacterControllerModifierMotionModeEnum;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbCharacterControllerModifierTypeInfo;
extern const hkClass hkRangeRealAttributeClass;
extern const hkTypeInfo hkbCharacterControllerModifierControlDataTypeInfo;

static const hkInternalClassEnumItem hkbCharacterControllerModifierInitialVelocityCoordinatesEnumItems[] = {
    {0, "INITIAL_VELOCITY_IN_WORLD_COORDINATES"},
    {1, "INITIAL_VELOCITY_IN_MODEL_COORDINATES"},
};

static const hkInternalClassEnumItem hkbCharacterControllerModifierMotionModeEnumItems[] = {
    {0, "MOTION_MODE_FOLLOW_ANIMATION"},
    {1, "MOTION_MODE_DYNAMIC"},
};

static const hkInternalClassEnum hkbCharacterControllerModifierEnums[] = {
    {"InitialVelocityCoordinates", hkbCharacterControllerModifierInitialVelocityCoordinatesEnumItems, 2, 0, 0},
    {"MotionMode", hkbCharacterControllerModifierMotionModeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbCharacterControllerModifierInitialVelocityCoordinatesEnum = reinterpret_cast<const hkClassEnum *>(&hkbCharacterControllerModifierEnums[0]);
const hkClassEnum *hkbCharacterControllerModifierMotionModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbCharacterControllerModifierEnums[1]);

static const hkDescriptionAttribute hkbCharacterControllerModifier_controlData_hkDescription = {"The controls data can be used to provide a soft connection between the world from model and the character controller."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifier_controlData_AttributesList[] = {
    {"hk.Description", &hkbCharacterControllerModifier_controlData_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifier_controlData_Attributes = {hkbCharacterControllerModifier_controlData_AttributesList, 1};

static const hkDescriptionAttribute hkbCharacterControllerModifier_initialVelocity_hkDescription = {"If m_setInitialVelocity is true, the velocity of the character controller is set to m_initialVelocity on the first frame that that this modifier is active.  If m_motionMode is MOTION_MODE_FOLLOW_ANIMATION then m_motionMode is ignored."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifier_initialVelocity_AttributesList[] = {
    {"hk.Description", &hkbCharacterControllerModifier_initialVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifier_initialVelocity_Attributes = {hkbCharacterControllerModifier_initialVelocity_AttributesList, 1};

static const hkDescriptionAttribute hkbCharacterControllerModifier_initialVelocityCoordinates_hkDescription = {"Whether m_initialVelocity is in world space or model space."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifier_initialVelocityCoordinates_AttributesList[] = {
    {"hk.Description", &hkbCharacterControllerModifier_initialVelocityCoordinates_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifier_initialVelocityCoordinates_Attributes = {hkbCharacterControllerModifier_initialVelocityCoordinates_AttributesList, 1};

static const hkDescriptionAttribute hkbCharacterControllerModifier_motionMode_hkDescription = {"If this is set to MOTION_MODE_FOLLOW_ANIMATION then the character controller will follow the motion extracted from the animation. If it is set to MOTION_MODE_DYNAMIC then it preserves its momentum."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifier_motionMode_AttributesList[] = {
    {"hk.Description", &hkbCharacterControllerModifier_motionMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifier_motionMode_Attributes = {hkbCharacterControllerModifier_motionMode_AttributesList, 1};

static const hkDescriptionAttribute hkbCharacterControllerModifier_forceDownwardMomentum_hkDescription = {"When this is set to true in conjunction with m_motionMode set to MOTION_MODE_FOLLOW_ANIMATION, whenever the character controller has a downward velocity it is maintained, ignoring the vertical component of the motion extracted from the animation.  This allows the character to fall through the air and reduces the launch effect when running off the top of a hill, all while allowing the horizontal motion to come from the animation."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifier_forceDownwardMomentum_AttributesList[] = {
    {"hk.Description", &hkbCharacterControllerModifier_forceDownwardMomentum_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifier_forceDownwardMomentum_Attributes = {hkbCharacterControllerModifier_forceDownwardMomentum_AttributesList, 1};

static const hkDescriptionAttribute hkbCharacterControllerModifier_applyGravity_hkDescription = {"If this is true, gravity will be applied when the character controller is not touching the ground."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifier_applyGravity_AttributesList[] = {
    {"hk.Description", &hkbCharacterControllerModifier_applyGravity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifier_applyGravity_Attributes = {hkbCharacterControllerModifier_applyGravity_AttributesList, 1};

static const hkDescriptionAttribute hkbCharacterControllerModifier_setInitialVelocity_hkDescription = {"Whether to set the velocity of the character controller to m_initialVelocity on the first frame.  This on only applied if m_motionMode is MOTION_MODE_DYNAMIC."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifier_setInitialVelocity_AttributesList[] = {
    {"hk.Description", &hkbCharacterControllerModifier_setInitialVelocity_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifier_setInitialVelocity_Attributes = {hkbCharacterControllerModifier_setInitialVelocity_AttributesList, 1};

static const hkbRoleAttribute hkbCharacterControllerModifier_isTouchingGround_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCharacterControllerModifier_isTouchingGround_hkDescription = {"Whether or not character controller is touching the ground."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifier_isTouchingGround_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCharacterControllerModifier_isTouchingGround_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCharacterControllerModifier_isTouchingGround_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifier_isTouchingGround_Attributes = {hkbCharacterControllerModifier_isTouchingGround_AttributesList, 2};

const hkInternalClassMember hkbCharacterControllerModifier::Members[] = {
    {"controlData", &hkbCharacterControllerModifierControlDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifier, m_controlData), &hkbCharacterControllerModifier_controlData_Attributes},
    {"initialVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifier, m_initialVelocity), &hkbCharacterControllerModifier_initialVelocity_Attributes},
    {"initialVelocityCoordinates", 0, hkbCharacterControllerModifierInitialVelocityCoordinatesEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifier, m_initialVelocityCoordinates), &hkbCharacterControllerModifier_initialVelocityCoordinates_Attributes},
    {"motionMode", 0, hkbCharacterControllerModifierMotionModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifier, m_motionMode), &hkbCharacterControllerModifier_motionMode_Attributes},
    {"forceDownwardMomentum", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifier, m_forceDownwardMomentum), &hkbCharacterControllerModifier_forceDownwardMomentum_Attributes},
    {"applyGravity", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifier, m_applyGravity), &hkbCharacterControllerModifier_applyGravity_Attributes},
    {"setInitialVelocity", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifier, m_setInitialVelocity), &hkbCharacterControllerModifier_setInitialVelocity_Attributes},
    {"isTouchingGround", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifier, m_isTouchingGround), &hkbCharacterControllerModifier_isTouchingGround_Attributes},
    {"gravity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacterControllerModifier, m_gravity), 0},
    {"isInitialVelocityAdded", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacterControllerModifier, m_isInitialVelocityAdded), 0},
};

namespace {
struct hkbCharacterControllerModifier_DefaultStruct {
    int s_defaultOffsets[10];
    float m_initialVelocity[4];
    signed char m_motionMode;
    signed char m_forceDownwardMomentum;
    signed char m_applyGravity;
    signed char m_isTouchingGround;
};
const hkbCharacterControllerModifier_DefaultStruct hkbCharacterControllerModifier_Default = {
    {
        -1, HK_OFFSET_OF(hkbCharacterControllerModifier_DefaultStruct, m_initialVelocity), -1,
        HK_OFFSET_OF(hkbCharacterControllerModifier_DefaultStruct, m_motionMode),
        HK_OFFSET_OF(hkbCharacterControllerModifier_DefaultStruct, m_forceDownwardMomentum),
        HK_OFFSET_OF(hkbCharacterControllerModifier_DefaultStruct, m_applyGravity), -2,
        HK_OFFSET_OF(hkbCharacterControllerModifier_DefaultStruct, m_isTouchingGround), -1, -1
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    0,
    1,
    1,
    1,
};
}  // namespace

const hkClass hkbCharacterControllerModifierClass(
    "hkbCharacterControllerModifier",
    &hkbModifierClass,
    sizeof(hkbCharacterControllerModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbCharacterControllerModifierEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbCharacterControllerModifier::Members),
    10,
    &hkbCharacterControllerModifier_Default,
    0,
    0,
    1);

const hkClass &hkbCharacterControllerModifier::staticClass() {
    return hkbCharacterControllerModifierClass;
}

static void finishLoadedObjecthkbCharacterControllerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterControllerModifier(f);
}

static void cleanupLoadedObjecthkbCharacterControllerModifier(void *p) {
    static_cast<hkbCharacterControllerModifier *>(p)->~hkbCharacterControllerModifier();
}

static const void *getVtablehkbCharacterControllerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterControllerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterControllerModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterControllerModifierTypeInfo(
    "hkbCharacterControllerModifier",
    "!hkbCharacterControllerModifier",
    finishLoadedObjecthkbCharacterControllerModifier,
    cleanupLoadedObjecthkbCharacterControllerModifier,
    getVtablehkbCharacterControllerModifier(),
    sizeof(hkbCharacterControllerModifier));

static const hkRangeRealAttribute hkbCharacterControllerModifierControlData_verticalGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbCharacterControllerModifierControlData_verticalGain_hkDescription = {"The gain used to decide how to move the world-from-model transform towards the character controller in the vertical direction."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifierControlData_verticalGain_AttributesList[] = {
    {"hk.RangeReal", &hkbCharacterControllerModifierControlData_verticalGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbCharacterControllerModifierControlData_verticalGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifierControlData_verticalGain_Attributes = {hkbCharacterControllerModifierControlData_verticalGain_AttributesList, 2};

static const hkRangeRealAttribute hkbCharacterControllerModifierControlData_horizontalCatchUpGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbCharacterControllerModifierControlData_horizontalCatchUpGain_hkDescription = {"When going up stairs the character controller may lose velocity due to collisions with the steps. This gain is used to decide how much of that loss should be taken into account while computing the character controller velocity."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifierControlData_horizontalCatchUpGain_AttributesList[] = {
    {"hk.RangeReal", &hkbCharacterControllerModifierControlData_horizontalCatchUpGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbCharacterControllerModifierControlData_horizontalCatchUpGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifierControlData_horizontalCatchUpGain_Attributes = {hkbCharacterControllerModifierControlData_horizontalCatchUpGain_AttributesList, 2};

static const hkRangeRealAttribute hkbCharacterControllerModifierControlData_maxVerticalSeparation_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbCharacterControllerModifierControlData_maxVerticalSeparation_hkDescription = {"The maximum distance between the world-from-model transform and the character controller in the vertical direction."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifierControlData_maxVerticalSeparation_AttributesList[] = {
    {"hk.RangeReal", &hkbCharacterControllerModifierControlData_maxVerticalSeparation_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbCharacterControllerModifierControlData_maxVerticalSeparation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifierControlData_maxVerticalSeparation_Attributes = {hkbCharacterControllerModifierControlData_maxVerticalSeparation_AttributesList, 2};

static const hkRangeRealAttribute hkbCharacterControllerModifierControlData_maxHorizontalSeparation_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbCharacterControllerModifierControlData_maxHorizontalSeparation_hkDescription = {"The maximum distance between the actual character controller position due to loss in velocity and the expected character controller position in the horizontal direction."};
static const hkInternalCustomAttributes::Attribute hkbCharacterControllerModifierControlData_maxHorizontalSeparation_AttributesList[] = {
    {"hk.RangeReal", &hkbCharacterControllerModifierControlData_maxHorizontalSeparation_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbCharacterControllerModifierControlData_maxHorizontalSeparation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCharacterControllerModifierControlData_maxHorizontalSeparation_Attributes = {hkbCharacterControllerModifierControlData_maxHorizontalSeparation_AttributesList, 2};

static const hkInternalClassMember hkbCharacterControllerModifierControlDataClass_Members[] = {
    {"verticalGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifierControlData, m_verticalGain), &hkbCharacterControllerModifierControlData_verticalGain_Attributes},
    {"horizontalCatchUpGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifierControlData, m_horizontalCatchUpGain), &hkbCharacterControllerModifierControlData_horizontalCatchUpGain_Attributes},
    {"maxVerticalSeparation", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifierControlData, m_maxVerticalSeparation), &hkbCharacterControllerModifierControlData_maxVerticalSeparation_Attributes},
    {"maxHorizontalSeparation", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerModifierControlData, m_maxHorizontalSeparation), &hkbCharacterControllerModifierControlData_maxHorizontalSeparation_Attributes},
};

namespace {
struct hkbCharacterControllerModifierControlData_DefaultStruct {
    int s_defaultOffsets[4];
    float m_verticalGain;
    float m_horizontalCatchUpGain;
};
const hkbCharacterControllerModifierControlData_DefaultStruct hkbCharacterControllerModifierControlData_Default = {
    {
        HK_OFFSET_OF(hkbCharacterControllerModifierControlData_DefaultStruct, m_verticalGain),
        HK_OFFSET_OF(hkbCharacterControllerModifierControlData_DefaultStruct, m_horizontalCatchUpGain), -2, -2
    },
    1.0f,
    1.0f,
};
}  // namespace

const hkClass hkbCharacterControllerModifierControlDataClass(
    "hkbCharacterControllerModifierControlData",
    0,
    sizeof(hkbCharacterControllerModifierControlData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterControllerModifierControlDataClass_Members),
    4,
    &hkbCharacterControllerModifierControlData_Default,
    0,
    0,
    0);

const hkClass &hkbCharacterControllerModifierControlData::staticClass() {
    return hkbCharacterControllerModifierControlDataClass;
}

static void finishLoadedObjecthkbCharacterControllerModifierControlData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterControllerModifierControlData(f);
}

static void cleanupLoadedObjecthkbCharacterControllerModifierControlData(void *p) {
    static_cast<hkbCharacterControllerModifierControlData *>(p)->~hkbCharacterControllerModifierControlData();
}

const hkTypeInfo hkbCharacterControllerModifierControlDataTypeInfo(
    "hkbCharacterControllerModifierControlData",
    "!hkbCharacterControllerModifierControlData",
    finishLoadedObjecthkbCharacterControllerModifierControlData,
    cleanupLoadedObjecthkbCharacterControllerModifierControlData,
    0,
    sizeof(hkbCharacterControllerModifierControlData));
