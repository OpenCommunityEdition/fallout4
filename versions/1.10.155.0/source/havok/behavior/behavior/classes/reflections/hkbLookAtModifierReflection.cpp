#include "havok/behavior/behavior/modifier/lookat/hkblookatmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbLookAtModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbLookAtModifierTypeInfo;

static const hkDescriptionAttribute hkbLookAtModifier_targetWS_hkDescription = {"The position in the world that is being looked at. This is used only when m_target is not attached to any variable."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_targetWS_AttributesList[] = {
    {"hk.Description", &hkbLookAtModifier_targetWS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_targetWS_Attributes = {hkbLookAtModifier_targetWS_AttributesList, 1};

static const hkbRoleAttribute hkbLookAtModifier_headForwardLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbLookAtModifier_headForwardLS_hkDescription = {"The forward direction of the head, in the coordinate system of the head."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_headForwardLS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLookAtModifier_headForwardLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbLookAtModifier_headForwardLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_headForwardLS_Attributes = {hkbLookAtModifier_headForwardLS_AttributesList, 2};

static const hkbRoleAttribute hkbLookAtModifier_neckForwardLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbLookAtModifier_neckForwardLS_hkDescription = {"The forward direction of the neck, in the coordinate system of the neck."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_neckForwardLS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLookAtModifier_neckForwardLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbLookAtModifier_neckForwardLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_neckForwardLS_Attributes = {hkbLookAtModifier_neckForwardLS_AttributesList, 2};

static const hkbRoleAttribute hkbLookAtModifier_neckRightLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbLookAtModifier_neckRightLS_hkDescription = {"The rightward direction of the neck, in the coordinate system of the neck."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_neckRightLS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLookAtModifier_neckRightLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbLookAtModifier_neckRightLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_neckRightLS_Attributes = {hkbLookAtModifier_neckRightLS_AttributesList, 2};

static const hkDescriptionAttribute hkbLookAtModifier_eyePositionHS_hkDescription = {"The eye position in the coordinates of the head."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_eyePositionHS_AttributesList[] = {
    {"hk.Description", &hkbLookAtModifier_eyePositionHS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_eyePositionHS_Attributes = {hkbLookAtModifier_eyePositionHS_AttributesList, 1};

static const hkRangeRealAttribute hkbLookAtModifier_newTargetGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbLookAtModifier_newTargetGain_hkDescription = {"Gain used to smooth out the motion when a new target is selected."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_newTargetGain_AttributesList[] = {
    {"hk.RangeReal", &hkbLookAtModifier_newTargetGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbLookAtModifier_newTargetGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_newTargetGain_Attributes = {hkbLookAtModifier_newTargetGain_AttributesList, 2};

static const hkRangeRealAttribute hkbLookAtModifier_onGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbLookAtModifier_onGain_hkDescription = {"Gain used to smooth out the motion when the character starts looking at a target."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_onGain_AttributesList[] = {
    {"hk.RangeReal", &hkbLookAtModifier_onGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbLookAtModifier_onGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_onGain_Attributes = {hkbLookAtModifier_onGain_AttributesList, 2};

static const hkRangeRealAttribute hkbLookAtModifier_offGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbLookAtModifier_offGain_hkDescription = {"Gain used to smooth out the motion when the character stops looking at a target."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_offGain_AttributesList[] = {
    {"hk.RangeReal", &hkbLookAtModifier_offGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbLookAtModifier_offGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_offGain_Attributes = {hkbLookAtModifier_offGain_AttributesList, 2};

static const hkRangeRealAttribute hkbLookAtModifier_limitAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbLookAtModifier_limitAngleDegrees_hkDescription = {"The forward vector of the head is limited by a cone having this angle, in degrees, between its center and its side."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_limitAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbLookAtModifier_limitAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbLookAtModifier_limitAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_limitAngleDegrees_Attributes = {hkbLookAtModifier_limitAngleDegrees_AttributesList, 2};

static const hkDescriptionAttribute hkbLookAtModifier_limitAngleLeft_hkDescription = {"The maximum angle to look left"};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_limitAngleLeft_AttributesList[] = {
    {"hk.Description", &hkbLookAtModifier_limitAngleLeft_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_limitAngleLeft_Attributes = {hkbLookAtModifier_limitAngleLeft_AttributesList, 1};

static const hkDescriptionAttribute hkbLookAtModifier_limitAngleRight_hkDescription = {"The maximum angle to look right"};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_limitAngleRight_AttributesList[] = {
    {"hk.Description", &hkbLookAtModifier_limitAngleRight_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_limitAngleRight_Attributes = {hkbLookAtModifier_limitAngleRight_AttributesList, 1};

static const hkDescriptionAttribute hkbLookAtModifier_limitAngleUp_hkDescription = {"The maximum angle to look up"};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_limitAngleUp_AttributesList[] = {
    {"hk.Description", &hkbLookAtModifier_limitAngleUp_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_limitAngleUp_Attributes = {hkbLookAtModifier_limitAngleUp_AttributesList, 1};

static const hkDescriptionAttribute hkbLookAtModifier_limitAngleDown_hkDescription = {"The maximum angle to look up"};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_limitAngleDown_AttributesList[] = {
    {"hk.Description", &hkbLookAtModifier_limitAngleDown_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_limitAngleDown_Attributes = {hkbLookAtModifier_limitAngleDown_AttributesList, 1};

static const hkbRoleAttribute hkbLookAtModifier_headIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbLookAtModifier_headIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Look At Bones", "", false, false, false};
static const hkDescriptionAttribute hkbLookAtModifier_headIndex_hkDescription = {"The head bone."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_headIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLookAtModifier_headIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbLookAtModifier_headIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbLookAtModifier_headIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_headIndex_Attributes = {hkbLookAtModifier_headIndex_AttributesList, 3};

static const hkbRoleAttribute hkbLookAtModifier_neckIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbLookAtModifier_neckIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Look At Bones", "", false, false, false};
static const hkDescriptionAttribute hkbLookAtModifier_neckIndex_hkDescription = {"The neck bone."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_neckIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLookAtModifier_neckIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbLookAtModifier_neckIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbLookAtModifier_neckIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_neckIndex_Attributes = {hkbLookAtModifier_neckIndex_AttributesList, 3};

static const hkDescriptionAttribute hkbLookAtModifier_isOn_hkDescription = {"Use this to turn on and off the IK"};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_isOn_AttributesList[] = {
    {"hk.Description", &hkbLookAtModifier_isOn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_isOn_Attributes = {hkbLookAtModifier_isOn_AttributesList, 1};

static const hkDescriptionAttribute hkbLookAtModifier_individualLimitsOn_hkDescription = {"Use this to enable individual limits"};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_individualLimitsOn_AttributesList[] = {
    {"hk.Description", &hkbLookAtModifier_individualLimitsOn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_individualLimitsOn_Attributes = {hkbLookAtModifier_individualLimitsOn_AttributesList, 1};

static const hkbRoleAttribute hkbLookAtModifier_isTargetInsideLimitCone_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbLookAtModifier_isTargetInsideLimitCone_hkDescription = {"Whether the target point was found to be inside the target cone. This also becomes false if IK is not run at all because it is turned off or the target is behind the character."};
static const hkInternalCustomAttributes::Attribute hkbLookAtModifier_isTargetInsideLimitCone_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbLookAtModifier_isTargetInsideLimitCone_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbLookAtModifier_isTargetInsideLimitCone_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbLookAtModifier_isTargetInsideLimitCone_Attributes = {hkbLookAtModifier_isTargetInsideLimitCone_AttributesList, 2};

const hkInternalClassMember hkbLookAtModifier::Members[] = {
    {"targetWS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_targetWS), &hkbLookAtModifier_targetWS_Attributes},
    {"headForwardLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_headForwardLS), &hkbLookAtModifier_headForwardLS_Attributes},
    {"neckForwardLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_neckForwardLS), &hkbLookAtModifier_neckForwardLS_Attributes},
    {"neckRightLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_neckRightLS), &hkbLookAtModifier_neckRightLS_Attributes},
    {"eyePositionHS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_eyePositionHS), &hkbLookAtModifier_eyePositionHS_Attributes},
    {"newTargetGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_newTargetGain), &hkbLookAtModifier_newTargetGain_Attributes},
    {"onGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_onGain), &hkbLookAtModifier_onGain_Attributes},
    {"offGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_offGain), &hkbLookAtModifier_offGain_Attributes},
    {"limitAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_limitAngleDegrees), &hkbLookAtModifier_limitAngleDegrees_Attributes},
    {"limitAngleLeft", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_limitAngleLeft), &hkbLookAtModifier_limitAngleLeft_Attributes},
    {"limitAngleRight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_limitAngleRight), &hkbLookAtModifier_limitAngleRight_Attributes},
    {"limitAngleUp", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_limitAngleUp), &hkbLookAtModifier_limitAngleUp_Attributes},
    {"limitAngleDown", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_limitAngleDown), &hkbLookAtModifier_limitAngleDown_Attributes},
    {"headIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_headIndex), &hkbLookAtModifier_headIndex_Attributes},
    {"neckIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_neckIndex), &hkbLookAtModifier_neckIndex_Attributes},
    {"isOn", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_isOn), &hkbLookAtModifier_isOn_Attributes},
    {"individualLimitsOn", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_individualLimitsOn), &hkbLookAtModifier_individualLimitsOn_Attributes},
    {"isTargetInsideLimitCone", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLookAtModifier, m_isTargetInsideLimitCone), &hkbLookAtModifier_isTargetInsideLimitCone_Attributes},
    {"lookAtLastTargetWS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbLookAtModifier, m_lookAtLastTargetWS), 0},
    {"lookAtWeight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbLookAtModifier, m_lookAtWeight), 0},
};

namespace {
struct hkbLookAtModifier_DefaultStruct {
    int s_defaultOffsets[20];
    float m_targetWS[4];
    float m_headForwardLS[4];
    float m_neckForwardLS[4];
    float m_neckRightLS[4];
    float m_eyePositionHS[4];
    float m_newTargetGain;
    float m_onGain;
    float m_offGain;
    float m_limitAngleDegrees;
    float m_limitAngleLeft;
    float m_limitAngleRight;
    float m_limitAngleUp;
    float m_limitAngleDown;
    short m_headIndex;
    short m_neckIndex;
    signed char m_isOn;
};
const hkbLookAtModifier_DefaultStruct hkbLookAtModifier_Default = {
    {
        HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_targetWS), HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_headForwardLS),
        HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_neckForwardLS), HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct,
        m_neckRightLS), HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_eyePositionHS),
        HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_newTargetGain), HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_onGain),
        HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_offGain), HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct,
        m_limitAngleDegrees), HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_limitAngleLeft),
        HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_limitAngleRight), HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct,
        m_limitAngleUp), HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_limitAngleDown),
        HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_headIndex), HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_neckIndex),
        HK_OFFSET_OF(hkbLookAtModifier_DefaultStruct, m_isOn), -1, -1, -1, -1
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    0.2f,
    0.05f,
    0.05f,
    45.0f,
    90.0f,
    -90.0f,
    30.0f,
    -30.0f,
    -1,
    -1,
    1,
};
}  // namespace

const hkClass hkbLookAtModifierClass(
    "hkbLookAtModifier",
    &hkbModifierClass,
    sizeof(hkbLookAtModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbLookAtModifier::Members),
    20,
    &hkbLookAtModifier_Default,
    0,
    0,
    3);

const hkClass &hkbLookAtModifier::staticClass() {
    return hkbLookAtModifierClass;
}

static void finishLoadedObjecthkbLookAtModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbLookAtModifier(f);
}

static void cleanupLoadedObjecthkbLookAtModifier(void *p) {
    static_cast<hkbLookAtModifier *>(p)->~hkbLookAtModifier();
}

static const void *getVtablehkbLookAtModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbLookAtModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbLookAtModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbLookAtModifierTypeInfo(
    "hkbLookAtModifier",
    "!hkbLookAtModifier",
    finishLoadedObjecthkbLookAtModifier,
    cleanupLoadedObjecthkbLookAtModifier,
    getVtablehkbLookAtModifier(),
    sizeof(hkbLookAtModifier));
