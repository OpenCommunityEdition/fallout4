#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriverinfo.h"

extern const hkClass hkbHandIkDriverInfoClass;
extern const hkClass hkbHandIkDriverInfoHandClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkTypeInfo hkbHandIkDriverInfoHandTypeInfo;
extern const hkClassEnum *hkbBlendCurveUtilsBlendCurveEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbHandIkDriverInfoTypeInfo;

static const hkbRoleAttribute hkbHandIkDriverInfoHand_elbowAxisLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbHandIkDriverInfoHand_elbowAxisLS_hkDescription = {"The axis of the elbow in the coordinate frame of the elbow/forearm."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_elbowAxisLS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkDriverInfoHand_elbowAxisLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbHandIkDriverInfoHand_elbowAxisLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_elbowAxisLS_Attributes = {hkbHandIkDriverInfoHand_elbowAxisLS_AttributesList, 2};

static const hkbRoleAttribute hkbHandIkDriverInfoHand_backHandNormalLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbHandIkDriverInfoHand_backHandNormalLS_hkDescription = {"The vector that is normal to the back of the hand, in the coordinate frame of the hand."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_backHandNormalLS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkDriverInfoHand_backHandNormalLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbHandIkDriverInfoHand_backHandNormalLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_backHandNormalLS_Attributes = {hkbHandIkDriverInfoHand_backHandNormalLS_AttributesList, 2};

static const hkDescriptionAttribute hkbHandIkDriverInfoHand_handOffsetLS_hkDescription = {"The offset of the hand in the local space of the hand bone"};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_handOffsetLS_AttributesList[] = {
    {"hk.Description", &hkbHandIkDriverInfoHand_handOffsetLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_handOffsetLS_Attributes = {hkbHandIkDriverInfoHand_handOffsetLS_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkDriverInfoHand_handOrienationOffsetLS_hkDescription = {"The rotation offset of the hand in the local space of the hand bone"};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_handOrienationOffsetLS_AttributesList[] = {
    {"hk.Description", &hkbHandIkDriverInfoHand_handOrienationOffsetLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_handOrienationOffsetLS_Attributes = {hkbHandIkDriverInfoHand_handOrienationOffsetLS_AttributesList, 1};

static const hkRangeRealAttribute hkbHandIkDriverInfoHand_maxElbowAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbHandIkDriverInfoHand_maxElbowAngleDegrees_hkDescription = {"The maximum elbow angle allowed."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_maxElbowAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbHandIkDriverInfoHand_maxElbowAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbHandIkDriverInfoHand_maxElbowAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_maxElbowAngleDegrees_Attributes = {hkbHandIkDriverInfoHand_maxElbowAngleDegrees_AttributesList, 2};

static const hkRangeRealAttribute hkbHandIkDriverInfoHand_minElbowAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute hkbHandIkDriverInfoHand_minElbowAngleDegrees_hkDescription = {"The minimum elbow angle allowed."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_minElbowAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbHandIkDriverInfoHand_minElbowAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbHandIkDriverInfoHand_minElbowAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_minElbowAngleDegrees_Attributes = {hkbHandIkDriverInfoHand_minElbowAngleDegrees_AttributesList, 2};

static const hkbRoleAttribute hkbHandIkDriverInfoHand_shoulderIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbHandIkDriverInfoHand_shoulderIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand IK Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkDriverInfoHand_shoulderIndex_hkDescription = {"The shoulder bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_shoulderIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkDriverInfoHand_shoulderIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkDriverInfoHand_shoulderIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkDriverInfoHand_shoulderIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_shoulderIndex_Attributes = {hkbHandIkDriverInfoHand_shoulderIndex_AttributesList, 3};

static const hkbRoleAttribute hkbHandIkDriverInfoHand_shoulderSiblingIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbHandIkDriverInfoHand_shoulderSiblingIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand IK Sibling Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkDriverInfoHand_shoulderSiblingIndex_hkDescription = {"The sibling of the shoulder bone. If the bone is specified then the hand IK driver applies the same rotation to the sibling bone as it does to the shoulder bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_shoulderSiblingIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkDriverInfoHand_shoulderSiblingIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkDriverInfoHand_shoulderSiblingIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkDriverInfoHand_shoulderSiblingIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_shoulderSiblingIndex_Attributes = {hkbHandIkDriverInfoHand_shoulderSiblingIndex_AttributesList, 3};

static const hkbRoleAttribute hkbHandIkDriverInfoHand_elbowIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbHandIkDriverInfoHand_elbowIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand IK Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkDriverInfoHand_elbowIndex_hkDescription = {"The elbow bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_elbowIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkDriverInfoHand_elbowIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkDriverInfoHand_elbowIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkDriverInfoHand_elbowIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_elbowIndex_Attributes = {hkbHandIkDriverInfoHand_elbowIndex_AttributesList, 3};

static const hkbRoleAttribute hkbHandIkDriverInfoHand_elbowSiblingIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbHandIkDriverInfoHand_elbowSiblingIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand IK Sibling Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkDriverInfoHand_elbowSiblingIndex_hkDescription = {"The sibling of the elbow bone. If the bone is specified then the hand IK driver applies the same rotation to the sibling bone as it does to the elbow bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_elbowSiblingIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkDriverInfoHand_elbowSiblingIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkDriverInfoHand_elbowSiblingIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkDriverInfoHand_elbowSiblingIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_elbowSiblingIndex_Attributes = {hkbHandIkDriverInfoHand_elbowSiblingIndex_AttributesList, 3};

static const hkbRoleAttribute hkbHandIkDriverInfoHand_wristIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_CHAIN};
static const hkUiAttribute hkbHandIkDriverInfoHand_wristIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Hand IK Bones", "", false, false, false};
static const hkDescriptionAttribute hkbHandIkDriverInfoHand_wristIndex_hkDescription = {"The wrist bone."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_wristIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkDriverInfoHand_wristIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbHandIkDriverInfoHand_wristIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbHandIkDriverInfoHand_wristIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_wristIndex_Attributes = {hkbHandIkDriverInfoHand_wristIndex_AttributesList, 3};

static const hkDescriptionAttribute hkbHandIkDriverInfoHand_enforceEndPosition_hkDescription = {"If true, the IK solver will place the hand at the target location"};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_enforceEndPosition_AttributesList[] = {
    {"hk.Description", &hkbHandIkDriverInfoHand_enforceEndPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_enforceEndPosition_Attributes = {hkbHandIkDriverInfoHand_enforceEndPosition_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkDriverInfoHand_enforceEndRotation_hkDescription = {"If true, the IK solver will orient the hand to the target rotation"};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_enforceEndRotation_AttributesList[] = {
    {"hk.Description", &hkbHandIkDriverInfoHand_enforceEndRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_enforceEndRotation_Attributes = {hkbHandIkDriverInfoHand_enforceEndRotation_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkDriverInfoHand_localFrameName_hkDescription = {"Optional local frame which describes the contact location and rotation of the end effector."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfoHand_localFrameName_AttributesList[] = {
    {"hk.Description", &hkbHandIkDriverInfoHand_localFrameName_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfoHand_localFrameName_Attributes = {hkbHandIkDriverInfoHand_localFrameName_AttributesList, 1};

static const hkInternalClassMember hkbHandIkDriverInfo_HandClass_Members[] = {
    {"elbowAxisLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_elbowAxisLS), &hkbHandIkDriverInfoHand_elbowAxisLS_Attributes},
    {"backHandNormalLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_backHandNormalLS), &hkbHandIkDriverInfoHand_backHandNormalLS_Attributes},
    {"handOffsetLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_handOffsetLS), &hkbHandIkDriverInfoHand_handOffsetLS_Attributes},
    {"handOrienationOffsetLS", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_handOrienationOffsetLS), &hkbHandIkDriverInfoHand_handOrienationOffsetLS_Attributes},
    {"maxElbowAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_maxElbowAngleDegrees), &hkbHandIkDriverInfoHand_maxElbowAngleDegrees_Attributes},
    {"minElbowAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_minElbowAngleDegrees), &hkbHandIkDriverInfoHand_minElbowAngleDegrees_Attributes},
    {"shoulderIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_shoulderIndex), &hkbHandIkDriverInfoHand_shoulderIndex_Attributes},
    {"shoulderSiblingIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_shoulderSiblingIndex), &hkbHandIkDriverInfoHand_shoulderSiblingIndex_Attributes},
    {"elbowIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_elbowIndex), &hkbHandIkDriverInfoHand_elbowIndex_Attributes},
    {"elbowSiblingIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_elbowSiblingIndex), &hkbHandIkDriverInfoHand_elbowSiblingIndex_Attributes},
    {"wristIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_wristIndex), &hkbHandIkDriverInfoHand_wristIndex_Attributes},
    {"enforceEndPosition", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_enforceEndPosition), &hkbHandIkDriverInfoHand_enforceEndPosition_Attributes},
    {"enforceEndRotation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_enforceEndRotation), &hkbHandIkDriverInfoHand_enforceEndRotation_Attributes},
    {"localFrameName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo::Hand, m_localFrameName), &hkbHandIkDriverInfoHand_localFrameName_Attributes},
};

namespace {
struct hkbHandIkDriverInfoHand_DefaultStruct {
    int s_defaultOffsets[14];
    float m_elbowAxisLS[4];
    float m_backHandNormalLS[4];
    float m_handOffsetLS[4];
    float m_handOrienationOffsetLS[4];
    float m_maxElbowAngleDegrees;
    short m_shoulderIndex;
    short m_shoulderSiblingIndex;
    short m_elbowIndex;
    short m_elbowSiblingIndex;
    short m_wristIndex;
    signed char m_enforceEndPosition;
};
const hkbHandIkDriverInfoHand_DefaultStruct hkbHandIkDriverInfoHand_Default = {
    {
        HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct, m_elbowAxisLS), HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct,
        m_backHandNormalLS), HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct, m_handOffsetLS),
        HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct, m_handOrienationOffsetLS),
        HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct, m_maxElbowAngleDegrees), -2,
        HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct, m_shoulderIndex), HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct,
        m_shoulderSiblingIndex), HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct, m_elbowIndex),
        HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct, m_elbowSiblingIndex),
        HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct, m_wristIndex), HK_OFFSET_OF(hkbHandIkDriverInfoHand_DefaultStruct,
        m_enforceEndPosition), -2, -1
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

const hkClass hkbHandIkDriverInfoHandClass(
    "hkbHandIkDriverInfoHand",
    0,
    sizeof(hkbHandIkDriverInfo::Hand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbHandIkDriverInfo_HandClass_Members),
    14,
    &hkbHandIkDriverInfoHand_Default,
    0,
    0,
    1);

const hkClass &hkbHandIkDriverInfo::Hand::staticClass() {
    return hkbHandIkDriverInfoHandClass;
}

static void finishLoadedObjecthkbHandIkDriverInfoHand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbHandIkDriverInfo::Hand(f);
}

static void cleanupLoadedObjecthkbHandIkDriverInfoHand(void *p) {
    static_cast<hkbHandIkDriverInfo::Hand *>(p)->~Hand();
}

const hkTypeInfo hkbHandIkDriverInfoHandTypeInfo(
    "hkbHandIkDriverInfoHand",
    "!hkbHandIkDriverInfo::Hand",
    finishLoadedObjecthkbHandIkDriverInfoHand,
    cleanupLoadedObjecthkbHandIkDriverInfoHand,
    0,
    sizeof(hkbHandIkDriverInfo::Hand));

static const hkDescriptionAttribute hkbHandIkDriverInfo_fadeInOutCurve_hkDescription = {"This blend curve is applied when fading in and out the IK."};
static const hkInternalCustomAttributes::Attribute hkbHandIkDriverInfo_fadeInOutCurve_AttributesList[] = {
    {"hk.Description", &hkbHandIkDriverInfo_fadeInOutCurve_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkDriverInfo_fadeInOutCurve_Attributes = {hkbHandIkDriverInfo_fadeInOutCurve_AttributesList, 1};

static const hkInternalClassMember hkbHandIkDriverInfoClass_Members[] = {
    {"hands", &hkbHandIkDriverInfoHandClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo, m_hands), 0},
    {"fadeInOutCurve", 0, hkbBlendCurveUtilsBlendCurveEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbHandIkDriverInfo, m_fadeInOutCurve), &hkbHandIkDriverInfo_fadeInOutCurve_Attributes},
};

namespace {
struct hkbHandIkDriverInfo_DefaultStruct {
    int s_defaultOffsets[2];
    signed char m_fadeInOutCurve;
};
const hkbHandIkDriverInfo_DefaultStruct hkbHandIkDriverInfo_Default = {
    {-1, HK_OFFSET_OF(hkbHandIkDriverInfo_DefaultStruct, m_fadeInOutCurve)},
    0,
};
}  // namespace

const hkClass hkbHandIkDriverInfoClass(
    "hkbHandIkDriverInfo",
    &hkReferencedObjectClass,
    sizeof(hkbHandIkDriverInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbHandIkDriverInfoClass_Members),
    2,
    &hkbHandIkDriverInfo_Default,
    0,
    0,
    0);

const hkClass &hkbHandIkDriverInfo::staticClass() {
    return hkbHandIkDriverInfoClass;
}

static void finishLoadedObjecthkbHandIkDriverInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbHandIkDriverInfo(f);
}

static void cleanupLoadedObjecthkbHandIkDriverInfo(void *p) {
    static_cast<hkbHandIkDriverInfo *>(p)->~hkbHandIkDriverInfo();
}

static const void *getVtablehkbHandIkDriverInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbHandIkDriverInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbHandIkDriverInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbHandIkDriverInfoTypeInfo(
    "hkbHandIkDriverInfo",
    "!hkbHandIkDriverInfo",
    finishLoadedObjecthkbHandIkDriverInfo,
    cleanupLoadedObjecthkbHandIkDriverInfo,
    getVtablehkbHandIkDriverInfo(),
    sizeof(hkbHandIkDriverInfo));
