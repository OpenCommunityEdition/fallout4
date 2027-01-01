#include "havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbcomputerotationfromaxisanglemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbComputeRotationFromAxisAngleModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbComputeRotationFromAxisAngleModifierTypeInfo;

static const hkbRoleAttribute hkbComputeRotationFromAxisAngleModifier_rotationOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbComputeRotationFromAxisAngleModifier_rotationOut_hkDescription = {"The output rotation"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationFromAxisAngleModifier_rotationOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbComputeRotationFromAxisAngleModifier_rotationOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbComputeRotationFromAxisAngleModifier_rotationOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationFromAxisAngleModifier_rotationOut_Attributes = {hkbComputeRotationFromAxisAngleModifier_rotationOut_AttributesList, 2};

static const hkbRoleAttribute hkbComputeRotationFromAxisAngleModifier_axis_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbComputeRotationFromAxisAngleModifier_axis_hkDescription = {"The axis of rotation"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationFromAxisAngleModifier_axis_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbComputeRotationFromAxisAngleModifier_axis_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbComputeRotationFromAxisAngleModifier_axis_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationFromAxisAngleModifier_axis_Attributes = {hkbComputeRotationFromAxisAngleModifier_axis_AttributesList, 2};

static const hkRangeRealAttribute hkbComputeRotationFromAxisAngleModifier_angleDegrees_hkRangeReal(-360.0f, 360.0f, -360.0f, 360.0f);
static const hkDescriptionAttribute hkbComputeRotationFromAxisAngleModifier_angleDegrees_hkDescription = {"The number of degrees to rotate"};
static const hkInternalCustomAttributes::Attribute hkbComputeRotationFromAxisAngleModifier_angleDegrees_AttributesList[] = {
    {"hk.RangeReal", &hkbComputeRotationFromAxisAngleModifier_angleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbComputeRotationFromAxisAngleModifier_angleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeRotationFromAxisAngleModifier_angleDegrees_Attributes = {hkbComputeRotationFromAxisAngleModifier_angleDegrees_AttributesList, 2};

static const hkInternalClassMember hkbComputeRotationFromAxisAngleModifierClass_Members[] = {
    {"rotationOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationFromAxisAngleModifier, m_rotationOut), &hkbComputeRotationFromAxisAngleModifier_rotationOut_Attributes},
    {"axis", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationFromAxisAngleModifier, m_axis), &hkbComputeRotationFromAxisAngleModifier_axis_Attributes},
    {"angleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeRotationFromAxisAngleModifier, m_angleDegrees), &hkbComputeRotationFromAxisAngleModifier_angleDegrees_Attributes},
};

namespace {
struct hkbComputeRotationFromAxisAngleModifier_DefaultStruct {
    int s_defaultOffsets[3];
    float m_rotationOut[4];
    float m_axis[4];
};
const hkbComputeRotationFromAxisAngleModifier_DefaultStruct hkbComputeRotationFromAxisAngleModifier_Default = {
    {
        HK_OFFSET_OF(hkbComputeRotationFromAxisAngleModifier_DefaultStruct, m_rotationOut),
        HK_OFFSET_OF(hkbComputeRotationFromAxisAngleModifier_DefaultStruct, m_axis), -2
    },
    {0.0f, 0.0f, 0.0f, 1.0f},
    {1.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hkbComputeRotationFromAxisAngleModifierClass(
    "hkbComputeRotationFromAxisAngleModifier",
    &hkbModifierClass,
    sizeof(hkbComputeRotationFromAxisAngleModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbComputeRotationFromAxisAngleModifierClass_Members),
    3,
    &hkbComputeRotationFromAxisAngleModifier_Default,
    0,
    0,
    0);

const hkClass &hkbComputeRotationFromAxisAngleModifier::staticClass() {
    return hkbComputeRotationFromAxisAngleModifierClass;
}

static void finishLoadedObjecthkbComputeRotationFromAxisAngleModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbComputeRotationFromAxisAngleModifier(f);
}

static void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier(void *p) {
    static_cast<hkbComputeRotationFromAxisAngleModifier *>(p)->~hkbComputeRotationFromAxisAngleModifier();
}

static const void *getVtablehkbComputeRotationFromAxisAngleModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbComputeRotationFromAxisAngleModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbComputeRotationFromAxisAngleModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbComputeRotationFromAxisAngleModifierTypeInfo(
    "hkbComputeRotationFromAxisAngleModifier",
    "!hkbComputeRotationFromAxisAngleModifier",
    finishLoadedObjecthkbComputeRotationFromAxisAngleModifier,
    cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier,
    getVtablehkbComputeRotationFromAxisAngleModifier(),
    sizeof(hkbComputeRotationFromAxisAngleModifier));
