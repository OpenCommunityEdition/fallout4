#include "havok/behavior/behavior/modifier/computerotationtotarget/hkbcomputerotationtotargetmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbComputeRotationToTargetModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbComputeRotationToTargetModifierTypeInfo;

static const hkbRoleAttribute hkbComputeRotationToTargetModifier_rotationOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbComputeRotationToTargetModifier_rotationOut_hkDescription = {"The modified rotation"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationToTargetModifier_rotationOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbComputeRotationToTargetModifier_rotationOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbComputeRotationToTargetModifier_rotationOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationToTargetModifier_rotationOut_Attributes = {hkbComputeRotationToTargetModifier_rotationOut_AttributesList, 2};

static const hkDescriptionAttribute hkbComputeRotationToTargetModifier_targetPosition_hkDescription = {"The position of the facee/target"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationToTargetModifier_targetPosition_AttributesList[] = {
    {"hk.Description", &hkbComputeRotationToTargetModifier_targetPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationToTargetModifier_targetPosition_Attributes = {hkbComputeRotationToTargetModifier_targetPosition_AttributesList, 1};

static const hkDescriptionAttribute hkbComputeRotationToTargetModifier_currentPosition_hkDescription = {"The current position of the facer"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationToTargetModifier_currentPosition_AttributesList[] = {
    {"hk.Description", &hkbComputeRotationToTargetModifier_currentPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationToTargetModifier_currentPosition_Attributes = {hkbComputeRotationToTargetModifier_currentPosition_AttributesList, 1};

static const hkDescriptionAttribute hkbComputeRotationToTargetModifier_currentRotation_hkDescription = {"The current rotation of the facer"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationToTargetModifier_currentRotation_AttributesList[] = {
    {"hk.Description", &hkbComputeRotationToTargetModifier_currentRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationToTargetModifier_currentRotation_Attributes = {hkbComputeRotationToTargetModifier_currentRotation_AttributesList, 1};

static const hkbRoleAttribute hkbComputeRotationToTargetModifier_localAxisOfRotation_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbComputeRotationToTargetModifier_localAxisOfRotation_hkDescription = {"The axis of rotation in the local space of the facer"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationToTargetModifier_localAxisOfRotation_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbComputeRotationToTargetModifier_localAxisOfRotation_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbComputeRotationToTargetModifier_localAxisOfRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationToTargetModifier_localAxisOfRotation_Attributes = {hkbComputeRotationToTargetModifier_localAxisOfRotation_AttributesList, 2};

static const hkDescriptionAttribute hkbComputeRotationToTargetModifier_localFacingDirection_hkDescription = {"The facing direction in the local space of the facer"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationToTargetModifier_localFacingDirection_AttributesList[] = {
    {"hk.Description", &hkbComputeRotationToTargetModifier_localFacingDirection_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationToTargetModifier_localFacingDirection_Attributes = {hkbComputeRotationToTargetModifier_localFacingDirection_AttributesList, 1};

static const hkDescriptionAttribute hkbComputeRotationToTargetModifier_resultIsDelta_hkDescription = {"The resulting transform is a delta from the original"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationToTargetModifier_resultIsDelta_AttributesList[] = {
    {"hk.Description", &hkbComputeRotationToTargetModifier_resultIsDelta_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationToTargetModifier_resultIsDelta_Attributes = {hkbComputeRotationToTargetModifier_resultIsDelta_AttributesList, 1};

static const hkInternalClassMember hkbComputeRotationToTargetModifierClass_Members[] = {
    {"rotationOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationToTargetModifier, m_rotationOut), &hkbComputeRotationToTargetModifier_rotationOut_Attributes},
    {"targetPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationToTargetModifier, m_targetPosition), &hkbComputeRotationToTargetModifier_targetPosition_Attributes},
    {"currentPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationToTargetModifier, m_currentPosition), &hkbComputeRotationToTargetModifier_currentPosition_Attributes},
    {"currentRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationToTargetModifier, m_currentRotation), &hkbComputeRotationToTargetModifier_currentRotation_Attributes},
    {"localAxisOfRotation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationToTargetModifier, m_localAxisOfRotation), &hkbComputeRotationToTargetModifier_localAxisOfRotation_Attributes},
    {"localFacingDirection", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationToTargetModifier, m_localFacingDirection), &hkbComputeRotationToTargetModifier_localFacingDirection_Attributes},
    {"resultIsDelta", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationToTargetModifier, m_resultIsDelta), &hkbComputeRotationToTargetModifier_resultIsDelta_Attributes},
};

namespace {
struct hkbComputeRotationToTargetModifier_DefaultStruct {
    int s_defaultOffsets[7];
    float m_rotationOut[4];
    float m_targetPosition[4];
    float m_currentPosition[4];
    float m_currentRotation[4];
    float m_localAxisOfRotation[4];
    float m_localFacingDirection[4];
};
const hkbComputeRotationToTargetModifier_DefaultStruct hkbComputeRotationToTargetModifier_Default = {
    {
        HK_OFFSET_OF(hkbComputeRotationToTargetModifier_DefaultStruct, m_rotationOut),
        HK_OFFSET_OF(hkbComputeRotationToTargetModifier_DefaultStruct, m_targetPosition),
        HK_OFFSET_OF(hkbComputeRotationToTargetModifier_DefaultStruct, m_currentPosition),
        HK_OFFSET_OF(hkbComputeRotationToTargetModifier_DefaultStruct, m_currentRotation),
        HK_OFFSET_OF(hkbComputeRotationToTargetModifier_DefaultStruct, m_localAxisOfRotation),
        HK_OFFSET_OF(hkbComputeRotationToTargetModifier_DefaultStruct, m_localFacingDirection), -2
    },
    {0.0f, 0.0f, 0.0f, 1.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {1.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hkbComputeRotationToTargetModifierClass(
    "hkbComputeRotationToTargetModifier",
    &hkbModifierClass,
    sizeof(hkbComputeRotationToTargetModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbComputeRotationToTargetModifierClass_Members),
    7,
    &hkbComputeRotationToTargetModifier_Default,
    0,
    0,
    0);

const hkClass &hkbComputeRotationToTargetModifier::staticClass() {
    return hkbComputeRotationToTargetModifierClass;
}

static void finishLoadedObjecthkbComputeRotationToTargetModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbComputeRotationToTargetModifier(f);
}

static void cleanupLoadedObjecthkbComputeRotationToTargetModifier(void *p) {
    static_cast<hkbComputeRotationToTargetModifier *>(p)->~hkbComputeRotationToTargetModifier();
}

static const void *getVtablehkbComputeRotationToTargetModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbComputeRotationToTargetModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbComputeRotationToTargetModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbComputeRotationToTargetModifierTypeInfo(
    "hkbComputeRotationToTargetModifier",
    "!hkbComputeRotationToTargetModifier",
    finishLoadedObjecthkbComputeRotationToTargetModifier,
    cleanupLoadedObjecthkbComputeRotationToTargetModifier,
    getVtablehkbComputeRotationToTargetModifier(),
    sizeof(hkbComputeRotationToTargetModifier));
