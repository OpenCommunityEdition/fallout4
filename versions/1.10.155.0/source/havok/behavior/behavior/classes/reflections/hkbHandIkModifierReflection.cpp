#include "havok/behavior/behavior/modifier/handik/hkbhandikmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbHandIkModifierClass;
extern const hkClass hkbHandIkModifierHandClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkTypeInfo hkbHandIkModifierHandTypeInfo;
extern const hkClassEnum *hkbBlendCurveUtilsBlendCurveEnum;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbHandIkModifierTypeInfo;

static const hkbRoleAttribute hkbHandIkModifierHand_elbowAxisLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbHandIkModifierHand_elbowAxisLS_hkDescription = {"The axis of the elbow in the coordinate frame of the elbow (forearm)."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_elbowAxisLS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkModifierHand_elbowAxisLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbHandIkModifierHand_elbowAxisLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_elbowAxisLS_Attributes = {hkbHandIkModifierHand_elbowAxisLS_AttributesList, 2};

static const hkbRoleAttribute hkbHandIkModifierHand_backHandNormalLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbHandIkModifierHand_backHandNormalLS_hkDescription = {"The vector that is normal to the back of the hand, in the coordinate frame of the hand."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_backHandNormalLS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkModifierHand_backHandNormalLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbHandIkModifierHand_backHandNormalLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_backHandNormalLS_Attributes = {hkbHandIkModifierHand_backHandNormalLS_AttributesList, 2};

static const hkDescriptionAttribute hkbHandIkModifierHand_handOffsetLS_hkDescription = {"The offset of the point in the hand that will be positioned by the IK."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_handOffsetLS_AttributesList[] = {
    {"hk.Description", &hkbHandIkModifierHand_handOffsetLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_handOffsetLS_Attributes = {hkbHandIkModifierHand_handOffsetLS_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkModifierHand_handOrientationOffsetLS_hkDescription = {"The local orientation of the offset point in the hand."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_handOrientationOffsetLS_AttributesList[] = {
    {"hk.Description", &hkbHandIkModifierHand_handOrientationOffsetLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_handOrientationOffsetLS_Attributes = {hkbHandIkModifierHand_handOrientationOffsetLS_AttributesList, 1};

static const hkRangeRealAttribute hkbHandIkModifierHand_maxElbowAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbHandIkModifierHand_maxElbowAngleDegrees_hkDescription = {"The maximum elbow angle allowed."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_maxElbowAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbHandIkModifierHand_maxElbowAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbHandIkModifierHand_maxElbowAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_maxElbowAngleDegrees_Attributes = {hkbHandIkModifierHand_maxElbowAngleDegrees_AttributesList, 2};

static const hkRangeRealAttribute hkbHandIkModifierHand_minElbowAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbHandIkModifierHand_minElbowAngleDegrees_hkDescription = {"The minimum elbow angle allowed."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_minElbowAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbHandIkModifierHand_minElbowAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbHandIkModifierHand_minElbowAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_minElbowAngleDegrees_Attributes = {hkbHandIkModifierHand_minElbowAngleDegrees_AttributesList, 2};

static const hkbRoleAttribute hkbHandIkModifierHand_shoulderIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbHandIkModifierHand_shoulderIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand Ik Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkModifierHand_shoulderIndex_hkDescription = {"The shoulder bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_shoulderIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkModifierHand_shoulderIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkModifierHand_shoulderIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkModifierHand_shoulderIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_shoulderIndex_Attributes = {hkbHandIkModifierHand_shoulderIndex_AttributesList, 3};

static const hkbRoleAttribute hkbHandIkModifierHand_shoulderSiblingIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbHandIkModifierHand_shoulderSiblingIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand Ik Sibling Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkModifierHand_shoulderSiblingIndex_hkDescription = {"The sibling of the shoulder bone. If the bone is specified then the hand IK modifier applies the same rotation to the sibling bone as it does to the shoulder bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_shoulderSiblingIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkModifierHand_shoulderSiblingIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkModifierHand_shoulderSiblingIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkModifierHand_shoulderSiblingIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_shoulderSiblingIndex_Attributes = {hkbHandIkModifierHand_shoulderSiblingIndex_AttributesList, 3};

static const hkbRoleAttribute hkbHandIkModifierHand_elbowIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbHandIkModifierHand_elbowIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand Ik Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkModifierHand_elbowIndex_hkDescription = {"The elbow bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_elbowIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkModifierHand_elbowIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkModifierHand_elbowIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkModifierHand_elbowIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_elbowIndex_Attributes = {hkbHandIkModifierHand_elbowIndex_AttributesList, 3};

static const hkbRoleAttribute hkbHandIkModifierHand_elbowSiblingIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbHandIkModifierHand_elbowSiblingIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand Ik Sibling Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkModifierHand_elbowSiblingIndex_hkDescription = {"The sibling of the elbow bone. If the bone is specified then the hand IK modifier applies the same rotation to the sibling bone as it does to the elbow bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_elbowSiblingIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkModifierHand_elbowSiblingIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkModifierHand_elbowSiblingIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkModifierHand_elbowSiblingIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_elbowSiblingIndex_Attributes = {hkbHandIkModifierHand_elbowSiblingIndex_AttributesList, 3};

static const hkbRoleAttribute hkbHandIkModifierHand_wristIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbHandIkModifierHand_wristIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand Ik Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkModifierHand_wristIndex_hkDescription = {"The wrist bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_wristIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkModifierHand_wristIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkModifierHand_wristIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkModifierHand_wristIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_wristIndex_Attributes = {hkbHandIkModifierHand_wristIndex_AttributesList, 3};

static const hkDescriptionAttribute hkbHandIkModifierHand_enforceEndPosition_hkDescription = {"If this property is set, the IK solver will place the hand at the target location."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_enforceEndPosition_AttributesList[] = {
    {"hk.Description", &hkbHandIkModifierHand_enforceEndPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_enforceEndPosition_Attributes = {hkbHandIkModifierHand_enforceEndPosition_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkModifierHand_enforceEndRotation_hkDescription = {"If this property is set, the IK solver will orient the hand to the target rotation."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_enforceEndRotation_AttributesList[] = {
    {"hk.Description", &hkbHandIkModifierHand_enforceEndRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_enforceEndRotation_Attributes = {hkbHandIkModifierHand_enforceEndRotation_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkModifierHand_localFrameName_hkDescription = {"Optional local frame which describes the contact location and rotation of the end effector."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifierHand_localFrameName_AttributesList[] = {
    {"hk.Description", &hkbHandIkModifierHand_localFrameName_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifierHand_localFrameName_Attributes = {hkbHandIkModifierHand_localFrameName_AttributesList, 1};

static const hkInternalClassMember hkbHandIkModifier_HandClass_Members[] = {
    {"elbowAxisLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_elbowAxisLS), &hkbHandIkModifierHand_elbowAxisLS_Attributes},
    {"backHandNormalLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_backHandNormalLS), &hkbHandIkModifierHand_backHandNormalLS_Attributes},
    {"handOffsetLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_handOffsetLS), &hkbHandIkModifierHand_handOffsetLS_Attributes},
    {"handOrientationOffsetLS", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_handOrientationOffsetLS), &hkbHandIkModifierHand_handOrientationOffsetLS_Attributes},
    {"maxElbowAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_maxElbowAngleDegrees), &hkbHandIkModifierHand_maxElbowAngleDegrees_Attributes},
    {"minElbowAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_minElbowAngleDegrees), &hkbHandIkModifierHand_minElbowAngleDegrees_Attributes},
    {"shoulderIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_shoulderIndex), &hkbHandIkModifierHand_shoulderIndex_Attributes},
    {"shoulderSiblingIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_shoulderSiblingIndex), &hkbHandIkModifierHand_shoulderSiblingIndex_Attributes},
    {"elbowIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_elbowIndex), &hkbHandIkModifierHand_elbowIndex_Attributes},
    {"elbowSiblingIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_elbowSiblingIndex), &hkbHandIkModifierHand_elbowSiblingIndex_Attributes},
    {"wristIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_wristIndex), &hkbHandIkModifierHand_wristIndex_Attributes},
    {"enforceEndPosition", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_enforceEndPosition), &hkbHandIkModifierHand_enforceEndPosition_Attributes},
    {"enforceEndRotation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_enforceEndRotation), &hkbHandIkModifierHand_enforceEndRotation_Attributes},
    {"localFrameName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkModifier::Hand, m_localFrameName), &hkbHandIkModifierHand_localFrameName_Attributes},
};

namespace {
struct hkbHandIkModifierHand_DefaultStruct {
    int s_defaultOffsets[14];
    float m_elbowAxisLS[4];
    float m_backHandNormalLS[4];
    float m_handOffsetLS[4];
    float m_handOrientationOffsetLS[4];
    float m_maxElbowAngleDegrees;
    short m_shoulderIndex;
    short m_shoulderSiblingIndex;
    short m_elbowIndex;
    short m_elbowSiblingIndex;
    short m_wristIndex;
    signed char m_enforceEndPosition;
};
const hkbHandIkModifierHand_DefaultStruct hkbHandIkModifierHand_Default = {
    {
        HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct, m_elbowAxisLS), HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct,
        m_backHandNormalLS), HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct, m_handOffsetLS),
        HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct, m_handOrientationOffsetLS),
        HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct, m_maxElbowAngleDegrees), -2,
        HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct, m_shoulderIndex), HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct,
        m_shoulderSiblingIndex), HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct, m_elbowIndex),
        HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct, m_elbowSiblingIndex), HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct,
        m_wristIndex), HK_OFFSET_OF(hkbHandIkModifierHand_DefaultStruct, m_enforceEndPosition), -2, -1
    },
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    180.0f,
    -1,
    -1,
    -1,
    -1,
    -1,
    1,
};
}  // namespace

const hkClass hkbHandIkModifierHandClass(
    "hkbHandIkModifierHand",
    0,
    sizeof(hkbHandIkModifier::Hand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbHandIkModifier_HandClass_Members),
    14,
    &hkbHandIkModifierHand_Default,
    0,
    0,
    4);

const hkClass &hkbHandIkModifier::Hand::staticClass() {
    return hkbHandIkModifierHandClass;
}

static void finishLoadedObjecthkbHandIkModifierHand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbHandIkModifier::Hand(f);
}

static void cleanupLoadedObjecthkbHandIkModifierHand(void *p) {
    static_cast<hkbHandIkModifier::Hand *>(p)->~Hand();
}

const hkTypeInfo hkbHandIkModifierHandTypeInfo(
    "hkbHandIkModifierHand",
    "!hkbHandIkModifier::Hand",
    finishLoadedObjecthkbHandIkModifierHand,
    cleanupLoadedObjecthkbHandIkModifierHand,
    0,
    sizeof(hkbHandIkModifier::Hand));

static const hkDescriptionAttribute hkbHandIkModifier_fadeInOutCurve_hkDescription = {"This blend curve is applied when fading in and out the IK."};
static const hkInternalCustomAttributes::Attribute hkbHandIkModifier_fadeInOutCurve_AttributesList[] = {
    {"hk.Description", &hkbHandIkModifier_fadeInOutCurve_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkModifier_fadeInOutCurve_Attributes = {hkbHandIkModifier_fadeInOutCurve_AttributesList, 1};

const hkInternalClassMember hkbHandIkModifier::Members[] = {
    {"hands", &hkbHandIkModifierHandClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbHandIkModifier, m_hands), 0},
    {"fadeInOutCurve", 0, hkbBlendCurveUtilsBlendCurveEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbHandIkModifier, m_fadeInOutCurve), &hkbHandIkModifier_fadeInOutCurve_Attributes},
    {"internalHandData", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbHandIkModifier, m_internalHandData), 0},
};

namespace {
struct hkbHandIkModifier_DefaultStruct {
    int s_defaultOffsets[3];
    signed char m_fadeInOutCurve;
};
const hkbHandIkModifier_DefaultStruct hkbHandIkModifier_Default = {
    {-1, HK_OFFSET_OF(hkbHandIkModifier_DefaultStruct, m_fadeInOutCurve), -1},
    0,
};
}  // namespace

const hkClass hkbHandIkModifierClass(
    "hkbHandIkModifier",
    &hkbModifierClass,
    sizeof(hkbHandIkModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbHandIkModifier::Members),
    3,
    &hkbHandIkModifier_Default,
    0,
    0,
    0);

const hkClass &hkbHandIkModifier::staticClass() {
    return hkbHandIkModifierClass;
}

static void finishLoadedObjecthkbHandIkModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbHandIkModifier(f);
}

static void cleanupLoadedObjecthkbHandIkModifier(void *p) {
    static_cast<hkbHandIkModifier *>(p)->~hkbHandIkModifier();
}

static const void *getVtablehkbHandIkModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbHandIkModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbHandIkModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbHandIkModifierTypeInfo(
    "hkbHandIkModifier",
    "!hkbHandIkModifier",
    finishLoadedObjecthkbHandIkModifier,
    cleanupLoadedObjecthkbHandIkModifier,
    getVtablehkbHandIkModifier(),
    sizeof(hkbHandIkModifier));
