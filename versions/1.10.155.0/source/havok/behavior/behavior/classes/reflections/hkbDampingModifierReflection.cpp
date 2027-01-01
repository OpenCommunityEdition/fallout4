#include "havok/behavior/behavior/modifier/damping/hkbdampingmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbDampingModifierClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbDampingModifierTypeInfo;

static const hkRangeRealAttribute hkbDampingModifier_kP_hkRangeReal(-3.0f, 3.0f, -3.0f, 3.0f);
static const hkDescriptionAttribute hkbDampingModifier_kP_hkDescription = {"Coefficient for the Proportional component of damping system. Larger Kp results in a faster response. Too large Kp can cause oscillation and other instabilities."};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_kP_AttributesList[] = {
    {"hk.RangeReal", &hkbDampingModifier_kP_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDampingModifier_kP_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_kP_Attributes = {hkbDampingModifier_kP_AttributesList, 2};

static const hkRangeRealAttribute hkbDampingModifier_kI_hkRangeReal(-3.0f, 3.0f, -3.0f, 3.0f);
static const hkDescriptionAttribute hkbDampingModifier_kI_hkDescription = {"Coefficient for the Integral component of damping system. A larger Ki eliminates errors more quickly, but can result in overcorrections."};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_kI_AttributesList[] = {
    {"hk.RangeReal", &hkbDampingModifier_kI_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDampingModifier_kI_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_kI_Attributes = {hkbDampingModifier_kI_AttributesList, 2};

static const hkRangeRealAttribute hkbDampingModifier_kD_hkRangeReal(-3.0f, 3.0f, -3.0f, 3.0f);
static const hkDescriptionAttribute hkbDampingModifier_kD_hkDescription = {"Coefficient for the Derivative component of damping system. A larger Kd decreases overshoot, but slows down response."};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_kD_AttributesList[] = {
    {"hk.RangeReal", &hkbDampingModifier_kD_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDampingModifier_kD_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_kD_Attributes = {hkbDampingModifier_kD_AttributesList, 2};

static const hkDescriptionAttribute hkbDampingModifier_enableScalarDamping_hkDescription = {"Enable/disable scalar damping"};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_enableScalarDamping_AttributesList[] = {
    {"hk.Description", &hkbDampingModifier_enableScalarDamping_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_enableScalarDamping_Attributes = {hkbDampingModifier_enableScalarDamping_AttributesList, 1};

static const hkDescriptionAttribute hkbDampingModifier_enableVectorDamping_hkDescription = {"Enable/disable Vector4 damping"};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_enableVectorDamping_AttributesList[] = {
    {"hk.Description", &hkbDampingModifier_enableVectorDamping_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_enableVectorDamping_Attributes = {hkbDampingModifier_enableVectorDamping_AttributesList, 1};

static const hkRangeRealAttribute hkbDampingModifier_rawValue_hkRangeReal(-10000.0f, 10000.0f, -10000.0f, 10000.0f);
static const hkDescriptionAttribute hkbDampingModifier_rawValue_hkDescription = {"The value that is being damped"};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_rawValue_AttributesList[] = {
    {"hk.RangeReal", &hkbDampingModifier_rawValue_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDampingModifier_rawValue_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_rawValue_Attributes = {hkbDampingModifier_rawValue_AttributesList, 2};

static const hkbRoleAttribute hkbDampingModifier_dampedValue_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkRangeRealAttribute hkbDampingModifier_dampedValue_hkRangeReal(-10000.0f, 10000.0f, -10000.0f, 10000.0f);
static const hkDescriptionAttribute hkbDampingModifier_dampedValue_hkDescription = {"The resulting damped value"};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_dampedValue_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDampingModifier_dampedValue_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbDampingModifier_dampedValue_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDampingModifier_dampedValue_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_dampedValue_Attributes = {hkbDampingModifier_dampedValue_AttributesList, 3};

static const hkDescriptionAttribute hkbDampingModifier_rawVector_hkDescription = {"The vector being damped"};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_rawVector_AttributesList[] = {
    {"hk.Description", &hkbDampingModifier_rawVector_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_rawVector_Attributes = {hkbDampingModifier_rawVector_AttributesList, 1};

static const hkbRoleAttribute hkbDampingModifier_dampedVector_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbDampingModifier_dampedVector_hkDescription = {"The vector being damped"};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_dampedVector_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDampingModifier_dampedVector_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbDampingModifier_dampedVector_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_dampedVector_Attributes = {hkbDampingModifier_dampedVector_AttributesList, 2};

static const hkDescriptionAttribute hkbDampingModifier_vecErrorSum_hkDescription = {"The sum of errors so far for the damped vector."};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_vecErrorSum_AttributesList[] = {
    {"hk.Description", &hkbDampingModifier_vecErrorSum_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_vecErrorSum_Attributes = {hkbDampingModifier_vecErrorSum_AttributesList, 1};

static const hkbRoleAttribute hkbDampingModifier_vecPreviousError_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbDampingModifier_vecPreviousError_hkDescription = {"The previous error for the damped vector."};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_vecPreviousError_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDampingModifier_vecPreviousError_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbDampingModifier_vecPreviousError_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_vecPreviousError_Attributes = {hkbDampingModifier_vecPreviousError_AttributesList, 2};

static const hkbRoleAttribute hkbDampingModifier_errorSum_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkRangeRealAttribute hkbDampingModifier_errorSum_hkRangeReal(-100.0f, 100.0f, -100.0f, 100.0f);
static const hkDescriptionAttribute hkbDampingModifier_errorSum_hkDescription = {"The sum of the errors so far"};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_errorSum_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDampingModifier_errorSum_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbDampingModifier_errorSum_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDampingModifier_errorSum_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_errorSum_Attributes = {hkbDampingModifier_errorSum_AttributesList, 3};

static const hkbRoleAttribute hkbDampingModifier_previousError_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkRangeRealAttribute hkbDampingModifier_previousError_hkRangeReal(-100.0f, 100.0f, -100.0f, 100.0f);
static const hkDescriptionAttribute hkbDampingModifier_previousError_hkDescription = {"The previous error"};
static const hkInternalCustomAttributes::Attribute hkbDampingModifier_previousError_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDampingModifier_previousError_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbDampingModifier_previousError_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDampingModifier_previousError_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDampingModifier_previousError_Attributes = {hkbDampingModifier_previousError_AttributesList, 3};

const hkInternalClassMember hkbDampingModifier::Members[] = {
    {"kP", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_kP), &hkbDampingModifier_kP_Attributes},
    {"kI", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_kI), &hkbDampingModifier_kI_Attributes},
    {"kD", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_kD), &hkbDampingModifier_kD_Attributes},
    {"enableScalarDamping", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_enableScalarDamping), &hkbDampingModifier_enableScalarDamping_Attributes},
    {"enableVectorDamping", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_enableVectorDamping), &hkbDampingModifier_enableVectorDamping_Attributes},
    {"rawValue", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_rawValue), &hkbDampingModifier_rawValue_Attributes},
    {"dampedValue", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_dampedValue), &hkbDampingModifier_dampedValue_Attributes},
    {"rawVector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_rawVector), &hkbDampingModifier_rawVector_Attributes},
    {"dampedVector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_dampedVector), &hkbDampingModifier_dampedVector_Attributes},
    {"vecErrorSum", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_vecErrorSum), &hkbDampingModifier_vecErrorSum_Attributes},
    {"vecPreviousError", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_vecPreviousError), &hkbDampingModifier_vecPreviousError_Attributes},
    {"errorSum", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_errorSum), &hkbDampingModifier_errorSum_Attributes},
    {"previousError", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDampingModifier, m_previousError), &hkbDampingModifier_previousError_Attributes},
};

namespace {
struct hkbDampingModifier_DefaultStruct {
    int s_defaultOffsets[13];
    float m_kP;
    float m_kI;
    float m_kD;
    signed char m_enableScalarDamping;
    float m_rawVector[4];
    float m_dampedVector[4];
    float m_vecErrorSum[4];
    float m_vecPreviousError[4];
};
const hkbDampingModifier_DefaultStruct hkbDampingModifier_Default = {
    {
        HK_OFFSET_OF(hkbDampingModifier_DefaultStruct, m_kP), HK_OFFSET_OF(hkbDampingModifier_DefaultStruct, m_kI),
        HK_OFFSET_OF(hkbDampingModifier_DefaultStruct, m_kD), HK_OFFSET_OF(hkbDampingModifier_DefaultStruct,
        m_enableScalarDamping), -2, -2, -2, HK_OFFSET_OF(hkbDampingModifier_DefaultStruct, m_rawVector),
        HK_OFFSET_OF(hkbDampingModifier_DefaultStruct, m_dampedVector), HK_OFFSET_OF(hkbDampingModifier_DefaultStruct,
        m_vecErrorSum), HK_OFFSET_OF(hkbDampingModifier_DefaultStruct, m_vecPreviousError), -2, -2
    },
    0.2f,
    0.015f,
    -0.1f,
    1,
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hkbDampingModifierClass(
    "hkbDampingModifier",
    &hkbModifierClass,
    sizeof(hkbDampingModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbDampingModifier::Members),
    13,
    &hkbDampingModifier_Default,
    0,
    0,
    1);

const hkClass &hkbDampingModifier::staticClass() {
    return hkbDampingModifierClass;
}

static void finishLoadedObjecthkbDampingModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbDampingModifier(f);
}

static void cleanupLoadedObjecthkbDampingModifier(void *p) {
    static_cast<hkbDampingModifier *>(p)->~hkbDampingModifier();
}

static const void *getVtablehkbDampingModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbDampingModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbDampingModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbDampingModifierTypeInfo(
    "hkbDampingModifier",
    "!hkbDampingModifier",
    finishLoadedObjecthkbDampingModifier,
    cleanupLoadedObjecthkbDampingModifier,
    getVtablehkbDampingModifier(),
    sizeof(hkbDampingModifier));
